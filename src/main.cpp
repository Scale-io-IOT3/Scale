#include <Arduino.h>
#include "Bluetooth.h"

Bluetooth *bluetooth;

void setup() {
    Serial.begin(9600);
    bluetooth = new Bluetooth();
}

void loop() {
    // write your code here
}
