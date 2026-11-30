/****************************************************
** COMP 530 A7 -- Stage 1 tests: the optimizer     **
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
**   studentUnitTestStage1          run all        **
**   studentUnitTestStage1 N        start from N   **
**   studentUnitTestStage1 N only   run N and stop **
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
		// E1: cost from Examples.sql (Queries.h), and checkPlan accepts the plan (Stage 2)
		cout << "TEST 1...E1..." << flush;
		Optimized o (allTables, query ("E1").sql);
		QUNIT_IS_TRUE (o.ok ());
		if (o.ok ()) {
			cout << "cost " << o.cost << ", expected " << query ("E1").cost << endl;
			QUNIT_IS_TRUE (closeEnough (o.cost, query ("E1").cost, 1e-6));
		} else
			cout << o.error << endl;
		QUNIT_IS_TRUE (o.check (allTables));
	}
	FALLTHROUGH_INTENDED;
	if (runOne) break;
	case 2:
	{
		// E2: cost from Examples.sql (Queries.h), and checkPlan accepts the plan (Stage 2)
		cout << "TEST 2...E2..." << flush;
		Optimized o (allTables, query ("E2").sql);
		QUNIT_IS_TRUE (o.ok ());
		if (o.ok ()) {
			cout << "cost " << o.cost << ", expected " << query ("E2").cost << endl;
			QUNIT_IS_TRUE (closeEnough (o.cost, query ("E2").cost, 1e-6));
		} else
			cout << o.error << endl;
		QUNIT_IS_TRUE (o.check (allTables));
	}
	FALLTHROUGH_INTENDED;
	if (runOne) break;
	case 3:
	{
		// E3: cost from Examples.sql (Queries.h), and checkPlan accepts the plan (Stage 2)
		cout << "TEST 3...E3..." << flush;
		Optimized o (allTables, query ("E3").sql);
		QUNIT_IS_TRUE (o.ok ());
		if (o.ok ()) {
			cout << "cost " << o.cost << ", expected " << query ("E3").cost << endl;
			QUNIT_IS_TRUE (closeEnough (o.cost, query ("E3").cost, 1e-6));
		} else
			cout << o.error << endl;
		QUNIT_IS_TRUE (o.check (allTables));
	}
	FALLTHROUGH_INTENDED;
	if (runOne) break;
	case 4:
	{
		// E4: cost from Examples.sql (Queries.h), and checkPlan accepts the plan (Stage 2)
		cout << "TEST 4...E4..." << flush;
		Optimized o (allTables, query ("E4").sql);
		QUNIT_IS_TRUE (o.ok ());
		if (o.ok ()) {
			cout << "cost " << o.cost << ", expected " << query ("E4").cost << endl;
			QUNIT_IS_TRUE (closeEnough (o.cost, query ("E4").cost, 1e-6));
		} else
			cout << o.error << endl;
		QUNIT_IS_TRUE (o.check (allTables));
	}
	FALLTHROUGH_INTENDED;
	if (runOne) break;
	case 5:
	{
		// E5: cost from Examples.sql (Queries.h), and checkPlan accepts the plan (Stage 2)
		cout << "TEST 5...E5..." << flush;
		Optimized o (allTables, query ("E5").sql);
		QUNIT_IS_TRUE (o.ok ());
		if (o.ok ()) {
			cout << "cost " << o.cost << ", expected " << query ("E5").cost << endl;
			QUNIT_IS_TRUE (closeEnough (o.cost, query ("E5").cost, 1e-6));
		} else
			cout << o.error << endl;
		QUNIT_IS_TRUE (o.check (allTables));
	}
	FALLTHROUGH_INTENDED;
	if (runOne) break;
	case 6:
	{
		// E6: cost from Examples.sql (Queries.h), and checkPlan accepts the plan (Stage 2)
		cout << "TEST 6...E6..." << flush;
		Optimized o (allTables, query ("E6").sql);
		QUNIT_IS_TRUE (o.ok ());
		if (o.ok ()) {
			cout << "cost " << o.cost << ", expected " << query ("E6").cost << endl;
			QUNIT_IS_TRUE (closeEnough (o.cost, query ("E6").cost, 1e-6));
		} else
			cout << o.error << endl;
		QUNIT_IS_TRUE (o.check (allTables));
	}
	FALLTHROUGH_INTENDED;
	if (runOne) break;
	case 7:
	{
		// E7: cost from Examples.sql (Queries.h), and checkPlan accepts the plan (Stage 2)
		cout << "TEST 7...E7..." << flush;
		Optimized o (allTables, query ("E7").sql);
		QUNIT_IS_TRUE (o.ok ());
		if (o.ok ()) {
			cout << "cost " << o.cost << ", expected " << query ("E7").cost << endl;
			QUNIT_IS_TRUE (closeEnough (o.cost, query ("E7").cost, 1e-6));
		} else
			cout << o.error << endl;
		QUNIT_IS_TRUE (o.check (allTables));
	}
	FALLTHROUGH_INTENDED;
	if (runOne) break;
	case 8:
	{
		// J3: cost from Examples.sql (Queries.h), and checkPlan accepts the plan (Stage 2)
		cout << "TEST 8...J3..." << flush;
		Optimized o (allTables, query ("J3").sql);
		QUNIT_IS_TRUE (o.ok ());
		if (o.ok ()) {
			cout << "cost " << o.cost << ", expected " << query ("J3").cost << endl;
			QUNIT_IS_TRUE (closeEnough (o.cost, query ("J3").cost, 1e-6));
		} else
			cout << o.error << endl;
		QUNIT_IS_TRUE (o.check (allTables));
	}
	FALLTHROUGH_INTENDED;
	if (runOne) break;
	case 9:
	{
		// J4: cost from Examples.sql (Queries.h), and checkPlan accepts the plan (Stage 2)
		cout << "TEST 9...J4..." << flush;
		Optimized o (allTables, query ("J4").sql);
		QUNIT_IS_TRUE (o.ok ());
		if (o.ok ()) {
			cout << "cost " << o.cost << ", expected " << query ("J4").cost << endl;
			QUNIT_IS_TRUE (closeEnough (o.cost, query ("J4").cost, 1e-6));
		} else
			cout << o.error << endl;
		QUNIT_IS_TRUE (o.check (allTables));
	}
	FALLTHROUGH_INTENDED;
	if (runOne) break;
	case 10:
	{
		// J5: cost from Examples.sql (Queries.h), and checkPlan accepts the plan (Stage 2)
		cout << "TEST 10...J5..." << flush;
		Optimized o (allTables, query ("J5").sql);
		QUNIT_IS_TRUE (o.ok ());
		if (o.ok ()) {
			cout << "cost " << o.cost << ", expected " << query ("J5").cost << endl;
			QUNIT_IS_TRUE (closeEnough (o.cost, query ("J5").cost, 1e-6));
		} else
			cout << o.error << endl;
		QUNIT_IS_TRUE (o.check (allTables));
	}
	FALLTHROUGH_INTENDED;
	if (runOne) break;
	case 11:
	{
		// J6: cost from Examples.sql (Queries.h), and checkPlan accepts the plan (Stage 2)
		cout << "TEST 11...J6..." << flush;
		Optimized o (allTables, query ("J6").sql);
		QUNIT_IS_TRUE (o.ok ());
		if (o.ok ()) {
			cout << "cost " << o.cost << ", expected " << query ("J6").cost << endl;
			QUNIT_IS_TRUE (closeEnough (o.cost, query ("J6").cost, 1e-6));
		} else
			cout << o.error << endl;
		QUNIT_IS_TRUE (o.check (allTables));
	}
	FALLTHROUGH_INTENDED;
	if (runOne) break;
	case 12:
	{
		// J7: cost from Examples.sql (Queries.h), and checkPlan accepts the plan (Stage 2)
		cout << "TEST 12...J7..." << flush;
		Optimized o (allTables, query ("J7").sql);
		QUNIT_IS_TRUE (o.ok ());
		if (o.ok ()) {
			cout << "cost " << o.cost << ", expected " << query ("J7").cost << endl;
			QUNIT_IS_TRUE (closeEnough (o.cost, query ("J7").cost, 1e-6));
		} else
			cout << o.error << endl;
		QUNIT_IS_TRUE (o.check (allTables));
	}
	FALLTHROUGH_INTENDED;
	if (runOne) break;
	case 13:
	{
		// M1: cost from Examples.sql (Queries.h), and checkPlan accepts the plan (Stage 2)
		cout << "TEST 13...M1..." << flush;
		Optimized o (allTables, query ("M1").sql);
		QUNIT_IS_TRUE (o.ok ());
		if (o.ok ()) {
			cout << "cost " << o.cost << ", expected " << query ("M1").cost << endl;
			QUNIT_IS_TRUE (closeEnough (o.cost, query ("M1").cost, 1e-6));
		} else
			cout << o.error << endl;
		QUNIT_IS_TRUE (o.check (allTables));
	}
	FALLTHROUGH_INTENDED;
	if (runOne) break;
	case 14:
	{
		// M2: cost from Examples.sql (Queries.h), and checkPlan accepts the plan (Stage 2)
		cout << "TEST 14...M2..." << flush;
		Optimized o (allTables, query ("M2").sql);
		QUNIT_IS_TRUE (o.ok ());
		if (o.ok ()) {
			cout << "cost " << o.cost << ", expected " << query ("M2").cost << endl;
			QUNIT_IS_TRUE (closeEnough (o.cost, query ("M2").cost, 1e-6));
		} else
			cout << o.error << endl;
		QUNIT_IS_TRUE (o.check (allTables));
	}
	FALLTHROUGH_INTENDED;
	if (runOne) break;
	case 15:
	{
		// M3: cost from Examples.sql (Queries.h), and checkPlan accepts the plan (Stage 2)
		cout << "TEST 15...M3..." << flush;
		Optimized o (allTables, query ("M3").sql);
		QUNIT_IS_TRUE (o.ok ());
		if (o.ok ()) {
			cout << "cost " << o.cost << ", expected " << query ("M3").cost << endl;
			QUNIT_IS_TRUE (closeEnough (o.cost, query ("M3").cost, 1e-6));
		} else
			cout << o.error << endl;
		QUNIT_IS_TRUE (o.check (allTables));
	}
	FALLTHROUGH_INTENDED;
	if (runOne) break;
	case 16:
	{
		// M4: cost from Examples.sql (Queries.h), and checkPlan accepts the plan (Stage 2)
		cout << "TEST 16...M4..." << flush;
		Optimized o (allTables, query ("M4").sql);
		QUNIT_IS_TRUE (o.ok ());
		if (o.ok ()) {
			cout << "cost " << o.cost << ", expected " << query ("M4").cost << endl;
			QUNIT_IS_TRUE (closeEnough (o.cost, query ("M4").cost, 1e-6));
		} else
			cout << o.error << endl;
		QUNIT_IS_TRUE (o.check (allTables));
	}
	FALLTHROUGH_INTENDED;
	if (runOne) break;
	case 17:
	{
		// M5: cost from Examples.sql (Queries.h), and checkPlan accepts the plan (Stage 2)
		cout << "TEST 17...M5..." << flush;
		Optimized o (allTables, query ("M5").sql);
		QUNIT_IS_TRUE (o.ok ());
		if (o.ok ()) {
			cout << "cost " << o.cost << ", expected " << query ("M5").cost << endl;
			QUNIT_IS_TRUE (closeEnough (o.cost, query ("M5").cost, 1e-6));
		} else
			cout << o.error << endl;
		QUNIT_IS_TRUE (o.check (allTables));
	}
	FALLTHROUGH_INTENDED;
	if (runOne) break;
	case 18:
	{
		// M6: cost from Examples.sql (Queries.h), and checkPlan accepts the plan (Stage 2)
		cout << "TEST 18...M6..." << flush;
		Optimized o (allTables, query ("M6").sql);
		QUNIT_IS_TRUE (o.ok ());
		if (o.ok ()) {
			cout << "cost " << o.cost << ", expected " << query ("M6").cost << endl;
			QUNIT_IS_TRUE (closeEnough (o.cost, query ("M6").cost, 1e-6));
		} else
			cout << o.error << endl;
		QUNIT_IS_TRUE (o.check (allTables));
	}
	FALLTHROUGH_INTENDED;
	if (runOne) break;
	case 19:
	{
		// M7: cost from Examples.sql (Queries.h), and checkPlan accepts the plan (Stage 2)
		cout << "TEST 19...M7..." << flush;
		Optimized o (allTables, query ("M7").sql);
		QUNIT_IS_TRUE (o.ok ());
		if (o.ok ()) {
			cout << "cost " << o.cost << ", expected " << query ("M7").cost << endl;
			QUNIT_IS_TRUE (closeEnough (o.cost, query ("M7").cost, 1e-6));
		} else
			cout << o.error << endl;
		QUNIT_IS_TRUE (o.check (allTables));
	}
	FALLTHROUGH_INTENDED;
	if (runOne) break;
	case 20:
	{
		// M8: cost from Examples.sql (Queries.h), and checkPlan accepts the plan (Stage 2)
		cout << "TEST 20...M8..." << flush;
		Optimized o (allTables, query ("M8").sql);
		QUNIT_IS_TRUE (o.ok ());
		if (o.ok ()) {
			cout << "cost " << o.cost << ", expected " << query ("M8").cost << endl;
			QUNIT_IS_TRUE (closeEnough (o.cost, query ("M8").cost, 1e-6));
		} else
			cout << o.error << endl;
		QUNIT_IS_TRUE (o.check (allTables));
	}
	FALLTHROUGH_INTENDED;
	if (runOne) break;
	case 21:
	{
		// M9: cost from Examples.sql (Queries.h), and checkPlan accepts the plan (Stage 2)
		cout << "TEST 21...M9..." << flush;
		Optimized o (allTables, query ("M9").sql);
		QUNIT_IS_TRUE (o.ok ());
		if (o.ok ()) {
			cout << "cost " << o.cost << ", expected " << query ("M9").cost << endl;
			QUNIT_IS_TRUE (closeEnough (o.cost, query ("M9").cost, 1e-6));
		} else
			cout << o.error << endl;
		QUNIT_IS_TRUE (o.check (allTables));
	}
	FALLTHROUGH_INTENDED;
	if (runOne) break;
	case 22:
	{
		// J3 is E3 written another way, so the best plans must cost the same
		cout << "TEST 22...J3 vs E3..." << flush;
		Optimized a (allTables, query ("J3").sql);
		Optimized b (allTables, query ("E3").sql);
		QUNIT_IS_TRUE (a.ok () && b.ok ());
		cout << a.cost << " vs " << b.cost << endl;
		QUNIT_IS_TRUE (closeEnough (a.cost, b.cost, 1e-6));
	}
	FALLTHROUGH_INTENDED;
	if (runOne) break;
	case 23:
	{
		// J4 is E4 written another way, so the best plans must cost the same
		cout << "TEST 23...J4 vs E4..." << flush;
		Optimized a (allTables, query ("J4").sql);
		Optimized b (allTables, query ("E4").sql);
		QUNIT_IS_TRUE (a.ok () && b.ok ());
		cout << a.cost << " vs " << b.cost << endl;
		QUNIT_IS_TRUE (closeEnough (a.cost, b.cost, 1e-6));
	}
	FALLTHROUGH_INTENDED;
	if (runOne) break;
	case 24:
	{
		// J5 is E5 written another way, so the best plans must cost the same
		cout << "TEST 24...J5 vs E5..." << flush;
		Optimized a (allTables, query ("J5").sql);
		Optimized b (allTables, query ("E5").sql);
		QUNIT_IS_TRUE (a.ok () && b.ok ());
		cout << a.cost << " vs " << b.cost << endl;
		QUNIT_IS_TRUE (closeEnough (a.cost, b.cost, 1e-6));
	}
	FALLTHROUGH_INTENDED;
	if (runOne) break;
	case 25:
	{
		// J6 is E6 written another way, so the best plans must cost the same
		cout << "TEST 25...J6 vs E6..." << flush;
		Optimized a (allTables, query ("J6").sql);
		Optimized b (allTables, query ("E6").sql);
		QUNIT_IS_TRUE (a.ok () && b.ok ());
		cout << a.cost << " vs " << b.cost << endl;
		QUNIT_IS_TRUE (closeEnough (a.cost, b.cost, 1e-6));
	}
	FALLTHROUGH_INTENDED;
	if (runOne) break;
	case 26:
	{
		// J7 is E7 written another way, so the best plans must cost the same
		cout << "TEST 26...J7 vs E7..." << flush;
		Optimized a (allTables, query ("J7").sql);
		Optimized b (allTables, query ("E7").sql);
		QUNIT_IS_TRUE (a.ok () && b.ok ());
		cout << a.cost << " vs " << b.cost << endl;
		QUNIT_IS_TRUE (closeEnough (a.cost, b.cost, 1e-6));
	}
	FALLTHROUGH_INTENDED;
	if (runOne) break;
	case 27:
	{
		// M9 is M8 written another way, so the best plans must cost the same
		cout << "TEST 27...M9 vs M8..." << flush;
		Optimized a (allTables, query ("M9").sql);
		Optimized b (allTables, query ("M8").sql);
		QUNIT_IS_TRUE (a.ok () && b.ok ());
		cout << a.cost << " vs " << b.cost << endl;
		QUNIT_IS_TRUE (closeEnough (a.cost, b.cost, 1e-6));
	}
	FALLTHROUGH_INTENDED;
	if (runOne) break;
	case 28:
	{
		// E2 is one table, so the plan is a single scan, and its cost is its tuple count
		cout << "TEST 28...E2 is a single scan..." << flush;
		Optimized o (allTables, query ("E2").sql);
		QUNIT_IS_TRUE (o.ok ());
		if (o.ok ()) {
			cout << (o.plan->isTableScan () ? "scan" : "not a scan") << endl;
			QUNIT_IS_TRUE (o.plan->isTableScan ());
			QUNIT_IS_TRUE (closeEnough (o.plan->getStats ()->getTupleCount (), o.cost, 1e-6));
		}
	}
	FALLTHROUGH_INTENDED;
	if (runOne) break;

	case 29:
	{
		// M6 is one table with no predicates: a single scan
		cout << "TEST 29...M6 is a single scan..." << flush;
		Optimized o (allTables, query ("M6").sql);
		QUNIT_IS_TRUE (o.ok ());
		if (o.ok ()) {
			cout << (o.plan->isTableScan () ? "scan" : "not a scan") << endl;
			QUNIT_IS_TRUE (o.plan->isTableScan ());
		}
	}
	FALLTHROUGH_INTENDED;
	if (runOne) break;

	case 30:
	{
		// M8: the root is a join, and both of its inputs are joins (a bushy plan)
		cout << "TEST 30...M8 is bushy..." << flush;
		Optimized o (allTables, query ("M8").sql);
		QUNIT_IS_TRUE (o.ok ());
		if (o.ok ()) {
			QUNIT_IS_TRUE (o.plan->isJoin ());
			if (o.plan->isJoin ()) {
				bool l = o.plan->toJoin ()->getLeftInput ()->isJoin ();
				bool r = o.plan->toJoin ()->getRightInput ()->isJoin ();
				cout << "left " << (l ? "join" : "scan") << ", right " << (r ? "join" : "scan") << endl;
				QUNIT_IS_TRUE (l);
				QUNIT_IS_TRUE (r);
			} else
				cout << "root is not a join" << endl;
		}
	}
	FALLTHROUGH_INTENDED;
	if (runOne) break;

	case 31:
	{
		// M5: customer twice, as c1 and c2: two scans, both of customer, one per alias
		cout << "TEST 31...M5 scans customer as c1 and c2..." << flush;
		Optimized o (allTables, query ("M5").sql);
		QUNIT_IS_TRUE (o.ok ());
		if (o.ok ()) {
			auto s = scans (o.plan);
			cout << s.size () << " scans" << endl;
			QUNIT_IS_EQUAL ((int) s.size (), 2);
			set <string> aliases;
			for (auto sc : s) {
				QUNIT_IS_EQUAL (sc->getInputTableName (), string ("customer"));
				aliases.insert (scanAlias (sc));
			}
			QUNIT_IS_TRUE ((aliases == set <string> {"c1", "c2"}));
		}
	}
	FALLTHROUGH_INTENDED;
	if (runOne) break;

	case 32:
	{
		// M4 selects only s.s_name, so the root produces exactly s_s_name
		cout << "TEST 32...M4 root schema..." << flush;
		Optimized o (allTables, query ("M4").sql);
		QUNIT_IS_TRUE (o.ok ());
		if (o.ok ()) {
			auto names = schemaNames (o.plan);
			for (auto &a : names) cout << a << " ";
			cout << endl;
			QUNIT_IS_TRUE ((names == vector <string> {"s_s_name"}));
		}
	}
	FALLTHROUGH_INTENDED;
	if (runOne) break;

	case 33:
	{
		// M4: the FRANCE predicate is applied at the scan of n, which then only has to produce
		// the att the join above it needs: n_n_nationkey
		cout << "TEST 33...M4 scan of n..." << flush;
		Optimized o (allTables, query ("M4").sql);
		QUNIT_IS_TRUE (o.ok ());
		if (o.ok ()) {
			vector <ExprTreePtr> allPreds = o.stmt->getQuery ().getAllPredicates ();
			ExprTreePtr france = allPreds[1];	// (n.n_name = "FRANCE")
			int found = 0;
			for (auto sc : scans (o.plan)) {
				if (scanAlias (sc) != "n")
					continue;
				found++;
				vector <string> names;
				for (auto &a : sc->getOutputTable ()->getSchema ()->getAtts ())
					names.push_back (a.first);
				for (auto &a : names) cout << a << " ";
				cout << endl;
				QUNIT_IS_TRUE ((names == vector <string> {"n_n_nationkey"}));
				QUNIT_IS_TRUE (contains (sc->getPredicates (), france));
			}
			QUNIT_IS_EQUAL (found, 1);
		}
	}
	FALLTHROUGH_INTENDED;
	if (runOne) break;

	case 34:
	{
		// M3: the OR refers to both n and r, so it is applied at the root join, not at a scan
		cout << "TEST 34...M3 OR at the root..." << flush;
		Optimized o (allTables, query ("M3").sql);
		QUNIT_IS_TRUE (o.ok ());
		if (o.ok ()) {
			ExprTreePtr orPred = nullptr;
			for (auto &p : o.stmt->getQuery ().getAllPredicates ())
				if (p->isOr ())
					orPred = p;
			QUNIT_IS_TRUE (orPred != nullptr);
			QUNIT_IS_TRUE (o.plan->isJoin ());
			bool atRoot = o.plan->isJoin () && contains (o.plan->toJoin ()->getPredicates (), orPred);
			bool atScan = false;
			for (auto sc : scans (o.plan))
				if (contains (sc->getPredicates (), orPred))
					atScan = true;
			cout << "at root " << atRoot << ", at a scan " << atScan << endl;
			QUNIT_IS_TRUE (atRoot);
			QUNIT_IS_TRUE (!atScan);
		}
	}
	FALLTHROUGH_INTENDED;
	if (runOne) break;

	case 35:
	{
		// in every plan (E7 and J7 skipped for time), each op's predicates come from
		// getAllPredicates () and appear in the same relative order as there
		cout << "TEST 35...predicate order in every op..." << flush;
		int bad = 0;
		for (auto &q : allQueries ()) {
			if (q.name == "E7" || q.name == "J7")
				continue;
			Optimized o (allTables, q.sql);
			QUNIT_IS_TRUE (o.ok ());
			if (!o.ok ())
				continue;
			vector <ExprTreePtr> allPreds = o.stmt->getQuery ().getAllPredicates ();
			for (auto &op : collectOps (o.plan)) {
				int last = -1;
				for (auto &p : opPredicates (op)) {
					int idx = predIndex (allPreds, p);
					if (idx < 0 || idx <= last) {
						bad++;
						cout << "\n  " << q.name << ": " << p->toString () << " out of order" << flush;
					}
					last = idx;
				}
			}
		}
		cout << bad << " out of order" << endl;
		QUNIT_IS_EQUAL (bad, 0);
	}
	FALLTHROUGH_INTENDED;
	if (runOne) break;

	case 36:
	{
		// a predicate that mentions no table stays at the top join.  region (5) and nation (25)
		// are scanned with no predicates; the join is a cross product, 125 tuples, and 1 < 2 is
		// a < comparison, which MyDB_Stats costs at 1/3: 5 + 25 + 125/3
		cout << "TEST 36...constant predicate..." << flush;
		Optimized o (allTables, "select r.r_name from region as r, nation as n where 1 < 2");
		QUNIT_IS_TRUE (o.ok ());
		if (o.ok ()) {
			double expected = 5 + 25 + 125.0 / 3;
			cout << "cost " << o.cost << ", expected " << expected << endl;
			QUNIT_IS_TRUE (closeEnough (o.cost, expected, 1e-6));
			ExprTreePtr constPred = o.stmt->getQuery ().getAllPredicates ()[0];
			QUNIT_IS_TRUE (o.plan->isJoin ());
			QUNIT_IS_TRUE (o.plan->isJoin () && contains (o.plan->toJoin ()->getPredicates (), constPred));
			for (auto sc : scans (o.plan))
				QUNIT_IS_TRUE (!contains (sc->getPredicates (), constPred));
		} else
			cout << o.error << endl;
		QUNIT_IS_TRUE (o.check (allTables));
	}
	FALLTHROUGH_INTENDED;
	if (runOne) break;

	case 37:
	{
		// without memoization: f(1) = 1, f(2) = 1 + 2 * (f(1) + f(1)) = 5
		cout << "TEST 37...M1 calls, memoization off..." << flush;
		Optimized o (allTables, query ("M1").sql, false);
		QUNIT_IS_TRUE (o.ok ());
		cout << o.calls << " calls, expected 5" << endl;
		QUNIT_IS_EQUAL (o.calls, 5L);
	}
	FALLTHROUGH_INTENDED;
	if (runOne) break;

	case 38:
	{
		// f(3) = 1 + 2 * (3 f(1) + 3 f(2)) = 1 + 2 * (3 + 15) = 37
		cout << "TEST 38...E4 calls, memoization off..." << flush;
		Optimized o (allTables, query ("E4").sql, false);
		QUNIT_IS_TRUE (o.ok ());
		cout << o.calls << " calls, expected 37" << endl;
		QUNIT_IS_EQUAL (o.calls, 37L);
	}
	FALLTHROUGH_INTENDED;
	if (runOne) break;

	case 39:
	{
		// f(4) = 1 + 2 * (4 + 30 + 148) = 365;  f(5) = 1 + 2 * (5 + 50 + 370 + 1825) = 4501
		cout << "TEST 39...E5 calls, memoization off..." << flush;
		Optimized o (allTables, query ("E5").sql, false);
		QUNIT_IS_TRUE (o.ok ());
		cout << o.calls << " calls, expected 4501" << endl;
		QUNIT_IS_EQUAL (o.calls, 4501L);
	}
	FALLTHROUGH_INTENDED;
	if (runOne) break;

	default:
		break;
	}

	return qunit.errors ();
}
