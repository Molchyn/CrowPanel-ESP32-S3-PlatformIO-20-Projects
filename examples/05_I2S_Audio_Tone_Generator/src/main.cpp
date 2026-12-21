#include <Arduino.h>
#include <driver/i2s.h>
#include <math.h>

#define I2S_BCLK 42
#define I2S_LRC  18
#define I2S_DOUT 17

void playTone(float freq_hz, int duration_ms) {
    const int sampleRate = 16000;
    int samples = (sampleRate * duration_ms) / 1000;
    int16_t buf[2];
    size_t written;
    for (int i = 0; i < samples; i++) {
        float env = (i < 200) ? (i / 200.0f) : 1.0f;
        int16_t s = (int16_t)(sinf(2.0f * PI * freq_hz * i / sampleRate) * 12000 * env);
        buf[0] = s; buf[1] = s;
        i2s_write(I2S_NUM_0, buf, sizeof(buf), &written, portMAX_DELAY);
    }
}

void setup() {
    i2s_config_t cfg = {
        .mode = (i2s_mode_t)(I2S_MODE_MASTER | I2S_MODE_TX),
        .sample_rate = 16000,
        .bits_per_sample = I2S_BITS_PER_SAMPLE_16BIT,
        .channel_format = I2S_CHANNEL_FMT_RIGHT_LEFT,
        .communication_format = I2S_COMM_FORMAT_STAND_I2S,
        .intr_alloc_flags = ESP_INTR_FLAG_LEVEL1,
        .dma_buf_count = 8,
        .dma_buf_len = 256
    };
    i2s_pin_config_t pins = {
        .bck_io_num = I2S_BCLK,
        .ws_io_num = I2S_LRC,
        .data_out_num = I2S_DOUT,
        .data_in_num = -1
    };
    i2s_driver_install(I2S_NUM_0, &cfg, 0, NULL);
    i2s_set_pin(I2S_NUM_0, &pins);
    playTone(880.0f, 120);
    delay(40);
    playTone(1318.5f, 180);
}

void loop() {}
