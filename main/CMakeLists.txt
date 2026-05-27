idf_component_register(
    SRCS

    "main.c"
    "i2s_microphone.c"
    "pingpong.c"
    "fir.c"
    "fft_processing.c"
    "audio_processing.c"
    "note_detection.c"
    "circular_buffer.c"

    INCLUDE_DIRS "."

    PRIV_REQUIRES
        esp_driver_i2s

    REQUIRES
        espressif__esp-dsp esp_system esp_timer
)