#pragma once
#include <Arduino.h>
#include "interfaces/ISensor.h"

/** @brief Paroscientific Digiquartz pressure sensor, connected by serial (RS-232).*/
class PressureSensor : public ISensor {
public:
    /** @param serial Serial port the sensor is connected to (9600 baud by default).
     *  @param unitId Address of the sensor, 1 unless changed in its config.
     */
    PressureSensor(Stream& serial, uint8_t unitId = 1) : serial(serial), unitId(unitId) {}

    std::optional<float> read() override;

private:
    static const unsigned long TIMEOUT_MS = 3000;
    Stream& serial;
    uint8_t unitId;
};

