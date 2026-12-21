# Example 02: GT911 Capacitive Touch Calibration & Coordinate Tester

**Framework:** Arduino (PlatformIO)  
**Touch Controller:** GT911 Capacitive Touch (I2C)  
**Key Pins:** `GPIO 19` (SDA), `GPIO 20` (SCL)

## Overview
Reads real-time touch coordinates from the onboard **GT911** capacitive touch controller over I2C (`400 kHz`, address `0x5D` / `0x14`) and plots live orange markers and numeric `X / Y` coordinates directly on the 800×480 display.

## Hardware Notes
- On **V3.0** CrowPanel boards, the `PCA9557` I2C GPIO expander (`0x18`) manages the GT911 reset line.
- For **2.8" / 3.5" resistive** CrowPanel models, swap `lgfx::Touch_GT911` with `lgfx::Touch_XPT2046` in `LGFX_CrowPanel_70.hpp`.

## Build & Upload
```bash
pio run -t upload
pio device monitor -b 115200
```
