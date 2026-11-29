#include "PressureSensor.h"
#include "protocol/PressureParser.h"

std::optional<float> PressureSensor::read() {
    // Empty the buffer.
    while (serial.available() > 0) {
        serial.read();
    }

    char command[16];
    snprintf(command, sizeof(command), "*02u00P3\r\n", unitId); // Request a sample (pressure reading).
    serial.print(command);

    char reply[32];
    serial.setTimeout(TIMEOUT_MS);
    size_t n = serial.readBytesUntil('\n', reply, sizeof(reply) - 1);
    if (n == 0) {
        return std::nullopt;    // No reply within the timeout.
    }
    reply[n] = '\0';

    return parsePressure(reply, unitId);
}