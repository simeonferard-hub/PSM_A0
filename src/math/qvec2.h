#ifndef QVEC2_H
#define QVEC2_H

typedef struct {
    double x;
    double y;
} QVec2;

QVec2 qvec2_make(double x, double y);
QVec2 qvec2_sub(QVec2 a, QVec2 b);
double qvec2_length(QVec2 v);
double qvec2_dist(QVec2 a, QVec2 b);

#endif