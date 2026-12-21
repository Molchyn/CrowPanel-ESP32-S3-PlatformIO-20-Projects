#include <Arduino.h>
#include <esp_sleep.h>
#include "LGFX_CrowPanel_70.hpp"

LGFX_CrowPanel lcd;
uint32_t last_activity = 0;

void setup() {
    lcd.init();
    lcd.setBrightness(220);
    last_activity = millis();
}

void loop() {
    uint16_t x, y;
    if (lcd.getTouch(&x, &y)) {
        last_activity = millis();
        lcd.setBrightness(220);
    } else if (millis() - last_activity > 30000) {
        lcd.setBrightness(0); // Backlight off saves >85% power
        esp_light_sleep_start();
    }
    delay(20);
}
