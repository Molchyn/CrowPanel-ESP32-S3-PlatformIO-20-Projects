#include <Arduino.h>
#include <esp_now.h>
#include <WiFi.h>

typedef struct __attribute__((packed)) {
    uint8_t node_id;
    float temperature;
    float battery_v;
} SensorPacket;

void onDataRecv(const uint8_t *mac, const uint8_t *data, int len) {
    if (len == sizeof(SensorPacket)) {
        SensorPacket pkt;
        memcpy(&pkt, data, sizeof(pkt));
        Serial.printf("Node %d | Temp: %.2f C | Batt: %.2f V\n",
                      pkt.node_id, pkt.temperature, pkt.battery_v);
    }
}

void initEspNow() {
    WiFi.mode(WIFI_STA);
    if (esp_now_init() == ESP_OK) {
        esp_now_register_recv_cb(onDataRecv);
    }
}

void setup() {
    Serial.begin(115200);
    initEspNow();
}

void loop() { delay(100); }
