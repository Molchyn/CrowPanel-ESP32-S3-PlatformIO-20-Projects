# Example 11: Wi-Fi Provisioning Portal & Non-Volatile NVS Storage

**Framework:** Arduino (PlatformIO)  
**Libraries:** `LovyanGFX`, `lvgl/lvgl @ ^8.3.11`  
**Storage:** ESP32 NVS Flash via `Preferences.h`

## Overview
Demonstrates saving and recalling Wi-Fi SSID and passphrase credentials persistently across reboots using the ESP32 Non-Volatile Storage (**NVS**) partition (`Preferences`), ready to pair with an on-screen LVGL `lv_keyboard` widget.

## Build & Upload
```bash
pio run -t upload
pio device monitor -b 115200
```
