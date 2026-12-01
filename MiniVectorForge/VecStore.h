#ifndef VECTORSTORE_H
#define VECTORSTORE_H

#include "Vec.h"
#include <bits/stdc++.h>

class VectorStore {
private:
    int dimensions;

    vector<Vec> vectors;

public:
    // Constructor
    VectorStore(int dim) : dimensions(dim) {
        if (dim <= 0) {
            throw invalid_argument(
                "Dimensions must be positive."
            );
        }
    }

    void clear() {
    vectors.clear();
    }

    bool insert(const Vec& v) {

        if (v.isEmpty()) {
            return false;
        }

        if (v.getDimensions() != dimensions) {
            return false;
        }

        for (Vec& x : vectors) {

            if (x.getId() == v.getId()) {

                x = v;

                return true;
            }
        }

        vectors.push_back(v);

        return true;
    }

    bool remove(int id) {

        for (size_t i = 0; i < vectors.size(); i++) {

            if (vectors[i].getId() == id) {

                vectors.erase(vectors.begin() + i);

                return true;
            }
        }

        return false;
    }

    const Vec* find(int id) const {

        for (const Vec& v : vectors) {

            if (v.getId() == id) {
                return &v;
            }
        }

        return nullptr;
    }

    const vector<Vec>& getAll() const {
        return vectors;
    }

    size_t size() const {
        return vectors.size();
    }

    int getDimensions() const {
        return dimensions;
    }
};

#endif