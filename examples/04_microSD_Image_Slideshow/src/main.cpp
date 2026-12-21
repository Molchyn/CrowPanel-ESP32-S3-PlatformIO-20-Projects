#include <Arduino.h>
#include <SPI.h>
#include <SD.h>
#include "LGFX_CrowPanel_70.hpp"

#define SD_CS   10
#define SD_MOSI 11
#define SD_SCK  12
#define SD_MISO 13

LGFX_CrowPanel lcd;
SPIClass sdSPI(HSPI);

void setup() {
    Serial.begin(115200);
    lcd.init(); lcd.setBrightness(220);
    sdSPI.begin(SD_SCK, SD_MISO, SD_MOSI, SD_CS);
    if (!SD.begin(SD_CS, sdSPI, 20000000)) {
        lcd.drawString("SD Card Mount Failed!", 40, 40);
        return;
    }
    File root = SD.open("/");
    while (File f = root.openNextFile()) {
        String name = f.name();
        if (name.endsWith(".jpg") || name.endsWith(".bmp")) {
            lcd.drawJpgFile(SD, ("/" + name).c_str(), 0, 0);
            delay(3000);
        }
        f.close();
    }
}

void loop() {}
