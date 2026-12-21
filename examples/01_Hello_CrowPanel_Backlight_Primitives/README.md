# Example 01: Hello CrowPanel — PWM Backlight & LovyanGFX Primitives

**Framework:** Arduino (PlatformIO)  
**Display:** 800×480 16-bit RGB565 Parallel (`CrowPanel 5.0" / 7.0"`)  
**Key Hardware:** LCD Backlight (`GPIO 2`), Octal PSRAM (8 MB)

## Overview
This foundational project initializes the CrowPanel ESP32-S3 RGB565 display using `LovyanGFX`, smoothly ramps up the LED backlight via hardware PWM on `GPIO 2`, and draws anti-aliased vector primitives and text inside an off-screen **PSRAM sprite buffer** (`LGFX_Sprite`) for flicker-free rendering.

## Files
- `platformio.ini` — PlatformIO build configuration (`qio_opi` Octal PSRAM, `huge_app.csv`)
- `include/LGFX_CrowPanel_70.hpp` — LovyanGFX bus, panel, backlight, and touch driver class
- `src/main.cpp` — Backlight fade-in and PSRAM sprite drawing demo

## Build & Upload (VS Code + PlatformIO)
1. Open this folder in Visual Studio Code with the **PlatformIO IDE** extension.
2. Connect the CrowPanel ESP32-S3 via a data-capable USB-C cable.
3. Run:
   ```bash
   pio run -t upload
   pio device monitor -b 115200
   ```
