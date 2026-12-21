#include "esp_spiffs.h"
#include "esp_log.h"
#include <stdio.h>

void log_telemetry_csv(uint32_t ts, float setpoint, float actual) {
    esp_vfs_spiffs_conf_t conf = {
        .base_path = "/spiffs",
        .partition_label = NULL,
        .max_files = 5,
        .format_if_mount_failed = true
    };
    esp_vfs_spiffs_register(&conf);
    FILE *f = fopen("/spiffs/run_log.csv", "a");
    if (f) {
        fprintf(f, "%lu,%.2f,%.2f\n", (unsigned long)ts, setpoint, actual);
        fclose(f);
        ESP_LOGI("SPIFFS", "Logged sample ts=%lu", (unsigned long)ts);
    }
}

void app_main(void) {
    log_telemetry_csv(1700000000, 45.0f, 44.8f);
}
