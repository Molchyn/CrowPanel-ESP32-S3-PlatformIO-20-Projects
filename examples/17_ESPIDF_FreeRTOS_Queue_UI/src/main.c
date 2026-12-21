#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "esp_log.h"

typedef struct { float temp_c; float humidity; } env_msg_t;
static QueueHandle_t env_queue;
static const char *TAG = "QUEUE_UI";

void sensor_task_core0(void *arg) {
    env_msg_t msg = { .temp_c = 24.5f, .humidity = 48.0f };
    for (;;) {
        msg.temp_c += 0.1f;
        xQueueOverwrite(env_queue, &msg);
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}

void ui_update_task_core1(void *arg) {
    env_msg_t rx;
    for (;;) {
        if (xQueueReceive(env_queue, &rx, portMAX_DELAY)) {
            ESP_LOGI(TAG, "UI Update -> Temp: %.1f C | Hum: %.1f%%", rx.temp_c, rx.humidity);
            // Wrap LVGL updates in lvgl_port_lock(0) / lvgl_port_unlock()
        }
    }
}

void app_main(void) {
    env_queue = xQueueCreate(1, sizeof(env_msg_t));
    xTaskCreatePinnedToCore(sensor_task_core0, "sensor", 4096, NULL, 2, NULL, 0);
    xTaskCreatePinnedToCore(ui_update_task_core1, "ui", 4096, NULL, 2, NULL, 1);
}
