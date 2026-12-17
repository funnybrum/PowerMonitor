#include "PowerMonitor.h"
#include "AutoOff.h"

void AutoOff::begin() {
    lastPowerOutOfRange = millis();
}

void AutoOff::loop() {
    uint32_t now = millis();
    float power_W = powerSensor.getPower_W();

    if (power_W >= AUTO_OFF_MIN_POWER_W && power_W <= AUTO_OFF_MAX_POWER_W) {
        if (now - lastPowerOutOfRange > AUTO_OFF_TIMEOUT_MS) {
            relay.off();
            lastPowerOutOfRange = now;
        }
    } else {
        lastPowerOutOfRange = now;
    }
}
