
#include <iostream>
#include <cassert>
#include <cmath>
#include <cstdio>
#include <vector>
#include <string>

#include "VectorEngine.h"
#include "Metrics.h"
#include "Vec.h"

using namespace std;

bool approximatelyEqual(double a, double b) {
    return fabs(a - b) < 0.0001;
}


void cleanLog(const string& filename) {
    remove(filename.c_str());
}

// test 1

void test1() {

    cout << "\ntest 1: Distance formulas\n";

    Vec v1(1, {1, 2, 3});
    Vec v2(2, {4, 5, 6});

    double expectedL2 = sqrt(27.0);

    double expectedCosine =
        1.0 - (32.0 / (sqrt(14.0) * sqrt(77.0)));

    double expectedDotDistance = -32.0;

    double actualL2 = Vec::vecfuns::l2(v1, v2);

    double actualCosine =
        Vec::vecfuns::cosineDistance(v1, v2);

    double actualDot =
        Vec::vecfuns::dotDistance(v1, v2);

    assert(approximatelyEqual(actualL2, expectedL2));
    assert(approximatelyEqual(actualCosine, expectedCosine));
    assert(approximatelyEqual(actualDot, expectedDotDistance));

    cout << "L2 distance: PASS\n";
    cout << "Cosine distance: PASS\n";
    cout << "Dot product score: PASS\n";
}



// test 2


void test2() {

    cout << "\nTEST 2: Top-K search\n";

    cleanLog("test_search.txt");

    {
        VectorEngine engine(2, "test_search.txt");
        L2Metric metric;

        for (int i = 1; i <= 25; i++) {
            Vec v(i, {(double)i, 0.0});
            assert(engine.insert(v));
        }

        Vec query(100, {0.0, 0.0});

        vector<SearchResult> top3 =
            engine.search(query, 3, metric);

        assert(top3.size() == 3);

        for (int i = 0; i < 3; i++) {
            assert(top3[i].id == i + 1);
        }

        cout << "Top-3 search: PASS\n";

        vector<SearchResult> top5 =
            engine.search(query, 5, metric);

        assert(top5.size() == 5);

        for (int i = 0; i < 5; i++) {
            assert(top5[i].id == i + 1);
        }

        cout << "Top-5 search: PASS\n";
    }

    cleanLog("test_search.txt");
}


// test 3

void test3() {

    cout << "\nTEST 3: Update and delete\n";

    cleanLog("test_update.txt");

    {
        VectorEngine engine(2, "test_update.txt");
        L2Metric metric;

        assert(engine.insert(Vec(101, {50, 50})));
        assert(engine.insert(Vec(102, {10, 10})));

        assert(engine.insert(Vec(101, {1, 1})));

        Vec query(999, {1, 1});

        vector<SearchResult> results =
            engine.search(query, 2, metric);

        assert(results.size() == 2);
        assert(results[0].id == 101);
        assert(approximatelyEqual(results[0].distance, 0.0));

        cout << "Updating existing ID: PASS\n";

        assert(engine.remove(101));

        results = engine.search(query, 2, metric);

        for (const SearchResult& result : results) {
            assert(result.id != 101);
        }

        cout << "Deleting existing ID: PASS\n";
    }

    cleanLog("test_update.txt");
}


// test 4

void test4() {

    cout << "\nTEST 4: Edge cases\n";

    cleanLog("test_edge.txt");

    {
        VectorEngine engine(2, "test_edge.txt");
        L2Metric metric;

        Vec query(999, {1, 1});

        vector<SearchResult> results =
            engine.search(query, 3, metric);

        assert(results.empty());

        cout << "Searching empty engine: PASS\n";

        engine.insert(Vec(1, {1, 2}));

        results = engine.search(query, 0, metric);

        assert(results.empty());

        cout << "Searching with k = 0: PASS\n";

        engine.insert(Vec(2, {3, 4}));
        engine.insert(Vec(3, {5, 6}));

        results = engine.search(query, 10, metric);

        assert(results.size() == 3);

        cout << "k larger than stored vectors: PASS\n";

        bool inserted =
            engine.insert(Vec(4, {1, 2, 3}));

        assert(inserted == false);

        cout << "Mismatched insertion dimensions: PASS\n";

        bool exceptionCaught = false;

        try {
            Vec wrongQuery(999, {1, 2, 3});
            engine.search(wrongQuery, 2, metric);
        }
        catch (const invalid_argument&) {
            exceptionCaught = true;
        }

        assert(exceptionCaught);

        cout << "Mismatched query dimensions: PASS\n";

        bool deleted = engine.remove(9999);

        assert(deleted == false);

        cout << "Deleting nonexistent ID: PASS\n";
    }

    cleanLog("test_edge.txt");
}


// test 5

void test5() {

    cout << "\nTEST 5: Crash recovery\n";

    const string filename = "test_recovery.txt";

    cleanLog(filename);

    vector<SearchResult> originalResults;

    {
        VectorEngine engine(2, filename);
        L2Metric metric;

        for (int i = 1; i <= 5; i++) {
            assert(engine.insert(Vec(i, {(double)i, 0.0})));
        }

        assert(engine.remove(2));
        assert(engine.remove(4));

        Vec query(999, {0, 0});

        originalResults = engine.search(query, 5, metric);

        assert(originalResults.size() == 3);

        cout << "Initial operations completed: PASS\n";
    }


    {
        VectorEngine newEngine(2, filename);
        L2Metric metric;

        newEngine.recover();

        Vec query(999, {0, 0});

        vector<SearchResult> recoveredResults =
            newEngine.search(query, 5, metric);

        assert(recoveredResults.size() == originalResults.size());

        for (size_t i = 0; i < originalResults.size(); i++) {

            assert(recoveredResults[i].id ==
                   originalResults[i].id);

            assert(approximatelyEqual(
                recoveredResults[i].distance,
                originalResults[i].distance
            ));
        }

        cout << "Recovery after restart: PASS\n";
        cout << "Recovered search results match: PASS\n";
    }

    cleanLog(filename);
}



int main() {

    
    cout << "  Doing all tests";
    

    test1();

    test2();

    test3();

    test4();

    test5();

    
    cout << "ALL TESTS PASSED SUCCESSFULLY!\n";
    

    return 0;
}
