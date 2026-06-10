    #include "note_detection.h"

    #include <math.h>
    #include <stdio.h>
    #include "esp_task_wdt.h"

    float g_cents_error = 0.0f;

    char g_is_tuned[16] = "";

    char g_note_name[16];

    void detect_note(float freq)
    {
        if (freq <= 0)
        {
            return;
        }

        int midi =
            round(
                69 +
                12 *
                log2(freq / 440.0f));

        float ref_freq =
            440.0f *
            pow(
                2,
                (midi - 69) / 12.0f);

        g_cents_error =
            1200 *
            log2(freq / ref_freq);

        static const char *notes[] =
        {
            "C","C#","D","D#",
            "E","F","F#","G",
            "G#","A","A#","B"
        };

        int octave =
            (midi / 12) - 1;

        snprintf(
            g_note_name,
            sizeof(g_note_name),
            "%s%d",
            notes[midi % 12],
            octave);

    snprintf(
        g_is_tuned,
        sizeof(g_is_tuned),
        (g_cents_error >= -10.0f && g_cents_error <= 10.0f) ? "Afinado" :
        (g_cents_error < -10.0f) ? "Abaixo" :
        "Acima");
    }