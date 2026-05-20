#ifndef FFT_PROCESSING_H
#define FFT_PROCESSING_H

void init_fft(void);

float process_fft(float *signal);

extern float g_dominant_freq;

#endif