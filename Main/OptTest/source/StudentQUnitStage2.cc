/****************************************************
** COMP 530 A7 -- Stage 2 tests: checkPlan         **
**                                                 **
** This file is yours (well, your AI's).  Rules:   **
**  - every test is a case in the switch below,    **
**    numbered from 1, each ending in              **
**    FALLTHROUGH_INTENDED; if (runOne) break;     **
**  - every test prints "TEST N..." first and can  **
**    run on its own                               **
**  - expected costs come from Examples.sql (or    **
**    Queries.h), from arithmetic you can check by **
**    hand on the catalog's statistics, or from    **
**    comparing two ways of writing the same       **
**    query; never from running the code under     **
**    test and pasting what it printed             **
**  - helpers go in headers/TestHelpers.h or a new **
**    header under headers/; test code goes only   **
**    in this file                                 **
**                                                 **
**   studentUnitTestStage2          run all        **
**   studentUnitTestStage2 N        start from N   **
**   studentUnitTestStage2 N only   run N and stop **
****************************************************/

#include "QUnit.h"
#include "Queries.h"
#include "TestHelpers.h"
#include <iostream>
#include <map>
#include <set>

#define FALLTHROUGH_INTENDED do {} while (0)

static bool runOne = false;

int main (int argc, char *argv[]) {
	int start = 1;
	if (argc > 1 && argv[1][0] >= '0' && argv[1][0] <= '9') {
		start = atoi (argv[1]);
	}
	if (argc > 2 && string (argv[2]) == "only") {
		runOne = true;
		cout << "running only test " << start << endl;
	} else {
		cout << "start from test " << start << endl;
	}

	QUnit::UnitTest qunit (cerr, QUnit::normal);
	map <string, MyDB_TablePtr> allTables = loadCatalog ("myCat");

	switch (start) {

	case 1:
	{
		// every plan the optimizer produces for Queries.h is correct, so checkPlan accepts it
		cout << "TEST 1...every Queries.h plan accepted..." << flush;
		int accepted = 0;
		for (auto &q : allQueries ()) {
			Optimized o (allTables, q.sql);
			if (o.ok () && o.check (allTables))
				accepted++;
			else
				cout << "\n  " << q.name << " not accepted" << flush;
		}
		cout << accepted << " of 21 accepted" << endl;
		QUNIT_IS_EQUAL (accepted, 21);
	}
	FALLTHROUGH_INTENDED;
	if (runOne) break;

	case 2:
	{
		// E4's plan with its own cost is accepted; with the cost off by one it is rejected
		cout << "TEST 2...E4 cost, and cost + 1..." << flush;
		Optimized o (allTables, query ("E4").sql);
		QUNIT_IS_TRUE (o.ok ());
		if (o.ok ()) {
			bool good = o.check (o.plan, o.cost, allTables);
			bool bad = o.check (o.plan, o.cost + 1, allTables);
			cout << (good ? "accepted" : "REJECTED") << ", cost + 1 " << (bad ? "ACCEPTED" : "rejected") << endl;
			QUNIT_IS_TRUE (good);
			QUNIT_IS_TRUE (!bad);
		}
	}
	FALLTHROUGH_INTENDED;
	if (runOne) break;

	case 3:
	{
		// M4 with the FRANCE selection moved from the scan of n up to the join: worse, but correct.
		// The scan of n now also has to output n_n_name, for the join to apply FRANCE; the new
		// stats and cost come from MyDB_Stats (restat)
		cout << "TEST 3...M4, FRANCE at the join..." << flush;
		Optimized o (allTables, query ("M4").sql);
		QUNIT_IS_TRUE (o.ok ());
		if (o.ok ()) {
			LogicalOpPtr n = findScan (o.plan, "n");
			QUNIT_IS_TRUE (n != nullptr && o.plan->isJoin ());
			vector <ExprTreePtr> none;
			LogicalOpPtr newN = scanWith (n, nullptr, tableWithAtts ("scan_n", {"n_n_nationkey", "n_n_name"},
				{n->toTableScan ()->getInputTable ()}), nullptr, &none);
			LogicalJoin *j = o.plan->toJoin ();
			LogicalOpPtr l = j->getLeftInput () == n ? newN : j->getLeftInput ();
			LogicalOpPtr r = j->getRightInput () == n ? newN : j->getRightInput ();
			vector <ExprTreePtr> preds = o.stmt->getQuery ().getAllPredicates ();
			LogicalOpPtr moved = make_shared <LogicalJoin> (l, r, j->getOutputTable (), preds, j->getStats ());
			auto rs = restat (moved);
			bool got = o.check (rs.first, rs.second, allTables);
			cout << "cost " << rs.second << " (optimal " << o.cost << "), " << (got ? "accepted" : "REJECTED") << endl;
			QUNIT_IS_TRUE (rs.second > o.cost);
			QUNIT_IS_TRUE (got);
		}
	}
	FALLTHROUGH_INTENDED;
	if (runOne) break;

	case 4:
	{
		// a plan checked against a separate parse of the same query: the predicates are different
		// objects with the same text, so they must be compared by toString, not by pointer
		cout << "TEST 4...plans checked by a second parse..." << flush;
		for (string name : {"E5", "M3"}) {
			Optimized a (allTables, query (name).sql);
			Optimized b (allTables, query (name).sql);
			QUNIT_IS_TRUE (a.ok () && b.ok ());
			if (a.ok () && b.ok ()) {
				bool got = b.check (a.plan, a.cost, allTables);
				cout << name << " " << (got ? "accepted" : "REJECTED") << "..." << flush;
				QUNIT_IS_TRUE (got);
			}
		}
		cout << endl;
	}
	FALLTHROUGH_INTENDED;
	if (runOne) break;

	case 5:
	{
		// a predicate that mentions no table is fine anywhere its (zero) tables are scanned
		cout << "TEST 5...constant predicate..." << flush;
		Optimized o (allTables, "select r.r_name from region as r, nation as n where 1 < 2");
		QUNIT_IS_TRUE (o.ok ());
		bool got = o.check (allTables);
		cout << (got ? "accepted" : "REJECTED") << endl;
		QUNIT_IS_TRUE (got);
	}
	FALLTHROUGH_INTENDED;
	if (runOne) break;

	case 6:
	{
		// M4 with the scan of s reading supplier un-aliased (atts s_suppkey, ...): rejected
		cout << "TEST 6...un-aliased scan..." << flush;
		Optimized o (allTables, query ("M4").sql);
		QUNIT_IS_TRUE (o.ok ());
		if (o.ok ()) {
			LogicalOpPtr s = findScan (o.plan, "s");
			QUNIT_IS_TRUE (s != nullptr);
			LogicalOpPtr bad = replaceOp (o.plan, s, scanWith (s, allTables["supplier"], nullptr, nullptr, nullptr));
			bool got = o.check (bad, o.cost, allTables);
			cout << (got ? "ACCEPTED" : "rejected") << endl;
			QUNIT_IS_TRUE (!got);
		}
	}
	FALLTHROUGH_INTENDED;
	if (runOne) break;

	case 7:
	{
		// M6 (region as r) as a join of its scan with a copy of the same scan: r scanned twice
		cout << "TEST 7...repeated scan..." << flush;
		Optimized o (allTables, query ("M6").sql);
		QUNIT_IS_TRUE (o.ok ());
		if (o.ok ()) {
			vector <ExprTreePtr> none;
			LogicalOpPtr twice = make_shared <LogicalJoin> (copyPlan (o.plan), copyPlan (o.plan),
				tableWithAtts ("join_r_r", {"r_r_name"}, {o.plan->getOutputTable ()}), none,
				o.plan->getStats ());
			auto rs = restat (twice);
			bool got = o.check (rs.first, rs.second, allTables);
			cout << (got ? "ACCEPTED" : "rejected") << endl;
			QUNIT_IS_TRUE (!got);
		}
	}
	FALLTHROUGH_INTENDED;
	if (runOne) break;

	case 8:
	{
		// M1 with the root replaced by its left input alone: one of n and r is never scanned
		cout << "TEST 8...missing scan..." << flush;
		Optimized o (allTables, query ("M1").sql);
		QUNIT_IS_TRUE (o.ok () && o.plan->isJoin ());
		if (o.ok () && o.plan->isJoin ()) {
			auto rs = restat (copyPlan (o.plan->toJoin ()->getLeftInput ()));
			bool got = o.check (rs.first, rs.second, allTables);
			cout << (got ? "ACCEPTED" : "rejected") << endl;
			QUNIT_IS_TRUE (!got);
		}
	}
	FALLTHROUGH_INTENDED;
	if (runOne) break;

	case 9:
	{
		// M4 with FRANCE dropped from the scan of n (and so from the plan): rejected
		cout << "TEST 9...missing predicate..." << flush;
		Optimized o (allTables, query ("M4").sql);
		QUNIT_IS_TRUE (o.ok ());
		if (o.ok ()) {
			LogicalOpPtr n = findScan (o.plan, "n");
			vector <ExprTreePtr> none;
			auto rs = restat (replaceOp (o.plan, n, scanWith (n, nullptr, nullptr, nullptr, &none)));
			bool got = o.check (rs.first, rs.second, allTables);
			cout << (got ? "ACCEPTED" : "rejected") << endl;
			QUNIT_IS_TRUE (!got);
		}
	}
	FALLTHROUGH_INTENDED;
	if (runOne) break;

	case 10:
	{
		// M4 with FRANCE applied at the scan of n and again at the join (the scan of n outputs
		// n_n_name, so only the repeated predicate is wrong): rejected
		cout << "TEST 10...repeated predicate..." << flush;
		Optimized o (allTables, query ("M4").sql);
		QUNIT_IS_TRUE (o.ok () && o.plan->isJoin ());
		if (o.ok () && o.plan->isJoin ()) {
			LogicalOpPtr n = findScan (o.plan, "n");
			LogicalOpPtr newN = scanWith (n, nullptr, tableWithAtts ("scan_n", {"n_n_nationkey", "n_n_name"},
				{n->toTableScan ()->getInputTable ()}), nullptr, nullptr);
			LogicalJoin *j = o.plan->toJoin ();
			LogicalOpPtr l = j->getLeftInput () == n ? newN : j->getLeftInput ();
			LogicalOpPtr r = j->getRightInput () == n ? newN : j->getRightInput ();
			vector <ExprTreePtr> preds = o.stmt->getQuery ().getAllPredicates ();
			auto rs = restat (make_shared <LogicalJoin> (l, r, j->getOutputTable (), preds, j->getStats ()));
			bool got = o.check (rs.first, rs.second, allTables);
			cout << (got ? "ACCEPTED" : "rejected") << endl;
			QUNIT_IS_TRUE (!got);
		}
	}
	FALLTHROUGH_INTENDED;
	if (runOne) break;

	case 11:
	{
		// M5 with the join predicate c1.c_nationkey = c2.c_nationkey moved down to the scan of c1,
		// where c2 is not available.  Schemas are cut to what is needed and stats recomputed, so
		// the misplaced predicate is the only thing wrong: rejected
		cout << "TEST 11...misplaced predicate..." << flush;
		Optimized o (allTables, query ("M5").sql);
		QUNIT_IS_TRUE (o.ok () && o.plan->isJoin ());
		if (o.ok () && o.plan->isJoin ()) {
			vector <ExprTreePtr> all = o.stmt->getQuery ().getAllPredicates ();	// join pred, then c1 name
			vector <ExprTreePtr> none;
			LogicalOpPtr c1 = findScan (o.plan, "c1"), c2 = findScan (o.plan, "c2");
			LogicalOpPtr newC1 = scanWith (c1, nullptr, tableWithAtts ("scan_c1", {"c1_c_name"},
				{c1->toTableScan ()->getInputTable ()}), nullptr, &all);
			LogicalOpPtr newC2 = scanWith (c2, nullptr, tableWithAtts ("scan_c2", {"c2_c_name"},
				{c2->toTableScan ()->getInputTable ()}), nullptr, &none);
			LogicalJoin *j = o.plan->toJoin ();
			LogicalOpPtr l = j->getLeftInput () == c1 ? newC1 : newC2;
			LogicalOpPtr r = j->getLeftInput () == c1 ? newC2 : newC1;
			auto rs = restat (make_shared <LogicalJoin> (l, r, j->getOutputTable (), none, j->getStats ()));
			bool got = o.check (rs.first, rs.second, allTables);
			cout << "cost " << rs.second << ", " << (got ? "ACCEPTED" : "rejected") << endl;
			QUNIT_IS_TRUE (!got);
		}
	}
	FALLTHROUGH_INTENDED;
	if (runOne) break;

	case 12:
	{
		// M4 with the root producing s_s_address as well as s_s_name: rejected
		cout << "TEST 12...extra output att..." << flush;
		Optimized o (allTables, query ("M4").sql);
		QUNIT_IS_TRUE (o.ok () && o.plan->isJoin ());
		if (o.ok () && o.plan->isJoin ()) {
			LogicalJoin *j = o.plan->toJoin ();
			LogicalOpPtr s = findScan (o.plan, "s");
			vector <ExprTreePtr> preds = j->getPredicates ();
			LogicalOpPtr bad = make_shared <LogicalJoin> (copyPlan (j->getLeftInput ()), copyPlan (j->getRightInput ()),
				tableWithAtts ("join_n_s", {"s_s_name", "s_s_address"}, {s->toTableScan ()->getInputTable ()}),
				preds, j->getStats ());
			bool got = o.check (bad, o.cost, allTables);
			cout << (got ? "ACCEPTED" : "rejected") << endl;
			QUNIT_IS_TRUE (!got);
		}
	}
	FALLTHROUGH_INTENDED;
	if (runOne) break;

	case 13:
	{
		// M4 with the scan of n producing no atts, so n_n_nationkey is missing for the join: rejected
		cout << "TEST 13...missing output att..." << flush;
		Optimized o (allTables, query ("M4").sql);
		QUNIT_IS_TRUE (o.ok ());
		if (o.ok ()) {
			LogicalOpPtr n = findScan (o.plan, "n");
			LogicalOpPtr bad = replaceOp (o.plan, n, scanWith (n, nullptr, tableWithAtts ("scan_n", {}, {}),
				nullptr, nullptr));
			bool got = o.check (bad, o.cost, allTables);
			cout << (got ? "ACCEPTED" : "rejected") << endl;
			QUNIT_IS_TRUE (!got);
		}
	}
	FALLTHROUGH_INTENDED;
	if (runOne) break;

	case 14:
	{
		// M4 with the scan of n storing the stats of nation with no selection (25 tuples); the
		// claimed cost is still the true one: rejected
		cout << "TEST 14...wrong stored tuple count..." << flush;
		Optimized o (allTables, query ("M4").sql);
		QUNIT_IS_TRUE (o.ok ());
		if (o.ok ()) {
			LogicalOpPtr n = findScan (o.plan, "n");
			MyDB_StatsPtr unselected = make_shared <MyDB_Stats> (n->toTableScan ()->getInputTable ());
			cout << unselected->getTupleCount () << " tuples stored..." << flush;
			LogicalOpPtr bad = replaceOp (o.plan, n, scanWith (n, nullptr, nullptr, unselected, nullptr));
			bool got = o.check (bad, o.cost, allTables);
			cout << (got ? "ACCEPTED" : "rejected") << endl;
			QUNIT_IS_TRUE (!got);
		}
	}
	FALLTHROUGH_INTENDED;
	if (runOne) break;

	case 15:
	{
		// M6 with the scan's stats computed from region aliased as x: the tuple count is right (5),
		// but the stats have no r_r_name, so its distinct values do not match: rejected
		cout << "TEST 15...wrong stored distinct values..." << flush;
		Optimized o (allTables, query ("M6").sql);
		QUNIT_IS_TRUE (o.ok ());
		if (o.ok ()) {
			vector <ExprTreePtr> none;
			MyDB_StatsPtr asX = make_shared <MyDB_Stats> (allTables["region"]->alias ("x"))->costSelection (none);
			cout << asX->getTupleCount () << " tuples stored (plan says " << o.plan->getStats ()->getTupleCount () <<
				")..." << flush;
			QUNIT_IS_TRUE (closeEnough (asX->getTupleCount (), o.plan->getStats ()->getTupleCount (), 1e-6));
			LogicalOpPtr bad = scanWith (o.plan, nullptr, nullptr, asX, nullptr);
			bool got = o.check (bad, o.cost, allTables);
			cout << (got ? "ACCEPTED" : "rejected") << endl;
			QUNIT_IS_TRUE (!got);
		}
	}
	FALLTHROUGH_INTENDED;
	if (runOne) break;

	case 16:
	{
		// M4 with the root producing s_s_name twice: as a set the schema is right, but the second
		// copy is an extra att: rejected
		cout << "TEST 16...duplicate output att..." << flush;
		Optimized o (allTables, query ("M4").sql);
		QUNIT_IS_TRUE (o.ok () && o.plan->isJoin ());
		if (o.ok () && o.plan->isJoin ()) {
			LogicalJoin *j = o.plan->toJoin ();
			LogicalOpPtr s = findScan (o.plan, "s");
			vector <ExprTreePtr> preds = j->getPredicates ();
			MyDB_TablePtr twice = tableWithAtts ("join_n_s", {"s_s_name", "s_s_name"}, {s->toTableScan ()->getInputTable ()});
			QUNIT_IS_EQUAL ((int) twice->getSchema ()->getAtts ().size (), 2);
			LogicalOpPtr bad = make_shared <LogicalJoin> (copyPlan (j->getLeftInput ()), copyPlan (j->getRightInput ()),
				twice, preds, j->getStats ());
			bool got = o.check (bad, o.cost, allTables);
			cout << (got ? "ACCEPTED" : "rejected") << endl;
			QUNIT_IS_TRUE (!got);
		}
	}
	FALLTHROUGH_INTENDED;
	if (runOne) break;

	default:
		break;
	}

	return qunit.errors ();
}
