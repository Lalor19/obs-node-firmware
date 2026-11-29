#include "PressureParser.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

std::optional<float> parsePressure(const char* reply, uint8_t unitId) {
    char prefix[6];
    snprintf(prefix, sizeof(prefix), "*00%02u", unitId);
    if (strncmp(reply, prefix, 5) != 0) {
        return std::nullopt;
    }

    const char* number = reply + 5;
    char* end;
    float value = strtof(number, &end);
    if (end == number) {
        return std::nullopt;
    }

    while (*end == '\r' || *end == '\n' || *end == ' ') {
        end++;
    }
    if (*end != '\0') {
        return std::nullopt;
    }
    return value;
}