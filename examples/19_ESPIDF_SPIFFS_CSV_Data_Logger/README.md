# Example 19: ESP-IDF SPIFFS/LittleFS Data Logger with CSV Export

**Framework:** Native ESP-IDF (PlatformIO)  
**Filesystem:** `esp_spiffs` (`/spiffs/run_log.csv`)

## Overview
Mounts a wear-leveled **SPIFFS** partition in Flash using `esp_vfs_spiffs_register()` (auto-formatting if unmounted) and appends timestamped CSV process telemetry rows (`timestamp,setpoint,actual`) to `/spiffs/run_log.csv`.

## Build & Upload
```bash
pio run -t upload
pio device monitor -b 115200
```
