# Example 09: UART0/UART1 Modbus RTU Sensor Polling & Register Monitor

**Framework:** Arduino (PlatformIO)  
**Libraries:** `4-20ma/ModbusMaster @ ^2.0.1`  
**Key Pins:** `TX = GPIO 43`, `RX = GPIO 44` (`9600 8N1`)

## Overview
Configures `HardwareSerial` (`Serial1`) as a **Modbus RTU Master** to poll holding registers (`0x0000`, count `2`) from an industrial RS-485 sensor or power meter (Slave ID `1`) through an auto-direction TTL-to-RS485 transceiver.

## Wiring
- Connect an auto-direction **TTL-to-RS485** module to the `UART0` Crowtail port (`TX=43`, `RX=44`, `GND`, `3.3V/5V`).

## Build & Upload
```bash
pio run -t upload
pio device monitor -b 115200
```
