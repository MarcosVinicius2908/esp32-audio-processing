#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "i2s_microphone.h"
#include "audio_processing.h"
#include "fft_processing.h"
#include "pingpong.h"

#include "esp_task_wdt.h"
#include "esp_timer.h"

void app_main(void)
{


    esp_task_wdt_deinit();



    microphone_init();

    pingpong_init();

    init_fft();

    // =========================
    // FRAME ATUAL
    // =========================

    static int frame = 0;

    // =========================
    // TEMPO DOS FRAMES
    // =========================



    // =========================
    // LOOP PRINCIPAL
    // =========================

    while (1)
    {
        // =========================
        // LEITURA MICROFONE
        // =========================

        microphone_read();

        // =========================
        // BUFFER A
        // =========================

        if (buffer_A_ready)
        {
    switch (frame)
    {
        case 0:

            run_frame_0(
                buffer_A);

            break;

        case 1:

            run_frame_1();

            break;

        case 2:

            run_frame_2();

            break;

        case 3:

            run_frame_3();

            break;
    }

            // =========================
            // PRÓXIMO FRAME
            // =========================

            frame =
                (frame + 1) % 4;

            buffer_A_ready = false;
        }

        // =========================
        // BUFFER B
        // =========================

        if (buffer_B_ready)
        {
            switch (frame)
            {
                case 0:

                    run_frame_0(
                        buffer_B);            

                    break;

                case 1:



                    run_frame_1();

                    break;

                case 2:                  

                    run_frame_2();
                    break;

                case 3:

                    run_frame_3();



                    break;
            }

            // =========================
            // PRÓXIMO FRAME
            // =========================

            frame =
                (frame + 1) % 4;

            buffer_B_ready = false;
        }


        vTaskDelay(
            pdMS_TO_TICKS(1));
    }
}