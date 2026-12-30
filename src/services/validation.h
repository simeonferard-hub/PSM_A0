#ifndef VALIDATION_H
#define VALIDATION_H

#include <stdbool.h>

#define VAL_MIN_LAMBDA 380.0
#define VAL_MAX_LAMBDA 750.0
#define VAL_MIN_SLIT_SEP 40.0
#define VAL_MAX_SLIT_SEP 200.0
#define VAL_MIN_SCREEN_DIST 0.5
#define VAL_MAX_SCREEN_DIST 2.5
#define VAL_MIN_PHASE -3.14159265358979323846
#define VAL_MAX_PHASE 3.14159265358979323846
#define VAL_MIN_RATE 5.0
#define VAL_MAX_RATE 300.0

typedef enum {
    VAL_OK = 0,
    VAL_ERR_NULL,
    VAL_ERR_LAMBDA,
    VAL_ERR_SLIT_SEP,
    VAL_ERR_SCREEN_DIST,
    VAL_ERR_PHASE,
    VAL_ERR_RATE
} ValStatus;

typedef struct {
    double wavelength_nm;
    double slit_sep_um;
    double screen_dist_m;
    double phase_shift_rad;
    double emission_rate;
    bool slit1_open;
    bool slit2_open;
    bool detector_on;
    bool show_waves;
    bool show_particles;
} SimParams;

SimParams val_default_params(void);
ValStatus val_check(const SimParams *p);
const char *val_message(ValStatus st);

#endif