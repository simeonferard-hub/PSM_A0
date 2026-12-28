#include "qvec2.h"
#include <math.h>

QVec2 qvec2_make(double x, double y) {
    QVec2 v = {x, y};
    return v;
}

QVec2 qvec2_sub(QVec2 a, QVec2 b) {
    return qvec2_make(a.x - b.x, a.y - b.y);
}

double qvec2_length(QVec2 v) {
    return sqrt(v.x * v.x + v.y * v.y);
}

double qvec2_dist(QVec2 a, QVec2 b) {
    return qvec2_length(qvec2_sub(a, b));
}