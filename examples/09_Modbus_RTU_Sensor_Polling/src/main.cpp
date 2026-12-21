#include <Arduino.h>
#include <ModbusMaster.h>

ModbusMaster node;

void setup() {
    Serial.begin(115200);
    Serial1.begin(9600, SERIAL_8N1, 44, 43); // RX=44, TX=43
    node.begin(1, Serial1); // Slave ID 1
}

void loop() {
    uint8_t result = node.readHoldingRegisters(0x0000, 2);
    if (result == node.ku8MBSuccess) {
        float voltage = node.getResponseBuffer(0) / 10.0f;
        float current = node.getResponseBuffer(1) / 100.0f;
        Serial.printf("Voltage: %.1f V | Current: %.2f A\n", voltage, current);
    } else {
        Serial.printf("Modbus error: 0x%02X\n", result);
    }
    delay(500);
}
