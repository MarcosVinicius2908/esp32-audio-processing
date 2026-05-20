#include "circular_buffer.h"

void add_frequency(CircularBuffer *cb,
                   float freq)
{
    cb->data[cb->head] = freq;

    cb->head =
        (cb->head + 1) % BUFFER_SIZE;

    if (cb->count < BUFFER_SIZE) {

        cb->count++;
    }
}


float moving_average(CircularBuffer *cb)
{
    float sum = 0;

    for (int i = 0;
         i < cb->count;
         i++) {

        sum += cb->data[i];
    }

    return sum / cb->count;
}