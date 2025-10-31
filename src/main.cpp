#include <Arduino.h>
#include <Scale.h>

#include "Bluetooth.h"

#define DT 4
#define SCK 5

Bluetooth bluetooth;
Scale scale;

void setup() {
    Serial.begin(9600);
    bluetooth.begin();
    scale.begin(DT, SCK);
}

void loop() {
    Bluetooth::poll();
    const auto w = scale.weigh();
    Serial.printf("%.1f g\n", w);
    delay(500);
}
