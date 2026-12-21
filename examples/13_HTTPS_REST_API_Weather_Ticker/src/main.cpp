#include <Arduino.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>
#include <ArduinoJson.h>

void fetchWeatherTask(void *pv) {
    WiFiClientSecure client;
    client.setInsecure(); // Or load root CA cert
    HTTPClient http;
    for (;;) {
        if (http.begin(client, "https://api.open-meteo.com/v1/forecast?latitude=28.54&longitude=-81.38&current_weather=true")) {
            if (http.GET() == 200) {
                JsonDocument doc;
                deserializeJson(doc, http.getString());
                float tempC = doc["current_weather"]["temperature"];
                Serial.printf("Weather Temp: %.1f C\n", tempC);
            }
            http.end();
        }
        vTaskDelay(pdMS_TO_TICKS(60000));
    }
}

void setup() {
    Serial.begin(115200);
    WiFi.begin("YOUR_SSID", "YOUR_PASS");
    while (WiFi.status() != WL_CONNECTED) delay(250);
    xTaskCreatePinnedToCore(fetchWeatherTask, "weather", 8192, NULL, 1, NULL, 0);
}

void loop() { delay(100); }
