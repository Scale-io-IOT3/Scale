#ifndef SCALE_IO_SCALE_H
#define SCALE_IO_SCALE_H

#include <HX711.h>

class Scale {
    const long LOADCELL_OFFSET = -655428;
    const float LOADCELL_DIVIDER = -156.1f;

    HX711 loadCell;

public:
    void begin(const int D_OUT_PIN, const int SCK_PIN) {
        loadCell.begin(D_OUT_PIN, SCK_PIN);

        if (loadCell.is_ready()) {
            Serial.println("Ready!");
        }

        loadCell.set_scale(LOADCELL_DIVIDER);
        loadCell.set_offset(LOADCELL_OFFSET);
        delay(500);
    }

    float weigh() {
        if (!loadCell.wait_ready_timeout(500)) return 0;
        const float reading = loadCell.get_units(50);
        return reading > 0 ? reading : 0;
    }
};

#endif //SCALE_IO_SCALE_H
