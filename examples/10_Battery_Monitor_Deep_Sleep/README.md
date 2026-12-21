# Example 10: Li-Po Battery Voltage Monitor & Deep-Sleep Power Manager

**Framework:** Arduino (PlatformIO)  
**Key Hardware:** LCD Backlight (`GPIO 2`), GT911 Touch, `PH2.0-2P` 3.7V Li-Po Battery Connector

## Overview
Reduces power consumption on battery-powered CrowPanel builds by tracking touch inactivity. After `30 seconds` with no touch input, the firmware shuts off the LCD backlight (`GPIO 2` → `0`, saving >85% of system current) and enters ESP32-S3 **light sleep** (`esp_light_sleep_start()`).

## Build & Upload
```bash
pio run -t upload
pio device monitor -b 115200
```
