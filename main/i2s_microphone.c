#include "i2s_microphone.h"

#include "driver/i2s_std.h"

#include "freertos/FreeRTOS.h"

static i2s_chan_handle_t rx_handle;

static int32_t raw_samples[BUFFER_SIZE];

void microphone_init(void)
{
    i2s_chan_config_t chan_cfg =
        I2S_CHANNEL_DEFAULT_CONFIG(
            I2S_PORT,
            I2S_ROLE_MASTER);

    i2s_new_channel(
        &chan_cfg,
        NULL,
        &rx_handle);

    i2s_std_config_t std_cfg = {

        .clk_cfg =
            I2S_STD_CLK_DEFAULT_CONFIG(
                SAMPLE_RATE),

        .slot_cfg =
            I2S_STD_MSB_SLOT_DEFAULT_CONFIG(
                I2S_DATA_BIT_WIDTH_32BIT,
                I2S_SLOT_MODE_MONO),

        .gpio_cfg = {

            .mclk = I2S_GPIO_UNUSED,
            .bclk = I2S_SCK_PIN,
            .ws = I2S_WS_PIN,
            .dout = I2S_GPIO_UNUSED,
            .din = I2S_SD_PIN,
        },
    };

    i2s_channel_init_std_mode(
        rx_handle,
        &std_cfg);

    i2s_channel_enable(rx_handle);
}

void microphone_read(void)
{
    size_t bytes_read;

    i2s_channel_read(
        rx_handle,
        raw_samples,
        sizeof(raw_samples),
        &bytes_read,
        portMAX_DELAY);

    pingpong_fill_buffer(raw_samples);
}