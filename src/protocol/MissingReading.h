#pragma once

/** @brief Value stored in place of a failed reading.
 * Pressure can't be negative, so can't be mistaken for a real reading.
 */

 const float MISSING_READING = -999.99f;