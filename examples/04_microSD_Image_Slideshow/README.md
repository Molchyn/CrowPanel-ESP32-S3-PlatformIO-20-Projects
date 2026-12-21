# Example 04: microSD Card Image Slideshow & Asset Loader (SPI)

**Framework:** Arduino (PlatformIO)  
**Bus:** Dedicated SPI2 (`HSPI`) at `20 MHz`  
**Key Pins:** `CS = GPIO 10`, `MOSI = GPIO 11`, `SCK = GPIO 12`, `MISO = GPIO 13`

## Overview
Mounts a FAT32-formatted microSD (TF) card on the dedicated SPI2 slot, iterates through root-directory `.jpg` and `.bmp` files, and decodes/renders them directly onto the 800×480 display using `lcd.drawJpgFile()`.

## Preparation
1. Format a microSD card as **FAT32**.
2. Copy one or more `.jpg` or `.bmp` images (recommended `800×480`) to the root directory (`/`).
3. Insert the card into the rear microSD slot before powering on.

## Build & Upload
```bash
pio run -t upload
pio device monitor -b 115200
```
