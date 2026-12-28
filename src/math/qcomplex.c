#include "qcomplex.h"
#include <math.h>

QComplex qcomplex_make(double re, double im) {
    QComplex z = {re, im};
    return z;
}

QComplex qcomplex_from_polar(double radius, double angle) {
    return qcomplex_make(radius * cos(angle), radius * sin(angle));
}

QComplex qcomplex_add(QComplex a, QComplex b) {
    return qcomplex_make(a.re + b.re, a.im + b.im);
}

QComplex qcomplex_mul(QComplex a, QComplex b) {
    return qcomplex_make(a.re * b.re - a.im * b.im, a.re * b.im + a.im * b.re);
}

double qcomplex_norm_sq(QComplex z) {
    return z.re * z.re + z.im * z.im;
}

double qcomplex_abs(QComplex z) {
    return sqrt(qcomplex_norm_sq(z));
}