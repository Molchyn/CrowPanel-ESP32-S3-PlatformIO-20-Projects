#include <Arduino.h>
#include <WiFi.h>
#include <Preferences.h>
#include <lvgl.h>

Preferences prefs;

void saveAndConnectWiFi(const char *ssid, const char *pass) {
    prefs.begin("wifi_cfg", false);
    prefs.putString("ssid", ssid);
    prefs.putString("pass", pass);
    prefs.end();
    WiFi.mode(WIFI_STA);
    WiFi.begin(ssid, pass);
}

void setup() {
    Serial.begin(115200);
    prefs.begin("wifi_cfg", true);
    String ssid = prefs.getString("ssid", "");
    String pass = prefs.getString("pass", "");
    prefs.end();
    if (ssid.length() > 0) {
        saveAndConnectWiFi(ssid.c_str(), pass.c_str());
    }
}

void loop() { delay(100); }
