# Example 18: ESP-IDF Native Wi-Fi Station, SNTP Clock & Event Loop

**Framework:** Native ESP-IDF (PlatformIO)  
**Components:** `nvs_flash`, `esp_netif`, `esp_event`, `esp_sntp`

## Overview
Initializes the native ESP-IDF NVS flash, network interface, default event loop, and **SNTP** polling client (`pool.ntp.org`), configured with a POSIX timezone string (`EST5EDT,M3.2.0,M11.1.0`) for accurate wall-clock display on an HMI status bar.

## Build & Upload
```bash
pio run -t upload
pio device monitor -b 115200
```
