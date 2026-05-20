#include "fft_processing.h"
#include "config.h"

#include <math.h>
#include "esp_dsp.h"

float g_dominant_freq = 0;

static float fft_buffer[FFT_SIZE * 2];

void init_fft(void)
{
    dsps_fft2r_init_fc32(
        NULL,
        FFT_SIZE);
}

float process_fft(float *signal)
{
    for (int i = 0; i < FFT_SIZE; i++)
    {
        fft_buffer[2 * i] = signal[i];

        fft_buffer[2 * i + 1] = 0;
    }

    dsps_fft2r_fc32(
        fft_buffer,
        FFT_SIZE);

    dsps_bit_rev_fc32(
        fft_buffer,
        FFT_SIZE);

    dsps_cplx2reC_fc32(
        fft_buffer,
        FFT_SIZE);

    float max_mag = 0;

    int peak_bin = 0;

    for (int i = 1;
         i < FFT_SIZE / 2;
         i++)
    {
        float freq =
            ((float)i *
             SAMPLE_RATE) /
            FFT_SIZE;

        if (freq < MIN_FREQ ||
            freq > MAX_FREQ)
        {
            continue;
        }

        float real =
            fft_buffer[2 * i];

        float imag =
            fft_buffer[2 * i + 1];

        float mag =
            sqrtf(real * real +
                  imag * imag);

        if (mag > max_mag)
        {
            max_mag = mag;

            peak_bin = i;
        }
    }

    g_dominant_freq =
        ((float)peak_bin *
         SAMPLE_RATE) /
        FFT_SIZE;

    return g_dominant_freq;
}