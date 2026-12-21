# Example 13: HTTPS REST API Live Weather & Telemetry Ticker

**Framework:** Arduino (PlatformIO)  
**Libraries:** `bblanchon/ArduinoJson @ ^7.1.0`  
**Concurrency:** Dedicated FreeRTOS task pinned to **Core 0**

## Overview
Performs non-blocking TLS `HTTPS GET` requests to the Open-Meteo REST API inside a Core 0 FreeRTOS worker task (`xTaskCreatePinnedToCore`), keeping Core 1 responsive for LVGL rendering. Parses JSON temperature telemetry using **ArduinoJson v7**.

## Configuration
- Update `YOUR_SSID` / `YOUR_PASS` in `src/main.cpp`.
- Adjust `latitude` and `longitude` in the API URL for your location.

## Build & Upload
```bash
pio run -t upload
pio device monitor -b 115200
```
