# Example 17: ESP-IDF FreeRTOS Queue-Driven Sensor Acquisition & UI

**Framework:** Native ESP-IDF (PlatformIO)  
**Concurrency:** Dual-Core FreeRTOS (`Core 0` Producer → `xQueueOverwrite` → `Core 1` Consumer)

## Overview
Demonstrates deterministic, thread-safe inter-core communication in native ESP-IDF. A **Core 0** sensor acquisition task publishes telemetry structs to a length-1 FreeRTOS queue (`xQueueOverwrite`), while a **Core 1** UI task consumes the latest reading and logs it (ready for `lvgl_port_lock(0)` / `lvgl_port_unlock()` widget updates).

## Build & Upload
```bash
pio run -t upload
pio device monitor -b 115200
```
