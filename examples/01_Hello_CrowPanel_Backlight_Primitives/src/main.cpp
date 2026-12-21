// Arduino core and LovyanGFX headers are provided by the PlatformIO environment.
#include <Arduino.h>
#include <LovyanGFX.hpp>
#include "LGFX_CrowPanel_70.hpp"

LGFX_CrowPanel lcd;
LGFX_Sprite canvas(&lcd);

void setup() {
    Serial.begin(115200);
    lcd.init();
    lcd.setRotation(0);
    lcd.fillScreen(TFT_BLACK);

    // Smooth PWM backlight fade-in on GPIO 2
    for (int b = 0; b <= 220; b += 10) {
        lcd.setBrightness(b);
        delay(15);
    }

    // Allocate PSRAM sprite for flicker-free rendering
    canvas.setPsram(true);
    canvas.createSprite(760, 440);
    canvas.fillSprite(0x0841); // Deep Navy
    canvas.drawRoundRect(0, 0, 760, 440, 12, TFT_CYAN);
    canvas.setTextColor(TFT_WHITE);
    canvas.setFont(&fonts::FreeSansBold18pt7b);
    canvas.drawCenterString("CrowPanel ESP32-S3 Ready", 380, 40);
    canvas.fillCircle(380, 220, 70, TFT_DARKGREEN);
    canvas.drawCircle(380, 220, 74, TFT_GREENYELLOW);
    canvas.pushSprite(20, 20);
}

void loop() { delay(100); }
