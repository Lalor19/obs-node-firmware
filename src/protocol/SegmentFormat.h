#pragma once
#include <stdint.h>

/** @brief Byte layout of (data) segment requests and replies, shared by node and surface.
 *  Request: from (4 bytes), to (4 bytes), step (1 byte).
 *  Reply: start time (4 bytes), interval between values in seconds (2 bytes), compressed values.
 *  All numbers little endian.
 */

namespace SegmentFormat {
    const int REQUEST_LEN = 9;
    const int REPLY_HEADER_LEN = 6;

    /** @brief Writes a request into out */
    void buildRequest(uint32_t from, uint32_t to, uint8_t step, uint8_t* out);

    /** @brief Reads a reply packet.
     *  @return Number of values written to out, or -1 if reply is invalid.
     */
    int parseReply(const uint8_t*, int len, uint32_t& start, uint16_t& interval, float* out, int max);
}