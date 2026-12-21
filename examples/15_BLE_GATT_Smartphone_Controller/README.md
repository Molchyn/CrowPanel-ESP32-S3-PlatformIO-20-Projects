# Example 15: BLE GATT Peripheral & Smartphone Companion Controller

**Framework:** Arduino (PlatformIO)  
**Libraries:** `h2zero/NimBLE-Arduino @ ^1.4.2`  
**BLE Name:** `CrowPanel-S3-HMI`

## Overview
Advertises a low-memory Nordic UART-style **BLE 5.0 GATT** service (`6E400001-B5A3-F393-E0A9-E50E24DCCA9E`) with a writable RX characteristic (`6E400002-...`), allowing smartphone apps (such as nRF Connect or LightBlue) to send commands directly to the CrowPanel when Wi-Fi is unavailable.

## Build & Upload
```bash
pio run -t upload
pio device monitor -b 115200
```
