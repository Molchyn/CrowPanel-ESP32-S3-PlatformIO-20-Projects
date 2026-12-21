#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h>

WiFiClient espClient;
PubSubClient mqtt(espClient);

void mqttCallback(char *topic, byte *payload, unsigned int len) {
    String msg;
    for (unsigned int i = 0; i < len; i++) msg += (char)payload[i];
    Serial.printf("MQTT [%s]: %s\n", topic, msg.c_str());
}

void setupMQTT(const char *broker) {
    mqtt.setServer(broker, 1883);
    mqtt.setCallback(mqttCallback);
    if (mqtt.connect("CrowPanel_HMI_01")) {
        mqtt.subscribe("home/livingroom/status");
        mqtt.publish("home/crowpanel/online", "true", true);
    }
}

void setup() {
    Serial.begin(115200);
    WiFi.begin("YOUR_SSID", "YOUR_PASS");
    while (WiFi.status() != WL_CONNECTED) delay(250);
    setupMQTT("192.168.1.10");
}

void loop() {
    mqtt.loop();
    delay(10);
}
