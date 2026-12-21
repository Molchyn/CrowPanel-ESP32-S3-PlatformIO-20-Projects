#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_BME280.h>
#include "LGFX_CrowPanel_70.hpp"

LGFX_CrowPanel lcd;
Adafruit_BME280 bme;

void setup() {
    Wire.begin(19, 20, 400000);
    lcd.init(); lcd.setBrightness(220);
    if (!bme.begin(0x76, &Wire)) {
        lcd.drawString("BME280 not found at 0x76!", 30, 30);
        while (1) delay(100);
    }
    lcd.setFont(&fonts::FreeSansBold18pt7b);
}

void loop() {
    lcd.fillRect(30, 60, 500, 180, TFT_BLACK);
    lcd.setCursor(30, 70);  lcd.printf("Temp:     %.2f C", bme.readTemperature());
    lcd.setCursor(30, 120); lcd.printf("Humidity: %.1f %%", bme.readHumidity());
    lcd.setCursor(30, 170); lcd.printf("Pressure: %.1f hPa", bme.readPressure() / 100.0F);
    delay(1000);
}
