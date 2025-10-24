#ifndef SCALE_IO_BLUETOOTH_H
#define SCALE_IO_BLUETOOTH_H

#include <ArduinoBLE.h>

class Bluetooth {
    BLEService service;

public:
    explicit Bluetooth(const char *uuid = "E46ED907-4AA9-404D-855F-59796BC40D6E")
        : service(uuid) {
    }

    void begin(const char *deviceName = "Scale_IO") {
        Serial.println("Initializing Bluetooth® Low Energy Peripheral - Scale IO");

        if (!BLE.begin())
            Serial.println("Failed to initialize BLE!");

        BLE.setLocalName(deviceName);
        BLE.setAdvertisedService(service);

        BLE.addService(service);
        BLE.advertise();

        Serial.printf("Advertising device: %s \n", deviceName);
    }

    static void poll() {
        static BLEDevice central;
        static bool wasConnected = false;

        if (!wasConnected) firstConnection(wasConnected, central);
        if (wasConnected && !central.connected()) disconnect(wasConnected);
    }

private:
    static void firstConnection(bool &connected, BLEDevice &central) {
        BLEDevice currentCentral = BLE.central();
        if (!currentCentral) return; // Add this check

        central = currentCentral;
        connected = true;
        Serial.print("Connected to: ");
        Serial.println(central.address());
    }

    static void disconnect(bool &connected) {
        // Add & here
        connected = false;
        Serial.println("Central disconnected");
    }
};

#endif //SCALE_IO_BLUETOOTH_H
