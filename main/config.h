#ifndef CONFIG_H
#define CONFIG_H

#define BUFFER_SIZE    1024
#define SAMPLE_RATE    16000
#define FFT_SIZE       1024

#define MIN_FREQ       80.0f
#define MAX_FREQ       1200.0f

#define EVENT_THRESHOLD 0.02f
#define FIR_ORDER 5

// =========================
// I2S MICROPHONE
// =========================

#define I2S_PORT           I2S_NUM_0

#define I2S_SCK_PIN        26
#define I2S_WS_PIN         25
#define I2S_SD_PIN         22



#endif