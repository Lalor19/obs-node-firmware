#pragma once
#include <Arduino.h>
#include "interfaces/ISensor.h"

/** @brief Paroscientific Digiquartz pressure sensor (unit 01), connected by serial (RS-232). */
class PressureSensor : public ISensor {
public:
    /** @param serial Serial port the sensor is connected to (9600 baud by default). */
    explicit PressureSensor(Stream& serial) : serial(serial) {}

    std::optional<float> read() override;

private:
    static const unsigned long TIMEOUT_MS = 30000;   // Average time for a P3 response is 20 seconds.

    Stream& serial;
};