#include "fir.h"

float h[FIR_ORDER] = {

    0.2f,
    0.2f,
    0.2f,
    0.2f,
    0.2f
};

void apply_fir(
    int16_t *input,
    float *output)
{
    for (int n = 0;
         n < BUFFER_SIZE;
         n++)
    {
        output[n] = 0;

        for (int k = 0;
             k < FIR_ORDER;
             k++)
        {
            if ((n - k) >= 0)
            {
                output[n] +=
                    h[k] *
                    input[n - k];
            }
        }
    }
}