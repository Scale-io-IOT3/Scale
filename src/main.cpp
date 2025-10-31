#include <Arduino.h>
#include <Scale.h>
#include "Bluetooth.h"

#define DT 4
#define SCK 5

Bluetooth bluetooth;
Scale scale;

inline bool passed(const unsigned long x, int duration) {
    return millis() - x > duration;
}

inline bool changed(const float w, const float value, const float diff = 0.2f) {
    return fabs(w - value) > diff;
}

void setup() {
    Serial.begin(9600);
    bluetooth.begin();
    scale.begin(DT, SCK);
}

void loop() {
    Bluetooth::poll();
    static unsigned long lastPrint = 0;
    static float lastValue = 0;

    const auto w = scale.weigh();
    const auto weight = fabs(w) < 1.0f ? 0.0f : w;

    if (passed(lastPrint, 200) && changed(weight, lastValue)) {
        Serial.printf("%.1f g\r\n", weight); //instead of printing I will send the values to the connected device
        lastValue = weight;
        lastPrint = millis();
    }
}
