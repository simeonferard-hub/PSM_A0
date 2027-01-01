#include "simulation.h"
#include <math.h>
#include <string.h>

static uint32_t next_rand(uint32_t *state) {
    *state = (*state) * 1664525u + 1013904223u;
    return *state;
}

double sim_bin_to_y(size_t bin) {
    if (bin >= SIM_BINS) bin = SIM_BINS - 1;
    return -SIM_SCREEN_HALF_M + (2.0 * SIM_SCREEN_HALF_M) * ((double)bin / (double)(SIM_BINS - 1));
}

void sim_recompute(SimEngine *eng) {
    if (eng == NULL) return;
    const SimParams *p = &eng->params;
    double k = (2.0 * QMATH_PI) / (p->wavelength_nm * 1e-9);
    double half_d = (p->slit_sep_um * 1e-6) * 0.5;
    QVec2 s1 = qvec2_make(0.0, -half_d);
    QVec2 s2 = qvec2_make(0.0, half_d);
    QComplex plate = qcomplex_from_polar(1.0, p->phase_shift_rad);

    eng->max_intensity = 0.0;
    for (size_t i = 0; i < SIM_BINS; i++) {
        double y = sim_bin_to_y(i);
        QVec2 pt = qvec2_make(p->screen_dist_m, y);
        double amp = sqrt(exp(-(y * y) / (2.0 * 0.014 * 0.014)));

        QComplex p1 = p->slit1_open ? qcomplex_from_polar(amp, k * qvec2_dist(s1, pt)) : qcomplex_make(0.0, 0.0);
        QComplex p2 = p->slit2_open ? qcomplex_mul(qcomplex_from_polar(amp, k * qvec2_dist(s2, pt)), plate) : qcomplex_make(0.0, 0.0);

        eng->psi1[i] = p1;
        eng->psi2[i] = p2;

        double inten = p->detector_on
            ? (qcomplex_norm_sq(p1) + qcomplex_norm_sq(p2))
            : qcomplex_norm_sq(qcomplex_add(p1, p2));

        eng->intensity[i] = inten;
        if (inten > eng->max_intensity) {
            eng->max_intensity = inten;
        }
    }
}

void sim_clear_hits(SimEngine *eng) {
    if (eng == NULL) return;
    memset(eng->histogram, 0, sizeof(eng->histogram));
    memset(eng->particles, 0, sizeof(eng->particles));
    eng->total_hits = 0;
    eng->hit_count = 0;
    eng->hit_cursor = 0;
    eng->emit_timer = 0.0;
}

void sim_init(SimEngine *eng, uint32_t seed) {
    if (eng == NULL) return;
    memset(eng, 0, sizeof(*eng));
    eng->rng_state = (seed == 0u) ? 42u : seed;
    eng->params = val_default_params();
    sim_recompute(eng);
}

ValStatus sim_set_params(SimEngine *eng, const SimParams *p) {
    if (eng == NULL) return VAL_ERR_NULL;
    ValStatus st = val_check(p);
    if (st != VAL_OK) return st;
    eng->params = *p;
    sim_recompute(eng);
    return VAL_OK;
}

static size_t sample_bin(SimEngine *eng) {
    size_t idx = SIM_BINS / 2;
    for (int tries = 0; tries < 200; tries++) {
        idx = (size_t)(next_rand(&eng->rng_state) % SIM_BINS);
        double r = ((double)(next_rand(&eng->rng_state) % 10000u) / 10000.0) * eng->max_intensity;
        if (r <= eng->intensity[idx]) {
            break;
        }
    }
    return idx;
}

static void spawn_particle(SimEngine *eng) {
    for (size_t i = 0; i < SIM_MAX_PARTICLES; i++) {
        if (!eng->particles[i].active) {
            int slit = 0;
            if (eng->params.slit1_open && eng->params.slit2_open) {
                slit = (int)(next_rand(&eng->rng_state) & 1u);
            } else if (eng->params.slit2_open) {
                slit = 1;
            }
            eng->particles[i].active = true;
            eng->particles[i].slit_id = slit;
            eng->particles[i].target_bin = sample_bin(eng);
            eng->particles[i].progress = 0.0;
            return;
        }
    }
}

void sim_step(SimEngine *eng, double dt) {
    if (eng == NULL || !isfinite(dt) || dt <= 0.0) return;
    if (dt > 0.1) dt = 0.1;

    eng->wave_phase = fmod(eng->wave_phase + dt * 4.0, 2.0 * QMATH_PI);

    for (size_t i = 0; i < SIM_MAX_PARTICLES; i++) {
        SimParticle *pt = &eng->particles[i];
        if (!pt->active) continue;
        pt->progress += dt * 1.6;
        if (pt->progress >= 1.0) {
            pt->active = false;
            eng->histogram[pt->target_bin]++;
            eng->total_hits++;
            eng->hit_bins[eng->hit_cursor] = pt->target_bin;
            eng->hit_cursor = (eng->hit_cursor + 1) % SIM_MAX_HITS;
            if (eng->hit_count < SIM_MAX_HITS) eng->hit_count++;
        }
    }

    if (eng->params.show_particles && eng->max_intensity > 1e-12) {
        eng->emit_timer += dt * eng->params.emission_rate;
        while (eng->emit_timer >= 1.0) {
            eng->emit_timer -= 1.0;
            spawn_particle(eng);
        }
    }
}

bool sim_phasor_at(const SimEngine *eng, size_t bin, QComplex *p1, QComplex *p2, QComplex *sum) {
    if (eng == NULL || bin >= SIM_BINS || p1 == NULL || p2 == NULL || sum == NULL) {
        return false;
    }
    *p1 = eng->psi1[bin];
    *p2 = eng->psi2[bin];
    *sum = qcomplex_add(*p1, *p2);
    return true;
}

void sim_lambda_to_rgb(double nm, uint8_t *r, uint8_t *g, uint8_t *b) {
    if (r == NULL || g == NULL || b == NULL) return;
    double rf = 0.0, gf = 0.0, bf = 0.0;
    if (nm >= 380.0 && nm < 440.0) {
        rf = -(nm - 440.0) / 60.0;
        bf = 1.0;
    } else if (nm >= 440.0 && nm < 490.0) {
        gf = (nm - 440.0) / 50.0;
        bf = 1.0;
    } else if (nm >= 490.0 && nm < 510.0) {
        gf = 1.0;
        bf = -(nm - 510.0) / 20.0;
    } else if (nm >= 510.0 && nm < 580.0) {
        rf = (nm - 510.0) / 70.0;
        gf = 1.0;
    } else if (nm >= 580.0 && nm < 645.0) {
        rf = 1.0;
        gf = -(nm - 645.0) / 65.0;
    } else if (nm >= 645.0 && nm <= 750.0) {
        rf = 1.0;
    }
    *r = (uint8_t)(rf * 255.0);
    *g = (uint8_t)(gf * 255.0);
    *b = (uint8_t)(bf * 255.0);
}