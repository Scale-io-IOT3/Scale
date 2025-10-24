//
// Created by hater__ on 2025-10-20.
//

#ifndef SCALE_IO_BLUETOOTH_H
#define SCALE_IO_BLUETOOTH_H

#include <ArduinoBLE.h>

#include <utility>

class Bluetooth {
    String uuid;

public:
    // Constructor with optional UUID
    explicit Bluetooth(String uuid = "") {
        BLE.begin();
        Serial.println("Bluetooth® Low Energy Central - Device Scanner");

        this->uuid = std::move(uuid);

        if (this->uuid.length() <= 0) {
            BLE.scan();
            connectAndSetUuid();
            return;
        }

        BLE.scanForUuid(this->uuid);
        connect();
    }

private:
    static void connect() {
        while (true) {
            BLEDevice peripheral = BLE.available();
            if (peripheral) {
                Serial.print("Found device: ");
                Serial.println(peripheral.localName());
                BLE.stopScan();
                Serial.println("Connected to device with matching UUID!");
                break;
            }
        }
    }

    void connectAndSetUuid() {
        while (true) {
            BLEDevice peripheral = BLE.available();
            if (!peripheral) continue;

            Serial.print("Found device: ");
            Serial.println(peripheral.localName());
            BLE.stopScan();

            if (!peripheral.connect()) {
                Serial.println("Connection failed. Retrying...");
                BLE.scan();
                continue;
            }

            Serial.println("Connected successfully!");

            if (peripheral.discoverAttributes()) {
                BLEService service = peripheral.service(0);

                uuid = service.uuid();
                Serial.print("Stored UUID: ");
                Serial.println(uuid);

                return;;
            }

            peripheral.disconnect();
            return;
        }
    }
};


#endif //SCALE_IO_BLUETOOTH_H
