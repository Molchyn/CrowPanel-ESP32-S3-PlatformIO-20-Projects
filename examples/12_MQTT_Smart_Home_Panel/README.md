# Example 12: MQTT Smart Home Control Panel (Home Assistant Ready)

**Framework:** Arduino (PlatformIO)  
**Libraries:** `knolleary/PubSubClient @ ^2.8`

## Overview
Connects the CrowPanel ESP32-S3 to a local Mosquitto or **Home Assistant** MQTT broker (`port 1883`), subscribes to `home/livingroom/status`, and publishes an online availability payload to `home/crowpanel/online`.

## Configuration
Before uploading, edit `src/main.cpp` and replace:
- `YOUR_SSID` / `YOUR_PASS` with your Wi-Fi credentials.
- `192.168.1.10` with your MQTT broker IP address.

## Build & Upload
```bash
pio run -t upload
pio device monitor -b 115200
```
