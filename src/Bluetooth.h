#ifndef SCALE_IO_BLUETOOTH_H
#define SCALE_IO_BLUETOOTH_H

#include <ArduinoBLE.h>

class Bluetooth {
    BLEService service;

public:
    explicit Bluetooth(const char *uuid = "E46ED907-4AA9-404D-855F-59796BC40D6E")
        : service(uuid) {
    }

#include <ArduinoBLE.h>

    void begin(const char *baseName = "Scale_IO") {
        Serial.println("Initializing Bluetooth® Low Energy Peripheral - Scale IO");

        if (!BLE.begin()) {
            Serial.println("Failed to initialize BLE!");
            return;
        }

        // Generate a random 4-digit hex suffix
        const uint16_t randomId = random(0x1000, 0xFFFF);
        char uniqueName[32];
        snprintf(uniqueName, sizeof(uniqueName), "%s_%04X", baseName, randomId);

        BLE.setLocalName(uniqueName);
        BLE.setAdvertisedService(service);
        BLE.addService(service);
        BLE.advertise();

        Serial.printf("Advertising device: %s\n", uniqueName);
    }

    static void poll() {
        static BLEDevice central;
        static bool wasConnected = false;

        if (!wasConnected) firstConnection(wasConnected, central);
        if (wasConnected && !central.connected()) disconnect(wasConnected);
    }

private:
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

#endif //SCALE_IO_BLUETOOTH_H
