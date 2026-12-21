# Example 20: Dual-Core PID Thermal Controller HMI

**Framework:** Arduino (PlatformIO)  
**Libraries:** `LovyanGFX`, `lvgl/lvgl @ ^8.3.11`  
**Concurrency:** Deterministic `100 ms` PID control loop on **Core 0**

## Overview
Combines an anti-windup **PID thermal controller** (`Kp=2.5`, `Ki=0.4`, `Kd=0.8`) running on a deterministic `100 ms` FreeRTOS tick on Core 0 with a simulated thermal plant for immediate bench testing. Output telemetry (`SP`, `PV`, `Out%`) streams over Serial at `115200` baud and is ready to feed an LVGL `lv_chart` trend graph on Core 1.

## Build & Upload
```bash
pio run -t upload
pio device monitor -b 115200
```
