#include "DigiquartzProtocol.h"
#include <stdlib.h>
#include <string.h>

namespace DigiquartzProtocol {

std::optional<float> parseReply(const char* reply) {
    // Expected prefix: '*', destination 00 (host), source 01 (the sensor).
    const char* PREFIX = "*0001";
    const size_t PREFIX_LEN = 5;
    if (strncmp(reply, PREFIX, PREFIX_LEN) != 0) {
        return std::nullopt;
    }

    const char* number = reply + PREFIX_LEN;
    char* end;
    float value = strtof(number, &end);
    if (end == number) {
        return std::nullopt;   // no number after the prefix
    }

    // Only line endings or spaces may follow the number.
    while (*end == '\r' || *end == '\n' || *end == ' ') {
        end++;
    }
    if (*end != '\0') {
        return std::nullopt;
    }
    return value;
}

}