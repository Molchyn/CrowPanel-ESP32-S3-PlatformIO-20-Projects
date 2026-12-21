#include <Arduino.h>
#include "LGFX_CrowPanel_70.hpp"

LGFX_CrowPanel lcd;

void setup() {
    Serial.begin(115200);
    lcd.init();
    lcd.setBrightness(220);
    lcd.fillScreen(TFT_BLACK);
    lcd.setFont(&fonts::FreeSans12pt7b);
    lcd.drawString("Touch anywhere to test GT911 coordinates", 20, 15);
}

void loop() {
    uint16_t tx, ty;
    if (lcd.getTouch(&tx, &ty)) {
        lcd.fillRect(20, 45, 340, 35, TFT_BLACK);
        lcd.setCursor(20, 50);
        lcd.printf("X: %3d   Y: %3d", tx, ty);
        lcd.fillCircle(tx, ty, 6, TFT_ORANGE);
    }
    delay(10);
}
