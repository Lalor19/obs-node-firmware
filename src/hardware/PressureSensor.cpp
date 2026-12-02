#include "PressureSensor.h"
#include "protocol/DigiquartzProtocol.h"

std::optional<float> PressureSensor::read() {
    // Empty the buffer
    while (serial.available() > 0) {
        serial.read();
    }

    serial.print(DigiquartzProtocol::SAMPLE_COMMAND);

    char reply[32];
    serial.setTimeout(TIMEOUT_MS);
    size_t n = serial.readBytesUntil('\n', reply, sizeof(reply) - 1);
    if (n == 0) {
        return std::nullopt;   // No reply within the timeout.
    }
    reply[n] = '\0';

    return DigiquartzProtocol::parseReply(reply);
}