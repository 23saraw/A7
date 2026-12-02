#ifndef TEST_HELPERS_H
#define TEST_HELPERS_H

#include "Lexer.h"
#include "Parser.h"
#include "ParserTypes.h"
#include "MyDB_Catalog.h"
#include "MyDB_Table.h"
#include <chrono>
#include <cmath>
#include <functional>
#include <map>
#include <memory>
#include <string>

// Helpers shared by the A7 unit tests.
//
//   loadCatalog ("myCat")             -> the map from table name to table, from the catalog
//   parseQuery ("SELECT ...")         -> a parsed statement (nullptr on a parse error)
//   Optimized (allTables, sql)        -> parses, checks, and optimizes sql; holds the plan, the
//                                        cost, the number of optimizer calls, and the time
//
// Every test constructs its own Optimized, so nothing is shared between tests.

using namespace std;

inline map <string, MyDB_TablePtr> loadCatalog (string catalogFile) {
	MyDB_CatalogPtr myCatalog = make_shared <MyDB_Catalog> (catalogFile);
	return MyDB_Table :: getAllTables (myCatalog);
}

// parses one SQL statement.  Returns nullptr (and fills in errorMessage) on a parse error
inline shared_ptr <SQLStatement> parseQuery (string sql, string &errorMessage) {
	string parseMe = sql;
	parseMe.push_back ('\0');
	yyscan_t scanner;
	LexerExtra extra { "" };
	yylex_init_extra (&extra, &scanner);
	const YY_BUFFER_STATE buffer { yy_scan_string (parseMe.data (), scanner) };
	SQLStatement *final = nullptr;
	const int parseFailed { yyparse (scanner, &final) };
	yy_delete_buffer (buffer, scanner);
	yylex_destroy (scanner);
	if (parseFailed) {
		errorMessage = extra.errorMessage;
		if (final != nullptr)
			delete final;
		return nullptr;
	}
	return shared_ptr <SQLStatement> (final);
}

inline shared_ptr <SQLStatement> parseQuery (string sql) {
	string err;
	return parseQuery (sql, err);
}

// the result of optimizing one query
struct Optimized {

	shared_ptr <SQLStatement> stmt;	// the parsed statement; nullptr if parsing failed
	string error;			// the parse or semantic error, if any
	LogicalOpPtr plan;		// the plan (nullptr if there was an error)
	double cost = -1;		// its cost
	long calls = 0;			// the number of recursive optimizer calls it took
	double seconds = 0;		// and how long

	Optimized (map <string, MyDB_TablePtr> &allTables, string sql, bool memoize = true) {
		stmt = parseQuery (sql, error);
		if (stmt == nullptr) {
			error = "parse error: " + error;
			return;
		}
		if (!stmt->isSFWQuery ()) {
			error = "not a SELECT query";
			return;
		}
		error = stmt->check (allTables);
		if (error != "")
			return;
		stmt->getQuery ().setMemoization (memoize);
		SFWQuery :: resetNumCalls ();
		auto start = chrono :: steady_clock :: now ();
		pair <LogicalOpPtr, double> res = stmt->optimizeQuery (allTables);
		auto stop = chrono :: steady_clock :: now ();
		plan = res.first;
		cost = res.second;
		calls = SFWQuery :: getNumCalls ();
		seconds = chrono :: duration <double> (stop - start).count ();
	}

	bool ok () {return error == "" && plan != nullptr;}

	// runs checkPlan () on this plan (or on another plan/cost for this query)
	bool check (map <string, MyDB_TablePtr> &allTables) {
		return ok () && stmt->checkPlan (plan, cost, allTables);
	}
	bool check (LogicalOpPtr otherPlan, double otherCost, map <string, MyDB_TablePtr> &allTables) {
		return stmt != nullptr && stmt->checkPlan (otherPlan, otherCost, allTables);
	}
};

// every op in a plan, preorder (an op, then its left subtree, then its right subtree)
inline void collectOps (LogicalOpPtr op, vector <LogicalOpPtr> &ops) {
	if (op == nullptr)
		return;
	ops.push_back (op);
	if (op->isJoin ()) {
		collectOps (op->toJoin ()->getLeftInput (), ops);
		collectOps (op->toJoin ()->getRightInput (), ops);
	}
}

inline vector <LogicalOpPtr> collectOps (LogicalOpPtr plan) {
	vector <LogicalOpPtr> ops;
	collectOps (plan, ops);
	return ops;
}

// every table scan in a plan
inline vector <LogicalTableScan *> scans (LogicalOpPtr plan) {
	vector <LogicalTableScan *> res;
	for (auto &op : collectOps (plan))
		if (op->isTableScan ())
			res.push_back (op->toTableScan ());
	return res;
}

// the att names of an op's output table, in order
inline vector <string> schemaNames (LogicalOpPtr op) {
	vector <string> res;
	for (auto &a : op->getOutputTable ()->getSchema ()->getAtts ())
		res.push_back (a.first);
	return res;
}

// the alias of a scan: MyDB_Table :: alias keeps the table name, so the alias is read off the
// prefix (up to the first underscore) of the first att of the aliased input schema
inline string scanAlias (LogicalTableScan *scan) {
	auto &atts = scan->getInputTable ()->getSchema ()->getAtts ();
	if (atts.empty ())
		return "";
	return atts[0].first.substr (0, atts[0].first.find ('_'));
}

// the predicates applied by an op (a scan or a join)
inline vector <ExprTreePtr> opPredicates (LogicalOpPtr op) {
	if (op->isJoin ())
		return op->toJoin ()->getPredicates ();
	if (op->isTableScan ())
		return op->toTableScan ()->getPredicates ();
	return {};
}

// the position of a predicate in the query's getAllPredicates (), by pointer; -1 if absent
inline int predIndex (vector <ExprTreePtr> &allPreds, ExprTreePtr e) {
	for (int i = 0; i < (int) allPreds.size (); i++)
		if (allPreds[i] == e)
			return i;
	return -1;
}

inline bool contains (vector <ExprTreePtr> preds, ExprTreePtr e) {
	for (auto &p : preds)
		if (p == e)
			return true;
	return false;
}

/***** Stage 2: building damaged plans *****/

// copies a plan bottom up.  At every op, f is asked first: if it returns an op, that op is used
// in place of this one (and its subtree); otherwise the op is copied, with copied children
inline LogicalOpPtr rebuild (LogicalOpPtr op, function <LogicalOpPtr (LogicalOpPtr)> f) {
	LogicalOpPtr replacement = f (op);
	if (replacement != nullptr)
		return replacement;
	if (op->isTableScan ()) {
		LogicalTableScan *s = op->toTableScan ();
		vector <ExprTreePtr> preds = s->getPredicates ();
		return make_shared <LogicalTableScan> (s->getInputTable (), s->getOutputTable (), s->getStats (), preds);
	}
	LogicalJoin *j = op->toJoin ();
	vector <ExprTreePtr> preds = j->getPredicates ();
	return make_shared <LogicalJoin> (rebuild (j->getLeftInput (), f), rebuild (j->getRightInput (), f),
		j->getOutputTable (), preds, j->getStats ());
}

// a plain copy of a plan
inline LogicalOpPtr copyPlan (LogicalOpPtr op) {
	return rebuild (op, [] (LogicalOpPtr) {return LogicalOpPtr (nullptr);});
}

// copies a plan, replacing the op target (compared by pointer) with replacement
inline LogicalOpPtr replaceOp (LogicalOpPtr plan, LogicalOpPtr target, LogicalOpPtr replacement) {
	return rebuild (plan, [&] (LogicalOpPtr op) {return op == target ? replacement : LogicalOpPtr (nullptr);});
}

// rebuilds a plan with every op's stats recomputed by MyDB_Stats from its own inputs and its own
// predicates (in the order they are stored); returns the new plan and the sum of its tuple counts
inline pair <LogicalOpPtr, double> restat (LogicalOpPtr op) {
	if (op->isTableScan ()) {
		LogicalTableScan *s = op->toTableScan ();
		vector <ExprTreePtr> preds = s->getPredicates ();
		MyDB_StatsPtr stats = make_shared <MyDB_Stats> (s->getInputTable ())->costSelection (preds);
		return make_pair (make_shared <LogicalTableScan> (s->getInputTable (), s->getOutputTable (), stats, preds),
			stats->getTupleCount ());
	}
	LogicalJoin *j = op->toJoin ();
	auto l = restat (j->getLeftInput ());
	auto r = restat (j->getRightInput ());
	vector <ExprTreePtr> preds = j->getPredicates ();
	MyDB_StatsPtr stats = l.first->getStats ()->costJoin (preds, r.first->getStats ());
	return make_pair (make_shared <LogicalJoin> (l.first, r.first, j->getOutputTable (), preds, stats),
		stats->getTupleCount () + l.second + r.second);
}

// the scan of the given alias (nullptr if there is none)
inline LogicalOpPtr findScan (LogicalOpPtr plan, string alias) {
	for (auto &op : collectOps (plan))
		if (op->isTableScan () && scanAlias (op->toTableScan ()) == alias)
			return op;
	return nullptr;
}

// a new output table with exactly the given atts, in order; each att's type is taken from the
// first of the given tables that has it
inline MyDB_TablePtr tableWithAtts (string name, vector <string> atts, vector <MyDB_TablePtr> from) {
	MyDB_SchemaPtr schema = make_shared <MyDB_Schema> ();
	for (auto &a : atts) {
		bool found = false;
		for (auto &t : from)
			for (auto &b : t->getSchema ()->getAtts ())
				if (!found && b.first == a) {
					schema->appendAtt (b);
					found = true;
				}
	}
	return make_shared <MyDB_Table> (name, name, schema);
}

// a copy of a scan with some of its parts replaced (nullptr / an empty optional keeps the original)
inline LogicalOpPtr scanWith (LogicalOpPtr scanOp, MyDB_TablePtr input, MyDB_TablePtr output,
	MyDB_StatsPtr stats, vector <ExprTreePtr> *preds) {
	LogicalTableScan *s = scanOp->toTableScan ();
	vector <ExprTreePtr> p = preds != nullptr ? *preds : s->getPredicates ();
	return make_shared <LogicalTableScan> (input != nullptr ? input : s->getInputTable (),
		output != nullptr ? output : s->getOutputTable (), stats != nullptr ? stats : s->getStats (), p);
}

/***** Stage 3: comparing plan shape across memoization on/off *****/

// the scan aliases under every op, bottom up
inline void aliasesUnder (LogicalOpPtr op, map <LogicalOp *, set <string>> &under) {
	if (op->isTableScan ()) {
		under[op.get ()] = {scanAlias (op->toTableScan ())};
		return;
	}
	LogicalJoin *j = op->toJoin ();
	aliasesUnder (j->getLeftInput (), under);
	aliasesUnder (j->getRightInput (), under);
	set <string> u = under[j->getLeftInput ().get ()];
	for (auto &a : under[j->getRightInput ().get ()])
		u.insert (a);
	under[op.get ()] = u;
}

// the set of scan aliases anywhere in a plan
inline set <string> scanAliasSet (LogicalOpPtr plan) {
	set <string> res;
	for (auto &s : scans (plan))
		res.insert (scanAlias (s));
	return res;
}

// for every predicate applied somewhere in the plan (keyed by toString, so two separately built
// plans can be compared), the set of scan aliases under the op that applies it
inline map <string, set <string>> predicateAliasSets (LogicalOpPtr plan) {
	map <LogicalOp *, set <string>> under;
	aliasesUnder (plan, under);
	map <string, set <string>> res;
	for (auto &op : collectOps (plan))
		for (auto &p : opPredicates (op))
			res[p->toString ()] = under[op.get ()];
	return res;
}

// relative comparison of two costs
inline bool closeEnough (double a, double b, double rel = 1e-6) {
	double m = max (1.0, max (fabs (a), fabs (b)));
	return fabs (a - b) <= rel * m;
}

#endif
