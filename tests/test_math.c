#include "qcomplex.h"
#include "qvec2.h"
#include "unity.h"

void setUp(void) {}
void tearDown(void) {}

void test_complex_basics(void) {
    QComplex a = qcomplex_make(3.0, 4.0);
    QComplex b = qcomplex_make(1.0, -2.0);
    QComplex s = qcomplex_add(a, b);
    QComplex m = qcomplex_mul(a, b);
    QComplex p = qcomplex_from_polar(2.0, QMATH_PI / 2.0);

    TEST_ASSERT_DOUBLE_WITHIN(1e-9, 4.0, s.re);
    TEST_ASSERT_DOUBLE_WITHIN(1e-9, 2.0, s.im);
    TEST_ASSERT_DOUBLE_WITHIN(1e-9, 11.0, m.re);
    TEST_ASSERT_DOUBLE_WITHIN(1e-9, -2.0, m.im);
    TEST_ASSERT_DOUBLE_WITHIN(1e-9, 25.0, qcomplex_norm_sq(a));
    TEST_ASSERT_DOUBLE_WITHIN(1e-9, 5.0, qcomplex_abs(a));
    TEST_ASSERT_DOUBLE_WITHIN(1e-9, 0.0, p.re);
    TEST_ASSERT_DOUBLE_WITHIN(1e-9, 2.0, p.im);
}

void test_vec2_basics(void) {
    QVec2 a = qvec2_make(1.0, 2.0);
    QVec2 b = qvec2_make(4.0, 6.0);
    TEST_ASSERT_DOUBLE_WITHIN(1e-9, 5.0, qvec2_dist(a, b));
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_complex_basics);
    RUN_TEST(test_vec2_basics);
    return UNITY_END();
}