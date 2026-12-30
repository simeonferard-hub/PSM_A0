#include "validation.h"
#include <math.h>
#include <stddef.h>

static bool in_range(double v, double lo, double hi) {
    return isfinite(v) && v >= lo && v <= hi;
}

SimParams val_default_params(void) {
    SimParams p;
    p.wavelength_nm = 532.0;
    p.slit_sep_um = 100.0;
    p.screen_dist_m = 1.0;
    p.phase_shift_rad = 0.0;
    p.emission_rate = 90.0;
    p.slit1_open = true;
    p.slit2_open = true;
    p.detector_on = false;
    p.show_waves = true;
    p.show_particles = true;
    return p;
}

ValStatus val_check(const SimParams *p) {
    if (p == NULL) return VAL_ERR_NULL;
    if (!in_range(p->wavelength_nm, VAL_MIN_LAMBDA, VAL_MAX_LAMBDA)) return VAL_ERR_LAMBDA;
    if (!in_range(p->slit_sep_um, VAL_MIN_SLIT_SEP, VAL_MAX_SLIT_SEP)) return VAL_ERR_SLIT_SEP;
    if (!in_range(p->screen_dist_m, VAL_MIN_SCREEN_DIST, VAL_MAX_SCREEN_DIST)) return VAL_ERR_SCREEN_DIST;
    if (!in_range(p->phase_shift_rad, VAL_MIN_PHASE, VAL_MAX_PHASE)) return VAL_ERR_PHASE;
    if (!in_range(p->emission_rate, VAL_MIN_RATE, VAL_MAX_RATE)) return VAL_ERR_RATE;
    return VAL_OK;
}

const char *val_message(ValStatus st) {
    switch (st) {
        case VAL_OK: return "Parametres valides";
        case VAL_ERR_NULL: return "Erreur: pointeur nul";
        case VAL_ERR_LAMBDA: return "Longueur d'onde hors [380, 750] nm";
        case VAL_ERR_SLIT_SEP: return "Ecartement hors [40, 200] um";
        case VAL_ERR_SCREEN_DIST: return "Distance ecran hors [0.5, 2.5] m";
        case VAL_ERR_PHASE: return "Dephasage hors [-pi, pi] rad";
        case VAL_ERR_RATE: return "Cadence hors [5, 300] /s";
        default: return "Erreur inconnue";
    }
}