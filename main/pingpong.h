#ifndef PINGPONG_H
#define PINGPONG_H

#include <stdint.h>
#include <stdbool.h>

#include "config.h"

extern int16_t buffer_A[BUFFER_SIZE];

extern int16_t buffer_B[BUFFER_SIZE];

extern volatile bool buffer_A_ready;

extern volatile bool buffer_B_ready;

void pingpong_init(void);

void pingpong_fill_buffer(int32_t *samples);

#endif