#include <Arduino.h>
#include <NimBLEDevice.h>

class RxCallbacks : public NimBLECharacteristicCallbacks {
    void onWrite(NimBLECharacteristic *pChar) override {
        std::string val = pChar->getValue();
        Serial.printf("BLE RX: %s\n", val.c_str());
    }
};

void initBLE() {
    NimBLEDevice::init("CrowPanel-S3-HMI");
    NimBLEServer *pServer = NimBLEDevice::createServer();
    NimBLEService *pSvc = pServer->createService("6E400001-B5A3-F393-E0A9-E50E24DCCA9E");
    NimBLECharacteristic *pRx = pSvc->createCharacteristic(
        "6E400002-B5A3-F393-E0A9-E50E24DCCA9E", NIMBLE_PROPERTY::WRITE);
    pRx->setCallbacks(new RxCallbacks());
    pSvc->start();
    NimBLEDevice::getAdvertising()->start();
}

void setup() {
    Serial.begin(115200);
    initBLE();
}

void loop() { delay(100); }
