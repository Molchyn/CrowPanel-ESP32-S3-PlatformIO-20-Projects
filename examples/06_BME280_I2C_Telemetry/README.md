# Example 06: BME280 Environmental Telemetry via Crowtail HY2.0 I2C

**Framework:** Arduino (PlatformIO)  
**Libraries:** `LovyanGFX`, `adafruit/Adafruit BME280 Library @ ^2.2.4`  
**Key Pins:** `SDA = GPIO 19`, `SCL = GPIO 20` (shared Crowtail `HY2.0-4P I2C` port)

## Overview
Demonstrates sharing the onboard hardware I2C bus (`400 kHz`) between the GT911 touch controller (`0x5D`) and an external **Bosch BME280** temperature/humidity/pressure sensor (`0x76`). Updates live telemetry on-screen once per second.

## Wiring (Crowtail HY2.0-4P I2C Port)
- `Pin 1` → `3.3V`
- `Pin 2` → `GND`
- `Pin 3 (GPIO 19)` → `SDA`
- `Pin 4 (GPIO 20)` → `SCL`

## Build & Upload
```bash
pio run -t upload
pio device monitor -b 115200
```
