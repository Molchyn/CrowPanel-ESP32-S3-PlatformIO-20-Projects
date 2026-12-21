# Mastering CrowPanel ESP32-S3 HMI Displays — 20 PlatformIO Projects

Companion GitHub repository for **Mastering CrowPanel ESP32-S3 HMI Displays** (VS Code + PlatformIO, Arduino & ESP-IDF).

## Repository Structure

Each project in `examples/` is a standalone Visual Studio Code / PlatformIO project ready to open, build, and flash. The repository root is not itself a PlatformIO project; when using the CLI from the root, pass the example folder with `-d`.

- `common/include/LGFX_CrowPanel_70.hpp` — Shared LovyanGFX 16-bit RGB565 (800×480) + GT911 I2C touch driver header.
- `common/include/lv_conf.h` — Shared LVGL v8.3 configuration optimized for Octal PSRAM.

### Part I: Foundation & Display Bring-Up (Arduino + PlatformIO)
1. `01_Hello_CrowPanel_Backlight_Primitives` — PWM backlight fade (`GPIO 2`) & PSRAM sprite primitives
2. `02_GT911_Touch_Calibration_Tester` — Real-time GT911 I2C touch coordinates & crosshair plotter
3. `03_LVGL_Industrial_Dashboard` — LVGL v8.3 dark-mode arc gauge & brightness slider
4. `04_microSD_Image_Slideshow` — SPI2 (`GPIO 10–13`) FAT32 JPEG/BMP slideshow loader
5. `05_I2S_Audio_Tone_Generator` — NS4168 Class-D I2S amplifier (`GPIO 42/18/17`) chimes

### Part II: Sensors, Actuators & Industrial Buses (Arduino + PlatformIO)
6. `06_BME280_I2C_Telemetry` — Shared I2C bus (`GPIO 19/20`) Bosch BME280 readout
7. `07_WS2812B_RGB_LED_Controller` — Hardware RMT WS2812B strip on `GPIO 38`
8. `08_Industrial_Relay_Switchboard` — Opto-isolated 3.3V relay control via LVGL switch
9. `09_Modbus_RTU_Sensor_Polling` — RS-485 Modbus RTU master on `UART0/1` (`GPIO 43/44`)
10. `10_Battery_Monitor_Deep_Sleep` — Inactivity backlight gating & light-sleep power manager

### Part III: Wi-Fi, BLE & IoT Cloud Connectivity (Arduino + PlatformIO)
11. `11_WiFi_Provisioning_NVS_Storage` — Persistent NVS credential storage (`Preferences.h`)
12. `12_MQTT_Smart_Home_Panel` — Bidirectional MQTT client (Home Assistant ready)
13. `13_HTTPS_REST_API_Weather_Ticker` — Core 0 TLS `HTTPClient` + `ArduinoJson` v7 task
14. `14_ESP_NOW_Peer_Receiver` — Router-free ESP-NOW telemetry packet receiver
15. `15_BLE_GATT_Smartphone_Controller` — Low-footprint `NimBLE` GATT peripheral

### Part IV: Native ESP-IDF & Multi-Core Systems
16. `16_ESPIDF_RGB565_Double_Buffering` — Native `esp_lcd_new_rgb_panel()` with SRAM bounce buffers
17. `17_ESPIDF_FreeRTOS_Queue_UI` — Dual-core FreeRTOS queue + mutex-locked LVGL updates
18. `18_ESPIDF_WiFi_SNTP_Clock` — Native `esp_wifi`, event loop & SNTP timezone clock
19. `19_ESPIDF_SPIFFS_CSV_Data_Logger` — Wear-leveled Flash CSV logger via `esp_spiffs`
20. `20_Dual_Core_PID_Thermal_HMI` — Anti-windup PID thermal loop with real-time LVGL trend chart

## Quick Start (VS Code + PlatformIO)

1. Open any folder inside `examples/` (e.g., `examples/01_Hello_CrowPanel_Backlight_Primitives`) in VS Code.
2. Wait for PlatformIO to install dependencies defined in `platformio.ini`.
3. Connect the CrowPanel ESP32-S3 via a data-capable USB-C cable.
4. Click **Upload** (or run `pio run -t upload && pio device monitor`).

From the repository root, build a project with `pio run -d examples/01_Hello_CrowPanel_Backlight_Primitives`; upload it with `pio run -d examples/01_Hello_CrowPanel_Backlight_Primitives -t upload`. Repeat with the folder name of the example you want to use.

Examples 16–19 use ESP-IDF. On Windows, install a Python version supported by the ESP-IDF release selected by PlatformIO (ESP-IDF 5.3.x supports Python 3.8–3.12) and Git, then ensure PlatformIO uses that Python environment. Newer Python releases may not have compatible ESP-IDF packages such as `windows-curses`.

## Critical Hardware Notes
- **Octal PSRAM:** Always keep `board_build.arduino.memory_type = qio_opi` on N4R8 / N16R8 modules to prevent boot loops.
- **Strapping Pins:** Avoid reassigning `GPIO 35–37` (internal Octal PSRAM). `GPIO 0` doubles as `LCD_PCLK` and `BOOT`.
- **V3.0 Boards:** If GT911 touch is unresponsive, initialize the onboard `PCA9557` I2C expander at `0x18` first.
