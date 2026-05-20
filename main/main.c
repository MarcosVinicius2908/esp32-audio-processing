#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "i2s_microphone.h"
#include "audio_processing.h"
#include "fft_processing.h"
#include "pingpong.h"
#include "esp_task_wdt.h"



void app_main(void)
{
    esp_task_wdt_deinit();
    microphone_init();

    pingpong_init();

    init_fft();

    float time_s = 0;
    
    

    while (1)
    {
        microphone_read();

        if (buffer_A_ready)
        {
            process_audio_block(
                buffer_A
                );

            buffer_A_ready = false;

            time_s += 0.064f;
        }

        if (buffer_B_ready)
        {
            process_audio_block(
                buffer_B);

            buffer_B_ready = false;

            time_s += 0.064f;
        }

        vTaskDelay(
            pdMS_TO_TICKS(10000));

    


    
    }
}