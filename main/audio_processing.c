#include <stdio.h>
#include <stdbool.h>

#include "audio_processing.h"
#include "config.h"

#include "fir.h"
#include "circular_buffer.h"
#include "fft_processing.h"
#include "note_detection.h"
#include "pingpong.h"
#include <stdio.h>
#include "esp_task_wdt.h"

CircularBuffer cb;

static int processed_blocks = 0;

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
    if (energy > threshold)
    {
        printf("*** EVENTO DETECTADO ***\n");
    }
}

void process_audio_block(int16_t *input)
{
    static float filtered[BUFFER_SIZE];

    // =========================
    // FIR
    // =========================

    apply_fir(
        input,
        filtered);

    // =========================
    // ENERGIA
    // =========================

    float energy =
        calculate_energy(
            filtered,
            BUFFER_SIZE);

    // =========================
    // EVENTO
    // =========================

    bool event_detected =
        (energy > EVENT_THRESHOLD);

    detect_event(
        energy,
        EVENT_THRESHOLD);

    // =========================
    // FFT
    // =========================

    float freq =
        process_fft(filtered);

    // =========================
    // MÉDIA MÓVEL
    // =========================

    add_frequency(
        &cb,
        freq);

    float smooth_freq =
        moving_average(&cb);

    // =========================
    // NOTA MUSICAL
    // =========================

    detect_note(
        smooth_freq);

    // =========================
    // TEMPO
    // =========================

    float current_time =
        processed_blocks *
        ((float)BUFFER_SIZE / SAMPLE_RATE);

    // =========================
    // PRINT
    // =========================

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