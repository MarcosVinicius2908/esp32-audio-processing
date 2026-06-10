#include <stdio.h>
#include <stdbool.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include "i2s_microphone.h"
#include "audio_processing.h"
#include "fft_processing.h"
#include "pingpong.h"

#include "esp_task_wdt.h"
#include "esp_timer.h"
#include "esp_err.h"
#include <math.h>
#include <stdint.h>




// =====================================================
// FLAGS DE DEPENDÊNCIA
// =====================================================

volatile bool audio_ready = false;
volatile bool fir_ready = false;
volatile bool energy_ready = false;
volatile bool fft_ready = false;

// =====================================================
// TEMPO DO SISTEMA
// =====================================================

volatile uint32_t system_time_ms = 0;

// =====================================================
// TAREFAS RMS
// =====================================================

void task_acquisition(void)
{
    microphone_read();

    audio_ready = true;

    printf("[%lu ms] Acquisition\n",
           system_time_ms);
}



void task_fir(void)
{
    if (!audio_ready)
    {
        return;
    }

    if (buffer_A_ready)
    {
        run_frame_0(buffer_A);

        buffer_A_ready = false;
    }
    else if (buffer_B_ready)
    {
        run_frame_0(buffer_B);

        buffer_B_ready = false;
    }
    else
    {
        return;
    }

    audio_ready = false;

    fir_ready = true;

    printf("[%lu ms] FIR\n",
           system_time_ms);
}

void task_energy(void)
{
    if (!fir_ready)
    {
        return;
    }

    run_frame_1();

    fir_ready = false;

    energy_ready = true;

    printf("[%lu ms] Energy\n",
           system_time_ms);
}

void task_fft(void)
{
    if (!energy_ready)
    {
        return;
    }

    run_frame_2();

    energy_ready = false;

    fft_ready = true;

    printf("[%lu ms] FFT\n",
           system_time_ms);
}

void task_note(void)
{
    if (!fft_ready)
    {
        return;
    }

    run_frame_3();

    fft_ready = false;

    printf("[%lu ms] Note\n",
           system_time_ms);
}

// =====================================================
// ESTRUTURA RMS
// =====================================================

typedef struct
{
    void (*task)(void);

    uint32_t period_ms;

    uint32_t next_release;

    bool ready;

} RMTask;

// =====================================================
// TABELA DE TAREFAS
// =====================================================

RMTask task_table[] =
{
    {task_acquisition,  64,  64, false},
    {task_fir,         128, 128, false},
    {task_energy,      192, 192, false},
    {task_fft,         256, 256, false},
    {task_note,        320, 320, false}
};

#define NUM_TASKS (sizeof(task_table) / sizeof(task_table[0]))

// =====================================================
// SCHEDULER
// =====================================================

void scheduler_tick(void)
{
    system_time_ms++;

    for (int i = 0; i < NUM_TASKS; i++)
    {
        if (system_time_ms >= task_table[i].next_release)
        {
            task_table[i].ready = true;

            task_table[i].next_release +=
                task_table[i].period_ms;
        }
    }
}

// =====================================================
// DISPATCHER RMS
// =====================================================

void dispatch(void)
{
    int selected = -1;

    for (int i = 0; i < NUM_TASKS; i++)
    {
        if (task_table[i].ready)
        {
            if (selected == -1 ||
                task_table[i].period_ms <
                task_table[selected].period_ms)
            {
                selected = i;
            }
        }
    }

    if (selected != -1)
    {
        task_table[selected].ready = false;

        task_table[selected].task();
    }
}

// =====================================================
// TIMER 1ms
// =====================================================

static void timer_callback(void *arg)
{
    scheduler_tick();
}

// =====================================================
// MAIN
// =====================================================

void app_main(void)
{
    esp_task_wdt_deinit();

    microphone_init();

    pingpong_init();

    init_fft();

    esp_timer_handle_t periodic_timer;

    const esp_timer_create_args_t timer_args =
    {
        .callback = &timer_callback,
        .name = "rm_timer"
    };

    ESP_ERROR_CHECK(
        esp_timer_create(
            &timer_args,
            &periodic_timer));

    ESP_ERROR_CHECK(
        esp_timer_start_periodic(
            periodic_timer,
            1000));

    while (1)
    {
        dispatch();

        vTaskDelay(pdMS_TO_TICKS(1));
    }
}