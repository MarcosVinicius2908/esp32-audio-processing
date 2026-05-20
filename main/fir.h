#ifndef FIR_H
#define FIR_H

#include <stdint.h>

#include "config.h"

void apply_fir(
    int16_t *input,
    float *output);

#endif