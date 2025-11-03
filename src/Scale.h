#ifndef SCALE_IO_SCALE_H
#define SCALE_IO_SCALE_H

#include <HX711.h>

class Scale {
    const long LOADCELL_OFFSET = -655428;
    const float LOADCELL_DIVIDER = -156.1f;

    HX711 loadCell;
    float lastReading = 0;

public:
    void begin(const int D_OUT_PIN, const int SCK_PIN) {
        loadCell.begin(D_OUT_PIN, SCK_PIN);

        makeReady();

        loadCell.set_scale(LOADCELL_DIVIDER);
        loadCell.set_offset(LOADCELL_OFFSET);
        delay(500);
    }

    float weigh() {
        if (!loadCell.is_ready()) return lastReading;
        const float reading = loadCell.get_units(10);
        constexpr float alpha = 0.7f;

        lastReading = (1 - alpha) * lastReading + alpha * reading;
        lastReading = lastReading > 0.1f ? lastReading : 0;

        return lastReading;
    }

    /*
     * Ensures the load cell is ready before use.
     *
     * Waits for the HX711 to become responsive within the specified timeout.
     * If the module fails to respond in time, a warning is printed to Serial.
     *
     * @param timeoutMs Maximum time in milliseconds to wait.
     * @return True if the HX711 becomes ready, false if the timeout is reached.
     */
    bool makeReady(const unsigned long timeoutMs = 5000) {
        const unsigned long start = millis();
        while (!loadCell.is_ready()) {
            if (millis() - start > timeoutMs) {
                Serial.println("HX711 not ready!");
                return false;
            }
            loadCell.wait_ready_timeout(200);
        }
        return true;
    }
};

#endif //SCALE_IO_SCALE_H
