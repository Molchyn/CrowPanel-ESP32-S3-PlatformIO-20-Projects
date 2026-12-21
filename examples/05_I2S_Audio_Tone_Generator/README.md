# Example 05: I2S Audio Alert & WAV Tone Generator (NS4168 Amp)

**Framework:** Arduino (PlatformIO)  
**Audio IC:** NS4168 3W Class-D Mono I2S Amplifier  
**Key Pins:** `BCLK = GPIO 42`, `LRCLK = GPIO 18`, `DOUT = GPIO 17`

## Overview
Configures the ESP32-S3 hardware I2S peripheral (`16 kHz`, 16-bit DMA) to drive the onboard **NS4168** amplifier and synthesizes smooth sine-wave alert chimes (`880 Hz` → `1318.5 Hz`) with a soft attack envelope to prevent speaker popping.

## Wiring
- Connect an **8Ω 1.5W–2W speaker** to the rear `SPK` PH2.0 2-pin connector.

## Build & Upload
```bash
pio run -t upload
pio device monitor -b 115200
```
