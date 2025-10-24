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
        BLEDevice central = BLE.central();
        if (!central) return;

        Serial.print("Connected to: ");
        Serial.println(central.address());

        while (central.connected()) delay(100);
        Serial.println("Central disconnected");
    }
};

#endif //SCALE_IO_BLUETOOTH_H
