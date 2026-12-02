/****************************************************
** COMP 530 A7 -- Stage 3 tests: memoization       **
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
**   studentUnitTestStage3          run all        **
**   studentUnitTestStage3 N        start from N   **
**   studentUnitTestStage3 N only   run N and stop **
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
		// an example of the format: E4 (three tables) with and without memoization must give
		// the same cost, and memoization must cut the number of calls to the recursive step.
		// Three tables have 7 non-empty subsets, so a memoized optimizer makes 7 calls
		cout << "TEST 1...E4 with and without memoization..." << flush;
		Optimized with (allTables, query ("E4").sql, true);
		Optimized without (allTables, query ("E4").sql, false);
		QUNIT_IS_TRUE (with.ok () && without.ok ());
		if (with.ok () && without.ok ()) {
			cout << with.calls << " calls with, " << without.calls << " without" << endl;
			QUNIT_IS_TRUE (closeEnough (with.cost, without.cost, 1e-6));
			QUNIT_IS_TRUE (with.calls == 7);
			QUNIT_IS_TRUE (without.calls > with.calls);
		}
	}
	FALLTHROUGH_INTENDED;
	if (runOne) break;

	case 2:
	{
		// every query in Queries.h with two or more tables (found by asking the parsed query
		// itself, not by hard-coding which ones those are): with and without memoization, the
		// cost must agree and checkPlan must accept both plans
		cout << "TEST 2...every 2+-table query, with vs without memoization..." << flush;
		int total = 0, good = 0;
		for (auto &q : allQueries ()) {
			Optimized with (allTables, q.sql, true);
			Optimized without (allTables, q.sql, false);
			if (!with.ok () || !without.ok ()) {
				cout << "\n  " << q.name << " did not optimize" << flush;
				continue;
			}
			if (with.stmt->getQuery ().getTables ().size () < 2)
				continue;
			total++;
			bool costOk = closeEnough (with.cost, without.cost, 1e-6);
			bool withCheck = with.check (allTables);
			bool withoutCheck = without.check (allTables);
			if (costOk && withCheck && withoutCheck)
				good++;
			else
				cout << "\n  " << q.name << " mismatch (cost agrees " << costOk << ", with checks " <<
					withCheck << ", without checks " << withoutCheck << ")" << flush;
		}
		cout << "\n  " << good << " of " << total << " multi-table queries agree" << endl;
		QUNIT_IS_EQUAL (total, 17);
		QUNIT_IS_EQUAL (good, total);
	}
	FALLTHROUGH_INTENDED;
	if (runOne) break;

	case 3:
	{
		// with memoization on, every non-empty subset of an n-table query's tables is solved
		// exactly once, so the recursive step is called exactly 2^n - 1 times
		cout << "TEST 3...calls with memoization, exactly 2^n - 1..." << flush;
		vector <pair <string, long>> expected =
			{{"M1", 3}, {"M4", 3}, {"E4", 7}, {"E5", 31}, {"E6", 63}, {"E7", 127}};
		for (auto &e : expected) {
			Optimized o (allTables, query (e.first).sql, true);
			QUNIT_IS_TRUE (o.ok ());
			cout << "\n  " << e.first << ": " << o.calls << " calls, expected " << e.second << flush;
			QUNIT_IS_EQUAL (o.calls, e.second);
		}
		cout << endl;
	}
	FALLTHROUGH_INTENDED;
	if (runOne) break;

	case 4:
	{
		// with memoization off, the call counts are exactly what Stage 1 measured: memoization
		// on or off never changes a call that would have happened anyway
		cout << "TEST 4...calls without memoization, exactly the Stage 1 counts..." << flush;
		vector <pair <string, long>> expected = {{"M1", 5}, {"E4", 37}, {"E5", 4501}};
		for (auto &e : expected) {
			Optimized o (allTables, query (e.first).sql, false);
			QUNIT_IS_TRUE (o.ok ());
			cout << "\n  " << e.first << ": " << o.calls << " calls, expected " << e.second << flush;
			QUNIT_IS_EQUAL (o.calls, e.second);
		}
		cout << endl;
	}
	FALLTHROUGH_INTENDED;
	if (runOne) break;

	case 5:
	{
		// the handout's speedup thresholds: E5 at least 10x fewer calls with memoization, E6 at
		// least 100x fewer, and E7 (127 calls with memoization) finishes in well under 10 seconds
		cout << "TEST 5...memoization speedup thresholds, and E7 runtime..." << flush;

		Optimized e5With (allTables, query ("E5").sql, true);
		Optimized e5Without (allTables, query ("E5").sql, false);
		QUNIT_IS_TRUE (e5With.ok () && e5Without.ok ());
		cout << "\n  E5: " << e5With.calls << " with, " << e5Without.calls << " without" << flush;
		QUNIT_IS_TRUE (e5With.calls > 0 && e5Without.calls >= 10 * e5With.calls);

		Optimized e6With (allTables, query ("E6").sql, true);
		Optimized e6Without (allTables, query ("E6").sql, false);
		QUNIT_IS_TRUE (e6With.ok () && e6Without.ok ());
		cout << "\n  E6: " << e6With.calls << " with, " << e6Without.calls << " without" << flush;
		QUNIT_IS_TRUE (e6With.calls > 0 && e6Without.calls >= 100 * e6With.calls);

		Optimized e7With (allTables, query ("E7").sql, true);
		QUNIT_IS_TRUE (e7With.ok ());
		cout << "\n  E7 with memoization: " << e7With.seconds << " seconds" << flush;
		QUNIT_IS_TRUE (e7With.seconds < 10);
		cout << endl;
	}
	FALLTHROUGH_INTENDED;
	if (runOne) break;

	case 6:
	{
		// E6 and E7 both have several subsets reachable by more than one split, so memoization
		// changes how many times those subsets are solved but must not change which plan is
		// found: same scan aliases, same root schema, and every predicate (by toString, since
		// the two plans are built by separate recursions with separate ExprTreePtr objects)
		// sitting under the same set of aliases
		cout << "TEST 6...plan shape unaffected by memoization (E6, E7)..." << flush;
		for (string name : {"E6", "E7"}) {
			Optimized with (allTables, query (name).sql, true);
			Optimized without (allTables, query (name).sql, false);
			QUNIT_IS_TRUE (with.ok () && without.ok ());
			if (!with.ok () || !without.ok ())
				continue;
			bool sameScans = scanAliasSet (with.plan) == scanAliasSet (without.plan);
			bool sameSchema = schemaNames (with.plan) == schemaNames (without.plan);
			bool samePreds = predicateAliasSets (with.plan) == predicateAliasSets (without.plan);
			cout << "\n  " << name << ": scans " << (sameScans ? "same" : "DIFFERENT") <<
				", root schema " << (sameSchema ? "same" : "DIFFERENT") <<
				", predicate placement " << (samePreds ? "same" : "DIFFERENT") << flush;
			QUNIT_IS_TRUE (sameScans);
			QUNIT_IS_TRUE (sameSchema);
			QUNIT_IS_TRUE (samePreds);
		}
		cout << endl;
	}
	FALLTHROUGH_INTENDED;
	if (runOne) break;

	case 7:
	{
		// two different queries, run back to back in the same process (in both orders), must
		// still each get their own right cost and checkPlan result.  E1 and E3 both alias a
		// table as l; this is exactly what would break if the memo table were not cleared at
		// the start of every top-level optimizeQueryPlan call
		cout << "TEST 7...two queries back to back, in both orders..." << flush;
		ExampleQuery e1 = query ("E1"), e3 = query ("E3");

		Optimized a1 (allTables, e1.sql);
		Optimized a3 (allTables, e3.sql);
		QUNIT_IS_TRUE (a1.ok () && a3.ok ());
		cout << "\n  E1 then E3: E1 cost " << a1.cost << " (expected " << e1.cost << "), E3 cost " <<
			a3.cost << " (expected " << e3.cost << ")" << flush;
		QUNIT_IS_TRUE (closeEnough (a1.cost, e1.cost, 1e-6));
		QUNIT_IS_TRUE (closeEnough (a3.cost, e3.cost, 1e-6));
		QUNIT_IS_TRUE (a1.check (allTables));
		QUNIT_IS_TRUE (a3.check (allTables));

		Optimized b3 (allTables, e3.sql);
		Optimized b1 (allTables, e1.sql);
		QUNIT_IS_TRUE (b3.ok () && b1.ok ());
		cout << "\n  E3 then E1: E3 cost " << b3.cost << " (expected " << e3.cost << "), E1 cost " <<
			b1.cost << " (expected " << e1.cost << ")" << flush;
		QUNIT_IS_TRUE (closeEnough (b3.cost, e3.cost, 1e-6));
		QUNIT_IS_TRUE (closeEnough (b1.cost, e1.cost, 1e-6));
		QUNIT_IS_TRUE (b3.check (allTables));
		QUNIT_IS_TRUE (b1.check (allTables));
		cout << endl;
	}
	FALLTHROUGH_INTENDED;
	if (runOne) break;

	default:
		break;
	}

	return qunit.errors ();
}
