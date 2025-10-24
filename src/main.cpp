#include <Arduino.h>
#include "Bluetooth.h"

Bluetooth bluetooth;

void setup() {
    Serial.begin(9600);
    bluetooth.begin();
}

void loop() {
    Bluetooth::poll();
}
