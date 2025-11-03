#ifndef SCALE_IO_BLUETOOTH_H
#define SCALE_IO_BLUETOOTH_H

#include <ArduinoBLE.h>

class Bluetooth {
    BLEService service;
    BLECharacteristic weightCharacteristic;

public:
    explicit Bluetooth(const char *uuid = "181D")
        : service(uuid), weightCharacteristic("2A9D", BLERead | BLENotify, sizeof(float)) {
    }

    void begin(const char *baseName = "Scale.io") {
        Serial.println("Initializing Bluetooth® Low Energy Peripheral - Scale.io®");

        if (!BLE.begin()) {
            Serial.println("Failed to initialize BLE!");
            return;
        }

        const uint16_t randomId = random(0x1000, 0xFFFF);
        char uniqueName[32];
        snprintf(uniqueName, sizeof(uniqueName), "%s_%04X", baseName, randomId);

        BLE.setDeviceName(uniqueName);
        BLE.setLocalName(uniqueName);
        BLE.setAdvertisedService(service);

        service.addCharacteristic(weightCharacteristic);
        BLE.addService(service);

        weightCharacteristic.writeValue(uint8_t(0.0f));

        BLE.advertise();
        Serial.printf("Advertising device: %s\n", uniqueName);
    }

    static void poll() {
        BLEDevice central = BLE.central();
        static bool wasConnected = false;

        if (central && central.connected()) {
            if (!wasConnected) {
                wasConnected = true;
                Serial.print("Connected to: ");
                Serial.println(central.address());
            }
        } else if (wasConnected) {
            wasConnected = false;
            Serial.println("Central disconnected");
        }
    }

    void updateWeight(float grams) {
        auto w = static_cast<uint16_t>(grams);
        weightCharacteristic.writeValue((uint8_t *) &w, sizeof(w));
    }
};

#endif // SCALE_IO_BLUETOOTH_H
