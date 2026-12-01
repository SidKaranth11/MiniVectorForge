
#ifndef SEARCHALGORITHM_H
#define SEARCHALGORITHM_H

#include "VecStore.h"
#include "Metrics.h"

#include <bits/stdc++.h>

using namespace std;

struct SearchResult {
    int id;
    double distance;
};

class SearchAlgorithm {
public:

    // Display search results
    static void displayResults(const vector<SearchResult>& results) {

        if (results.empty()) {
            cout << "No results found.\n";
            return;
        }

        cout << "ID\tDistance/Score\n";

        for (const SearchResult& result : results) {
            cout << result.id << "\t"
                 << result.distance << "\n";
        }
    }

    // Top-K search using a given metric
    template <typename Metric>
    static vector<SearchResult> search(
        const VectorStore& store,
        const Vec& query,
        int k,
        const Metric& metric
    ) {

        if (k < 0)
            throw invalid_argument("K cannot be negative");

        if (query.getDimensions() != store.getDimensions())
            throw invalid_argument("Dimension mismatch");

        vector<SearchResult> results;

        if (k == 0)
            return results;

        // Calculate distances
        for (const Vec& v : store.getAll()) {

            double dist = metric.calculate(query, v);

            results.push_back({v.getId(), dist});
        }

        // Sort in ascending order
        sort(results.begin(), results.end(),
            [](const SearchResult& a, const SearchResult& b) {

                if (a.distance == b.distance)
                    return a.id < b.id;

                return a.distance < b.distance;
            }
        );

        // Keep only K closest results
        if (results.size() > static_cast<size_t>(k)) {
            results.resize(k);
        }

        return results;
    }

    // Search using all three metrics
    static void searchAll(
        const VectorStore& store,
        const Vec& query,
        int k
    ) {

        L2Metric l2;
        CosineMetric cosine;
        DotMetric dot;

        cout << "\n===== TOP K SEARCH RESULTS =====\n";

        cout << "\n--- EUCLIDEAN DISTANCE ---\n";
        vector<SearchResult> l2Results =
            search(store, query, k, l2);

        displayResults(l2Results);

        cout << "\n--- COSINE DISTANCE ---\n";
        vector<SearchResult> cosineResults =
            search(store, query, k, cosine);

        displayResults(cosineResults);

        cout << "\n--- DOT PRODUCT SCORE ---\n";
        vector<SearchResult> dotResults =
            search(store, query, k, dot);

        displayResults(dotResults);
    }
};

#endif
