#ifndef SCALE_IO_BLUETOOTH_H
#define SCALE_IO_BLUETOOTH_H

#include <ArduinoBLE.h>

struct WeightMeasurement {
    uint8_t flags = 0x00;
    float weightKg{};
};

class Bluetooth {
    BLEService service;
    BLECharacteristic weightCharacteristic;

public:
    explicit Bluetooth(const char *uuid = "181D") // UUID used to define scales
        : service(uuid), weightCharacteristic("2A9D", BLERead | BLENotify, sizeof(WeightMeasurement)) {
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

        float weight = 0.0f;
        weightCharacteristic.writeValue((uint8_t *) &weight, sizeof(weight));

        BLE.advertise();
        Serial.printf("Advertising device: %s\n", uniqueName);
    }


    static void poll() {
        static BLEDevice central;
        static bool wasConnected = false;

        if (!wasConnected) firstConnection(wasConnected, central);
        if (wasConnected && !central.connected()) disconnect(wasConnected);
    }

    void updateWeight(float grams) {
        WeightMeasurement m;
        m.weightKg = grams / 1000.0f;
        weightCharacteristic.writeValue((uint8_t *) &m, sizeof(m));
    }

private
:
    static void firstConnection(bool &connected, BLEDevice &central) {
        const auto currentCentral = BLE.central();
        if (!currentCentral) return;

        central = currentCentral;
        connected = true;
        Serial.print("Connected to: ");
        Serial.println(central.address());
    }

    static void disconnect(bool &connected) {
        connected = false;
        Serial.println("Central disconnected");
    }
};

#endif // SCALE_IO_BLUETOOTH_H
