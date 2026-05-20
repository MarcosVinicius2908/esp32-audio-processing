#include "pingpong.h"

int16_t buffer_A[BUFFER_SIZE];

int16_t buffer_B[BUFFER_SIZE];

volatile bool buffer_A_ready = false;

volatile bool buffer_B_ready = false;

static bool use_buffer_A = true;

void pingpong_init(void)
{
    use_buffer_A = true;

    buffer_A_ready = false;

    buffer_B_ready = false;
}

void pingpong_fill_buffer(int32_t *samples)
{
    if (use_buffer_A)
    {
        for (int i = 0; i < BUFFER_SIZE; i++)
        {
            buffer_A[i] =
                samples[i] >> 14;
        }

        buffer_A_ready = true;
    }
    else
    {
        for (int i = 0; i < BUFFER_SIZE; i++)
        {
            buffer_B[i] =
                samples[i] >> 14;
        }

        buffer_B_ready = true;
    }

    use_buffer_A = !use_buffer_A;
}