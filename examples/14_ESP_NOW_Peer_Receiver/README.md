# Example 14: ESP-NOW Wireless Peer-to-Peer Sensor Node Receiver

**Framework:** Arduino (PlatformIO)  
**Protocol:** Espressif `ESP-NOW` (router-free, sub-millisecond 2.4 GHz peer link)

## Overview
Receives packed binary `SensorPacket` structs (`node_id`, `temperature`, `battery_v`) directly from remote ESP32/ESP8266 sensor nodes without requiring a Wi-Fi router or access point.

## Packet Layout
```c
typedef struct __attribute__((packed)) {
    uint8_t node_id;
    float temperature;
    float battery_v;
} SensorPacket;
```

## Build & Upload
```bash
pio run -t upload
pio device monitor -b 115200
```
