# Example 03: LVGL Industrial Dashboard with Arcs, Sliders & Themes

**Framework:** Arduino (PlatformIO)  
**Libraries:** `LovyanGFX`, `lvgl/lvgl @ ^8.3.11`  
**Key Hardware:** RGB565 LCD, GT911 Touch, PWM Backlight (`GPIO 2`)

## Overview
Binds `LovyanGFX` to **LVGL v8.3** using an Octal PSRAM draw buffer (`800 × 60` pixels allocated via `heap_caps_malloc(..., MALLOC_CAP_SPIRAM)`). Renders an interactive dark-mode arc gauge paired with a touchscreen slider that dynamically adjusts LCD backlight brightness (`GPIO 2`) in real time.

## Files
- `platformio.ini` — Dependencies and `qio_opi` PSRAM flags
- `include/LGFX_CrowPanel_70.hpp` — Display and GT911 touch driver
- `include/lv_conf.h` — LVGL v8.3 configuration (`LV_COLOR_16_SWAP = 0`)
- `src/main.cpp` — Flush callback, touch driver, arc gauge, and slider event handler

## Build & Upload
```bash
pio run -t upload
pio device monitor -b 115200
```
