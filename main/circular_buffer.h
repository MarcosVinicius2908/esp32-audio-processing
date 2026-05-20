#ifndef CIRCULAR_BUFFER_H
#define CIRCULAR_BUFFER_H

#include "config.h"

typedef struct {

    float data[BUFFER_SIZE];

    int head;

    int count;

} CircularBuffer;

void add_frequency(CircularBuffer *cb,
                   float freq);

float moving_average(CircularBuffer *cb);

#endif