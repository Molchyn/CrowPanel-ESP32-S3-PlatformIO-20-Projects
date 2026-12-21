# Example 16: ESP-IDF Native `esp_lcd` RGB565 Tear-Free Double Buffering

**Framework:** Native ESP-IDF (PlatformIO)  
**Key Hardware:** 16-bit RGB565 LCD (`800×480`), 8 MB Octal PSRAM, GDMA Bounce Buffers

## Overview
Initializes the CrowPanel ESP32-S3 parallel RGB565 display directly using Espressif's native **`esp_lcd_new_rgb_panel()`** API with **dual PSRAM framebuffers** (`num_fbs = 2`) and small internal SRAM bounce buffers (`800 × 10` px) to eliminate screen tearing during heavy CPU or Wi-Fi DMA activity.

## Files
- `platformio.ini` — ESP-IDF PlatformIO environment
- `CMakeLists.txt` & `src/CMakeLists.txt` — ESP-IDF CMake build registration
- `src/idf_component.yml` — Managed component dependencies (`lvgl`, `esp_lvgl_port`, `esp_lcd_touch_gt911`)
- `src/main.c` — Native `esp_lcd` panel initialization

## Build & Upload
```bash
pio run -t upload
pio device monitor -b 115200
```
