# Example 07: Addressable WS2812B RGB LED Controller on GPIO 38

**Framework:** Arduino (PlatformIO)  
**Libraries:** `fastled/FastLED @ ^3.7.0`  
**Key Pin:** `GPIO 38` (`Crowtail HY2.0-4P GPIO_D` port)

## Overview
Drives a 16-pixel **WS2812B** addressable RGB LED strip using `FastLED` and the ESP32-S3 hardware RMT peripheral on `GPIO 38`, rendering a smooth animated rainbow sweep.

## Wiring
- `GPIO 38` → `DIN` (use a `330Ω` series resistor on the data line for signal integrity)
- `GND` → `GND` (common ground required if using an external 5V LED supply)

## Build & Upload
```bash
pio run -t upload
pio device monitor -b 115200
```
