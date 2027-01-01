#ifndef SIMULATION_H
#define SIMULATION_H

#include "qcomplex.h"
#include "qvec2.h"
#include "validation.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define SIM_BINS 200
#define SIM_MAX_PARTICLES 80
#define SIM_MAX_HITS 2500
#define SIM_SCREEN_HALF_M 0.025

typedef struct {
    bool active;
    int slit_id;
    size_t target_bin;
    double progress;
} SimParticle;

typedef struct {
    SimParams params;
    QComplex psi1[SIM_BINS];
    QComplex psi2[SIM_BINS];
    double intensity[SIM_BINS];
    double max_intensity;
    uint32_t histogram[SIM_BINS];
    uint32_t total_hits;
    SimParticle particles[SIM_MAX_PARTICLES];
    size_t hit_bins[SIM_MAX_HITS];
    size_t hit_count;
    size_t hit_cursor;
    double emit_timer;
    double wave_phase;
    uint32_t rng_state;
} SimEngine;

void sim_init(SimEngine *eng, uint32_t seed);
ValStatus sim_set_params(SimEngine *eng, const SimParams *p);
void sim_recompute(SimEngine *eng);
void sim_clear_hits(SimEngine *eng);
void sim_step(SimEngine *eng, double dt);
double sim_bin_to_y(size_t bin);
bool sim_phasor_at(const SimEngine *eng, size_t bin, QComplex *p1, QComplex *p2, QComplex *sum);
void sim_lambda_to_rgb(double nm, uint8_t *r, uint8_t *g, uint8_t *b);

#endif