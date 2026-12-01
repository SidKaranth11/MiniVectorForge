
#ifndef METRICS_H
#define METRICS_H

#include "Vec.h"

class L2Metric {
public:
    double calculate(const Vec& v1, const Vec& v2) const {
        return Vec::vecfuns::l2(v1, v2);
    }
};

class CosineMetric {
public:
    double calculate(const Vec& v1, const Vec& v2) const {
        return Vec::vecfuns::cosineDistance(v1, v2);
    }
};

class DotMetric {
public:
    double calculate(const Vec& v1, const Vec& v2) const {
        return Vec::vecfuns::dotDistance(v1, v2);
    }
};

#endif
