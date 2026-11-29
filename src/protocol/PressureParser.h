#pragma once
#include <stdint.h>
#include <optional>

/** @brief Reads the pressure from a Digiquartz reply 
 *  @param reply Reply line from sensor.
 *  @param unitId Address of the sensor.
 *  @return The pressure, or empty if reply is invalid.
 */
std::optional<float> parsePressure(const char* reply, uint8_t unitId);