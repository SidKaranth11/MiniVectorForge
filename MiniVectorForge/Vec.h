#ifndef VEC_H
#define VEC_H


#include <bits/stdc++.h>
using namespace std;

class Vec {
private:
    int id;
    vector<double> values;
public:
    Vec(int val, const vector<double>& enter) : id(val), values(enter) {}
    int getId() const {
        return id;
    }

    const vector<double>& getValues() const {
        return values;
    }

    size_t getDimensions() const {
        return values.size();
    }

    bool isEmpty() const {
        return values.empty();
    }

    class vecfuns {
    public: 
        static double dot(const Vec& v1, const Vec& v2) {
            if (v1.values.size() != v2.values.size()) {
                throw invalid_argument("Vectors must have the same dimensions.");
            }

            double dotp = 0.0; 
            for (size_t i = 0; i < v1.values.size(); i++) { 
                dotp += v1.values[i] * v2.values[i];
            }
            return dotp; 
        }
        static double dotDistance(const Vec& v1, const Vec& v2) {
    return -dot(v1, v2);
}

        
        static double magnitude(const Vec& v1) {
            double mag = 0.0;
            for (size_t i = 0; i < v1.values.size(); i++) {
                mag += v1.values[i] * v1.values[i];
            }
            return sqrt(mag); 
        }

        static double cosine(const Vec& v1, const Vec& v2) {
            double dot12 = dot(v1, v2); 
            double mag1 = magnitude(v1);
            double mag2 = magnitude(v2);

            if (mag1 == 0.0 || mag2 == 0.0) {
                throw invalid_argument("Cannot compute cosine for a zero-magnitude vector.");
            }

            return dot12 / (mag1 * mag2);
        }
        static double cosineDistance(const Vec& v1, const Vec& v2) {
    return 1.0 - cosine(v1, v2);
        }
        static double l2(const Vec& v1, const Vec& v2) {
            if (v1.values.size() != v2.values.size()) {
                throw invalid_argument("Vectors must have the same dimensions.");
            }

            double res = 0.0;
            for (size_t i = 0; i < v1.values.size(); i++) {
                double diff = v1.values[i] - v2.values[i];
                res += diff * diff;
            }
            return sqrt(res); 
        }
    };
};

#endif