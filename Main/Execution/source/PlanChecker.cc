#ifndef PLAN_CHECKER_CC
#define PLAN_CHECKER_CC

#include "ParserTypes.h"
#include <algorithm>
#include <cmath>
#include <iomanip>
#include <map>
#include <set>

// The plan checker (Stage 2).  Your code goes in this file.  The contract is in
// headers/SFWQuery.h, above the declaration of checkPlan ().  Print a message for every
// violation you find, and return true only if there were none.

// relative comparison of two doubles: the closeEnough formula, at a relative 1e-9 (the
// recomputation does the same arithmetic as the optimizer, and 1e-9 still catches a cost off by
// one on the most expensive example)
static bool closeDoubles (double a, double b) {
	double m = max (1.0, max (fabs (a), fabs (b)));
	return fabs (a - b) <= 1e-9 * m;
}

// every identifier in an expression tree
static void checkerIds (ExprTreePtr e, vector <ExprTreePtr> &ids) {
	if (e == nullptr)
		return;
	if (e->isId ()) {
		ids.push_back (e);
		return;
	}
	checkerIds (e->getLHS (), ids);
	checkerIds (e->getRHS (), ids);
	checkerIds (e->getChild (), ids);
}

// every op in the plan, preorder
static void checkerOps (LogicalOpPtr op, vector <LogicalOpPtr> &ops) {
	if (op == nullptr)
		return;
	ops.push_back (op);
	if (op->isJoin ()) {
		checkerOps (op->toJoin ()->getLeftInput (), ops);
		checkerOps (op->toJoin ()->getRightInput (), ops);
	}
}

static vector <ExprTreePtr> opPreds (LogicalOpPtr op) {
	if (op->isJoin ())
		return op->toJoin ()->getPredicates ();
	if (op->isTableScan ())
		return op->toTableScan ()->getPredicates ();
	return {};
}

static set <string> schemaSet (MyDB_TablePtr t) {
	set <string> res;
	for (auto &a : t->getSchema ()->getAtts ())
		res.insert (a.first);
	return res;
}

static string setString (set <string> s) {
	string res = "{";
	for (auto &a : s)
		res += (res == "{" ? "" : ", ") + a;
	return res + "}";
}

bool SFWQuery :: checkPlan (LogicalOpPtr plan, double claimedCost, map <string, MyDB_TablePtr> &allTables) {

	bool ok = true;
	if (plan == nullptr) {
		cout << "checkPlan: the plan is empty\n";
		return false;
	}

	vector <LogicalOpPtr> ops;
	checkerOps (plan, ops);
	for (auto &op : ops) {
		if (!op->isJoin () && !op->isTableScan ()) {
			cout << "checkPlan: an op is neither a scan nor a join\n";
			return false;
		}
		if (op->isJoin () && (op->toJoin ()->getLeftInput () == nullptr ||
			op->toJoin ()->getRightInput () == nullptr)) {
			cout << "checkPlan: a join is missing an input\n";
			return false;
		}
	}

	/***** rule 11: every (table, alias) pair is scanned exactly once, under its alias *****/

	vector <pair <string, string>> &pairs = getTables ();
	vector <MyDB_TablePtr> expected;
	for (auto &p : pairs)
		expected.push_back (allTables.count (p.first) > 0 ? allTables[p.first]->alias (p.second) : nullptr);

	map <LogicalOp *, int> matched;		// scan -> index of the pair it matches, -1 if none
	vector <int> timesScanned (pairs.size (), 0);
	for (auto &op : ops) {
		if (!op->isTableScan ())
			continue;
		LogicalTableScan *scan = op->toTableScan ();
		int which = -1;
		for (int i = 0; i < (int) pairs.size () && which < 0; i++)
			if (expected[i] != nullptr && scan->getInputTableName () == pairs[i].first &&
				schemaSet (scan->getInputTable ()) == schemaSet (expected[i]))
				which = i;
		matched[op.get ()] = which;
		if (which < 0) {
			cout << "checkPlan: extra scan of " << scan->getInputTableName () << " with atts " <<
				setString (schemaSet (scan->getInputTable ())) << " matches no table in the query\n";
			ok = false;
		} else
			timesScanned[which]++;
	}
	for (int i = 0; i < (int) pairs.size (); i++) {
		if (timesScanned[i] != 1) {
			cout << "checkPlan: " << pairs[i].first << " as " << pairs[i].second << " is scanned " <<
				timesScanned[i] << " times\n";
			ok = false;
		}
	}

	// the aliases scanned under each op
	map <LogicalOp *, set <string>> under;
	for (int i = ops.size () - 1; i >= 0; i--) {
		LogicalOpPtr op = ops[i];
		if (op->isTableScan ()) {
			int which = matched[op.get ()];
			if (which >= 0)
				under[op.get ()].insert (pairs[which].second);
		} else {
			for (auto &a : under[op->toJoin ()->getLeftInput ().get ()])
				under[op.get ()].insert (a);
			for (auto &a : under[op->toJoin ()->getRightInput ().get ()])
				under[op.get ()].insert (a);
		}
	}

	/***** rule 12: every predicate applied exactly once, where its tables are available *****/

	vector <ExprTreePtr> allPreds = getAllPredicates ();
	vector <string> predStrings;
	map <string, int> queryCount, planCount;
	for (auto &p : allPreds) {
		predStrings.push_back (p->toString ());
		queryCount[p->toString ()]++;
	}
	for (auto &op : ops) {
		for (auto &p : opPreds (op)) {
			planCount[p->toString ()]++;
			vector <ExprTreePtr> ids;
			checkerIds (p, ids);
			for (auto &id : ids) {
				if (under[op.get ()].count (id->getTable ()) == 0) {
					cout << "checkPlan: predicate " << p->toString () << " refers to " << id->getTable () <<
						", which is not scanned under the op that applies it\n";
					ok = false;
					break;
				}
			}
		}
	}
	set <string> allStrings;
	for (auto &a : queryCount) allStrings.insert (a.first);
	for (auto &a : planCount) allStrings.insert (a.first);
	for (auto &s : allStrings) {
		if (queryCount[s] != planCount[s]) {
			cout << "checkPlan: predicate " << s << " is in the query " << queryCount[s] <<
				" times but applied in the plan " << planCount[s] << " times\n";
			ok = false;
		}
	}

	/***** rule 13: every op's output schema is exactly the atts needed above it *****/

	// the atts of the tables scanned under each op
	map <LogicalOp *, set <string>> attsUnder;
	for (auto &op : ops)
		for (auto &alias : under[op.get ()])
			for (int i = 0; i < (int) pairs.size (); i++)
				if (pairs[i].second == alias && expected[i] != nullptr)
					for (auto &a : schemaSet (expected[i]))
						attsUnder[op.get ()].insert (a);

	map <LogicalOp *, set <string>> needed;
	vector <ExprTreePtr> topIds;
	for (auto &e : valuesToSelect)
		checkerIds (e, topIds);
	for (auto &e : groupingClauses)
		checkerIds (e, topIds);
	for (auto &id : topIds)
		needed[plan.get ()].insert (id->getId ());

	// preorder, so a parent's need is known before its children's
	for (auto &op : ops) {
		set <string> &need = needed[op.get ()];
		set <string> have = schemaSet (op->getOutputTable ());
		map <string, int> attCount;
		for (auto &a : op->getOutputTable ()->getSchema ()->getAtts ())
			if (++attCount[a.first] == 2) {
				cout << "checkPlan: output table " << op->getOutputTable ()->getName () << " has " <<
					a.first << " more than once\n";
				ok = false;
			}
		if (have != need) {
			cout << "checkPlan: output table " << op->getOutputTable ()->getName () << " has atts " <<
				setString (have) << " but needs exactly " << setString (need) << "\n";
			ok = false;
		}
		if (op->isJoin ()) {
			set <string> passDown = need;
			for (auto &p : op->toJoin ()->getPredicates ()) {
				vector <ExprTreePtr> ids;
				checkerIds (p, ids);
				for (auto &id : ids)
					passDown.insert (id->getId ());
			}
			for (LogicalOpPtr child : {op->toJoin ()->getLeftInput (), op->toJoin ()->getRightInput ()})
				for (auto &a : passDown)
					if (attsUnder[child.get ()].count (a) > 0)
						needed[child.get ()].insert (a);
		}
	}

	/***** rule 14: every op's stats are what MyDB_Stats computes, and they sum to claimedCost *****/

	// puts a list of predicates back into getAllPredicates () order (unknown ones at the end)
	auto inQueryOrder = [&] (vector <ExprTreePtr> preds) {
		vector <pair <int, int>> keyed;
		for (int i = 0; i < (int) preds.size (); i++) {
			int pos = predStrings.size ();
			for (int j = 0; j < (int) predStrings.size (); j++)
				if (predStrings[j] == preds[i]->toString ()) {
					pos = j;
					break;
				}
			keyed.push_back (make_pair (pos, i));
		}
		stable_sort (keyed.begin (), keyed.end ());
		vector <ExprTreePtr> res;
		for (auto &k : keyed)
			res.push_back (preds[k.second]);
		return res;
	};

	// recomputed stats, bottom up; nullptr where skipped (an unmatched scan at or below the op)
	map <LogicalOp *, MyDB_StatsPtr> recomputed;
	bool skipped = false;
	double total = 0;
	for (int i = ops.size () - 1; i >= 0; i--) {
		LogicalOpPtr op = ops[i];
		vector <ExprTreePtr> preds = inQueryOrder (opPreds (op));
		MyDB_StatsPtr mine = nullptr;
		if (op->isTableScan ()) {
			int which = matched[op.get ()];
			if (which >= 0)
				mine = make_shared <MyDB_Stats> (expected[which])->costSelection (preds);
		} else {
			MyDB_StatsPtr l = recomputed[op->toJoin ()->getLeftInput ().get ()];
			MyDB_StatsPtr r = recomputed[op->toJoin ()->getRightInput ().get ()];
			if (l != nullptr && r != nullptr)
				mine = l->costJoin (preds, r);
		}
		recomputed[op.get ()] = mine;
		if (mine == nullptr) {
			skipped = true;
			continue;
		}
		total += mine->getTupleCount ();

		MyDB_StatsPtr stored = op->getStats ();
		string name = op->getOutputTable ()->getName ();
		if (stored == nullptr) {
			cout << "checkPlan: " << name << " has no stats\n";
			ok = false;
			continue;
		}
		if (!closeDoubles (stored->getTupleCount (), mine->getTupleCount ())) {
			cout << "checkPlan: " << name << " says " << stored->getTupleCount () << " tuples, but MyDB_Stats gives " <<
				mine->getTupleCount () << "\n";
			ok = false;
		}
		for (auto &a : op->getOutputTable ()->getSchema ()->getAtts ()) {
			if (!closeDoubles (stored->getAttVals (a.first), mine->getAttVals (a.first))) {
				cout << "checkPlan: " << name << " says " << a.first << " has " << stored->getAttVals (a.first) <<
					" distinct values, but MyDB_Stats gives " << mine->getAttVals (a.first) << "\n";
				ok = false;
			}
		}
	}

	if (!skipped && !closeDoubles (total, claimedCost)) {
		cout << setprecision (15) << "checkPlan: the claimed cost is " << claimedCost <<
			", but the ops' tuple counts sum to " << total << setprecision (6) << "\n";
		ok = false;
	}

	return ok;
}

#endif
