#include "simulation.h"
#include "unity.h"
#include "validation.h"
#include <math.h>
#include <string.h>

void setUp(void) {}
void tearDown(void) {}

void test_validation_rules(void) {
    TEST_ASSERT_EQUAL(VAL_ERR_NULL, val_check(NULL));

    SimParams p = val_default_params();
    TEST_ASSERT_EQUAL(VAL_OK, val_check(&p));

    SimParams bad = p;
    bad.wavelength_nm = 100.0;
    TEST_ASSERT_EQUAL(VAL_ERR_LAMBDA, val_check(&bad));
    bad.wavelength_nm = NAN;
    TEST_ASSERT_EQUAL(VAL_ERR_LAMBDA, val_check(&bad));

    bad = p;
    bad.slit_sep_um = 10.0;
    TEST_ASSERT_EQUAL(VAL_ERR_SLIT_SEP, val_check(&bad));

    bad = p;
    bad.screen_dist_m = 9.0;
    TEST_ASSERT_EQUAL(VAL_ERR_SCREEN_DIST, val_check(&bad));

    bad = p;
    bad.phase_shift_rad = 5.0;
    TEST_ASSERT_EQUAL(VAL_ERR_PHASE, val_check(&bad));

    bad = p;
    bad.emission_rate = 0.0;
    TEST_ASSERT_EQUAL(VAL_ERR_RATE, val_check(&bad));

    for (int st = VAL_OK; st <= VAL_ERR_RATE + 1; st++) {
        TEST_ASSERT_TRUE(strlen(val_message((ValStatus)st)) > 0);
    }
}

void test_simulation_physics_and_particles(void) {
    sim_init(NULL, 0u);
    sim_recompute(NULL);
    sim_clear_hits(NULL);
    sim_step(NULL, 0.05);
    TEST_ASSERT_EQUAL(VAL_ERR_NULL, sim_set_params(NULL, NULL));

    SimEngine eng;
    sim_init(&eng, 0u);
    TEST_ASSERT_DOUBLE_WITHIN(1e-9, SIM_SCREEN_HALF_M, sim_bin_to_y(SIM_BINS + 10));

    size_t mid = SIM_BINS / 2;
    double bright = eng.intensity[mid];
    TEST_ASSERT_TRUE(bright > 3.5);

    SimParams p = eng.params;
    p.phase_shift_rad = QMATH_PI;
    TEST_ASSERT_EQUAL(VAL_OK, sim_set_params(&eng, &p));
    TEST_ASSERT_TRUE(eng.intensity[mid] < 0.05);

    p.phase_shift_rad = 0.0;
    p.detector_on = true;
    TEST_ASSERT_EQUAL(VAL_OK, sim_set_params(&eng, &p));
    TEST_ASSERT_DOUBLE_WITHIN(0.05, bright * 0.5, eng.intensity[mid]);

    p.slit1_open = false;
    p.slit2_open = true;
    TEST_ASSERT_EQUAL(VAL_OK, sim_set_params(&eng, &p));
    sim_step(&eng, 0.05);

    p.slit1_open = true;
    p.slit2_open = false;
    TEST_ASSERT_EQUAL(VAL_OK, sim_set_params(&eng, &p));
    sim_step(&eng, 0.05);

    p.slit1_open = false;
    p.slit2_open = false;
    TEST_ASSERT_EQUAL(VAL_OK, sim_set_params(&eng, &p));
    TEST_ASSERT_DOUBLE_WITHIN(1e-9, 0.0, eng.max_intensity);

    p.wavelength_nm = 9999.0;
    TEST_ASSERT_EQUAL(VAL_ERR_LAMBDA, sim_set_params(&eng, &p));
}

void test_particles_phasors_and_rgb(void) {
    SimEngine eng;
    sim_init(&eng, 7u);
    SimParams p = val_default_params();
    p.emission_rate = 300.0;
    TEST_ASSERT_EQUAL(VAL_OK, sim_set_params(&eng, &p));

    sim_step(&eng, -1.0);
    sim_step(&eng, NAN);
    for (int i = 0; i < 400; i++) {
        sim_step(&eng, 0.2);
    }
    TEST_ASSERT_TRUE(eng.total_hits > SIM_MAX_HITS);
    TEST_ASSERT_EQUAL_UINT(SIM_MAX_HITS, eng.hit_count);

    sim_clear_hits(&eng);
    TEST_ASSERT_EQUAL_UINT(0u, eng.total_hits);

    QComplex p1, p2, sum;
    TEST_ASSERT_FALSE(sim_phasor_at(NULL, 0, &p1, &p2, &sum));
    TEST_ASSERT_FALSE(sim_phasor_at(&eng, SIM_BINS, &p1, &p2, &sum));
    TEST_ASSERT_FALSE(sim_phasor_at(&eng, 0, NULL, &p2, &sum));
    TEST_ASSERT_FALSE(sim_phasor_at(&eng, 0, &p1, NULL, &sum));
    TEST_ASSERT_FALSE(sim_phasor_at(&eng, 0, &p1, &p2, NULL));
    TEST_ASSERT_TRUE(sim_phasor_at(&eng, SIM_BINS / 2, &p1, &p2, &sum));
    TEST_ASSERT_DOUBLE_WITHIN(1e-9, p1.re + p2.re, sum.re);

    uint8_t r, g, b;
    sim_lambda_to_rgb(500.0, NULL, &g, &b);
    sim_lambda_to_rgb(500.0, &r, NULL, &b);
    sim_lambda_to_rgb(500.0, &r, &g, NULL);
    double nm_vals[] = {350.0, 410.0, 465.0, 500.0, 540.0, 610.0, 700.0, 800.0};
    for (size_t i = 0; i < sizeof(nm_vals) / sizeof(nm_vals[0]); i++) {
        sim_lambda_to_rgb(nm_vals[i], &r, &g, &b);
    }
    sim_lambda_to_rgb(700.0, &r, &g, &b);
    TEST_ASSERT_EQUAL_UINT8(255, r);
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_validation_rules);
    RUN_TEST(test_simulation_physics_and_particles);
    RUN_TEST(test_particles_phasors_and_rgb);
    return UNITY_END();
}