/*   Command and reply format are based on the Paroscientific Digiquartz manual.
 *   https://paroscientific.com/pdf/8819-001_AE.pdf
 */
#pragma once
#include <optional>

/** @brief The Digiquartz's serial command language, for the sensor with the factory unit ID 01. */
namespace DigiquartzProtocol {
    /** @brief Asks unit 01 to sample and send one pressure measurement (P3). */
    const char* const SAMPLE_COMMAND = "*0100P3\r\n";

    /** @brief Reads the pressure from a reply line
     *  @return The pressure, or empty if the reply is invalid or not from unit 01.
     */
    std::optional<float> parseReply(const char* reply);
}