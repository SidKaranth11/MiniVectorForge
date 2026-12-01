
#ifndef VECTORENGINE_H
#define VECTORENGINE_H

#include "VecStore.h"
#include "Metrics.h"
#include "SearchAlgorithm.h"
#include "ChangeLog.h"

#include <bits/stdc++.h>

using namespace std;

class VectorEngine {
private:

    VectorStore store;
    string filename;
    ChangeLog log;

public:

    VectorEngine(int dimensions, const string& file)
        : store(dimensions), filename(file), log(file) {

        ChangeLog::recover(filename, store);
    }

  
    bool insert(const Vec& v) {

        if (v.isEmpty() ||
            v.getDimensions() != store.getDimensions()) {
            return false;
        }

        log.logInsert(v);

        return store.insert(v);
    }

    bool remove(int id) {

        if (store.find(id) == nullptr)
            return false;

        log.logDelete(id);

        return store.remove(id);
    }

    template <typename Metric>
    vector<SearchResult> search(
        const Vec& query,
        int k,
        const Metric& metric
    ) const {

        return SearchAlgorithm::search(
            store, query, k, metric
        );
    }

    void searchAll(const Vec& query, int k) const {

        SearchAlgorithm::searchAll(store, query, k);
    }

    void recover() {

        ChangeLog::recover(filename, store);

        cout << "Recovery completed.\n";
    }

    size_t size() const {
        return store.size();
    }
};

#endif
