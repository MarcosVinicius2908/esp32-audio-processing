#include <stdio.h>
#include <stdbool.h>

#include "audio_processing.h"

#include "config.h"
#include "fir.h"
#include "circular_buffer.h"
#include "fft_processing.h"
#include "note_detection.h"

#include "esp_timer.h"

// ======================================
// BUFFER CIRCULAR
// ======================================

static CircularBuffer cb;

// ======================================
// VARIÁVEIS GLOBAIS ENTRE FRAMES
// ======================================

static float filtered[BUFFER_SIZE];

static float energy = 0;

static bool event_detected = false;

static float freq = 0;

static float smooth_freq = 0;

static int processed_blocks = 0;

// ======================================
// FUNÇÕES INTERNAS
// ======================================

static float calculate_energy(
    float *block,
    int size)
{
    float energy = 0;

    for (int i = 0; i < size; i++)
    {
        energy += block[i] * block[i];
    }

    return energy / size;
}

static void detect_event(
    float energy,
    float threshold)
{
    event_detected =
        (energy > threshold);
}

// ======================================
// FRAME 0
// FIR
// ======================================

void run_frame_0(int16_t *input)
{
    apply_fir(
        input,
        filtered);
}

// ======================================
// FRAME 1
// ENERGIA + EVENTO
// ======================================

void run_frame_1(void)
{
    energy =
        calculate_energy(
            filtered,
            BUFFER_SIZE);

    detect_event(
        energy,
        EVENT_THRESHOLD);
}

// ======================================
// FRAME 2
// FFT
// ======================================

void run_frame_2(void)
{
    freq =
        process_fft(filtered);
}

// ======================================
// FRAME 3
// MÉDIA + NOTA + PRINT
// ======================================

void run_frame_3(void)
{
    add_frequency(
        &cb,
        freq);

    smooth_freq =
        moving_average(&cb);

    detect_note(
        smooth_freq);

    float current_time =
        processed_blocks *
        ((float)BUFFER_SIZE / SAMPLE_RATE);

    if (event_detected)
    {
        printf(
            "\n*** EVENTO DETECTADO ***\n");
    }

    printf(
        "t = %.3f s\n"
        "Energia = %.3f\n"
        "Evento = %s\n"
        "Freq. dominante = %.1f Hz\n"
        "Freq. suavizada = %.1f Hz\n"
        "Nota = %s\n"
        "Erro = %.2f cents\n"
        "Status = %s\n\n",

        current_time,

        energy,

        event_detected ? "sim" : "nao",

        freq,

        smooth_freq,

        g_note_name,

        g_cents_error,

        g_is_tuned);

    processed_blocks++;
}