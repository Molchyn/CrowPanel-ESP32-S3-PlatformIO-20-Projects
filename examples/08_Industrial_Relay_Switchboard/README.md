# Example 08: Industrial Relay & Optocoupler Automation Switchboard

**Framework:** Arduino (PlatformIO)  
**Libraries:** `LovyanGFX`, `lvgl/lvgl @ ^8.3.11`  
**Key Pin:** `GPIO 38` (`Crowtail HY2.0-4P GPIO_D` port)

## Overview
Implements an industrial-style LVGL toggle switchboard that drives an external **3.3V opto-isolated relay module** via `GPIO 38`, providing immediate visual feedback (`RELAY: ENERGIZED (ON)` / `RELAY: OPEN (OFF)`) on the touchscreen.

## Wiring
- `Pin 1 (+3.3V)` → Relay `VCC`
- `Pin 2 (GND)` → Relay `GND`
- `Pin 3 (GPIO 38)` → Relay `IN`

## Build & Upload
```bash
pio run -t upload
pio device monitor -b 115200
```
