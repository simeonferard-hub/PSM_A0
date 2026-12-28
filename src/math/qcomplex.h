#ifndef QCOMPLEX_H
#define QCOMPLEX_H

#define QMATH_PI 3.14159265358979323846

typedef struct {
    double re;
    double im;
} QComplex;

QComplex qcomplex_make(double re, double im);
QComplex qcomplex_from_polar(double radius, double angle);
QComplex qcomplex_add(QComplex a, QComplex b);
QComplex qcomplex_mul(QComplex a, QComplex b);
double qcomplex_norm_sq(QComplex z);
double qcomplex_abs(QComplex z);

#endif