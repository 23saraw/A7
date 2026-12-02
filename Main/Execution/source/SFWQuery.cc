#ifndef SFW_QUERY_CC
#define SFW_QUERY_CC

#include "ParserTypes.h"
#include <cfloat>
#include <map>
#include <set>

// The query optimizer: Stage 1 (the exhaustive enumeration algorithm) and Stage 3 (memoization).
// Your code goes in this file.  The interface, with comments, is in headers/SFWQuery.h; the
// algorithm is in the handout; the plan data structures are in MyDB_LogicalOps.h, and the
// costing is done for you by MyDB_Stats (MyDB_Stats.h, MyDB_Stats.cc).

// the number of calls to the recursive step that did their own work (that is, were not
// answered from the memo table).  Increment numCalls at the start of every such call
static long numCalls = 0;
long SFWQuery :: getNumCalls () {return numCalls;}
void SFWQuery :: resetNumCalls () {numCalls = 0;}

// Stage 3: the memo table.  Keyed by the set of aliases being optimized (see the recursive step
// for why that alone is a sound key); the value is the pair a real call for that subset returns.
// Cleared at the top of the single-argument optimizeQueryPlan on every call, memoization on or
// off, so a later query can never be served a plan computed for a different query's C and A.
static map <set <string>, pair <LogicalOpPtr, double>> memo;

// collects every identifier in an expression tree, in tree order (LHS, RHS, child)
static void collectIds (ExprTreePtr e, vector <ExprTreePtr> &ids) {
	if (e == nullptr)
		return;
	if (e->isId ()) {
		ids.push_back (e);
		return;
	}
	collectIds (e->getLHS (), ids);
	collectIds (e->getRHS (), ids);
	collectIds (e->getChild (), ids);
}

// the aliases in a (by alias) table map, in map order, joined with underscores
static string aliasString (map <string, MyDB_TablePtr> &tables) {
	string res;
	for (auto &t : tables) {
		if (res != "")
			res += "_";
		res += t.first;
	}
	return res;
}

// does this disjunction reference at least one of the aliases in the given map?
static bool referencesAny (ExprTreePtr e, map <string, MyDB_TablePtr> &tables) {
	for (auto &t : tables)
		if (e->referencesTable (t.first))
			return true;
	return false;
}

// the atts of the tables in side, in alias (map) order and schema order, that are in A or are
// needed by topCNF
static MyDB_SchemaPtr neededAtts (map <string, MyDB_TablePtr> &side, set <string> &needed) {
	MyDB_SchemaPtr res = make_shared <MyDB_Schema> ();
	for (auto &t : side)
		for (auto &att : t.second->getSchema ()->getAtts ())
			if (needed.count (att.first) > 0)
				res->appendAtt (att);
	return res;
}

// builds and optimizes a logical query plan for a SFW query, returning the logical query plan
// and its cost.  allTables is every table in the database, by table NAME; the query's tables
// are in tablesToProcess as (name, alias) pairs, and its predicates in getAllPredicates ()
pair <LogicalOpPtr, double> SFWQuery :: optimizeQueryPlan (map <string, MyDB_TablePtr> &allTables) {

	memo.clear ();

	// T: the query's tables, keyed by alias, each renamed with MyDB_Table :: alias
	map <string, MyDB_TablePtr> aliasedTables;
	for (auto &p : getTables ())
		aliasedTables[p.second] = allTables[p.first]->alias (p.second);

	// A: every identifier in the SELECT and GROUP BY lists, no duplicates, with its type
	// copied from the aliased table's schema
	vector <ExprTreePtr> ids;
	for (auto &e : valuesToSelect)
		collectIds (e, ids);
	for (auto &e : groupingClauses)
		collectIds (e, ids);
	MyDB_SchemaPtr totSchema = make_shared <MyDB_Schema> ();
	set <string> seen;
	for (auto &id : ids) {
		string name = id->getId ();
		if (seen.count (name) > 0)
			continue;
		seen.insert (name);
		for (auto &att : aliasedTables[id->getTable ()]->getSchema ()->getAtts ())
			if (att.first == name)
				totSchema->appendAtt (att);
	}

	// C: every predicate, ON conditions first, then the WHERE clause
	vector <ExprTreePtr> allPreds = getAllPredicates ();

	return optimizeQueryPlan (aliasedTables, totSchema, allPreds);
}

// the recursive step
pair <LogicalOpPtr, double> SFWQuery :: optimizeQueryPlan (map <string, MyDB_TablePtr> &allTables,
	MyDB_SchemaPtr totSchema, vector <ExprTreePtr> &allDisjunctions) {

	// the memo key: the set of aliases in T.  Not allTables itself (its values are fixed once
	// the aliases are known) and not aliasString (two alias sets could join to the same string
	// if an alias contains an underscore).  Sound because leftCNF/topCNF/leftAtts/rightAtts for
	// a subset depend only on the subset and the query's original C and A, never on which split
	// produced the subset -- so the same key always has the same answer.
	set <string> key;
	if (memoizationIsOn ()) {
		for (auto &t : allTables)
			key.insert (t.first);
		auto found = memo.find (key);
		if (found != memo.end ())
			return found->second;
	}

	numCalls++;

	pair <LogicalOpPtr, double> result;

	// one table: a scan applying all of C, producing A
	if (allTables.size () == 1) {
		auto &t = *allTables.begin ();
		MyDB_StatsPtr stats = make_shared <MyDB_Stats> (t.second)->costSelection (allDisjunctions);
		string name = "scan_" + t.first;
		MyDB_TablePtr outTable = make_shared <MyDB_Table> (name, name, totSchema);
		LogicalOpPtr op = make_shared <LogicalTableScan> (t.second, outTable, stats, allDisjunctions);
		result = make_pair (op, stats->getTupleCount ());
		if (memoizationIsOn ())
			memo[key] = result;
		return result;
	}

	LogicalOpPtr bestOp = nullptr;
	double bestCost = DBL_MAX;

	// the atts in A, by name
	set <string> inA;
	for (auto &att : totSchema->getAtts ())
		inA.insert (att.first);

	// the aliases of T, in map order
	vector <string> aliases;
	for (auto &t : allTables)
		aliases.push_back (t.first);
	int n = aliases.size ();
	string outName = "join_" + aliasString (allTables);

	// every split: bit i set means alias i goes left
	for (unsigned long mask = 1; mask < (1ul << n) - 1; mask++) {

		map <string, MyDB_TablePtr> left, right;
		for (int i = 0; i < n; i++) {
			if (mask & (1ul << i))
				left[aliases[i]] = allTables[aliases[i]];
			else
				right[aliases[i]] = allTables[aliases[i]];
		}

		// split C in one front-to-back pass, keeping the original relative order
		vector <ExprTreePtr> leftCNF, rightCNF, topCNF;
		for (auto &d : allDisjunctions) {
			bool l = referencesAny (d, left);
			bool r = referencesAny (d, right);
			if (l && !r)
				leftCNF.push_back (d);
			else if (r && !l)
				rightCNF.push_back (d);
			else
				topCNF.push_back (d);
		}

		// the atts each side must produce: those in A or needed by topCNF
		set <string> needed = inA;
		for (auto &d : topCNF) {
			vector <ExprTreePtr> ids;
			collectIds (d, ids);
			for (auto &id : ids)
				needed.insert (id->getId ());
		}
		MyDB_SchemaPtr leftAtts = neededAtts (left, needed);
		MyDB_SchemaPtr rightAtts = neededAtts (right, needed);

		pair <LogicalOpPtr, double> leftRes = optimizeQueryPlan (left, leftAtts, leftCNF);
		pair <LogicalOpPtr, double> rightRes = optimizeQueryPlan (right, rightAtts, rightCNF);

		MyDB_StatsPtr myStats = leftRes.first->getStats ()->costJoin (topCNF, rightRes.first->getStats ());
		double myCost = myStats->getTupleCount () + leftRes.second + rightRes.second;

		if (myCost < bestCost) {
			MyDB_TablePtr outTable = make_shared <MyDB_Table> (outName, outName, totSchema);
			bestOp = make_shared <LogicalJoin> (leftRes.first, rightRes.first, outTable, topCNF, myStats);
			bestCost = myCost;
		}
	}

	result = make_pair (bestOp, bestCost);
	if (memoizationIsOn ())
		memo[key] = result;
	return result;
}

#endif
