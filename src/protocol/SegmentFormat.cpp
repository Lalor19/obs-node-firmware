#include "SegmentFormat.h"
#include "app/Compressor.h"

namespace SegmentFormat {
    void buildRequest(uint32_t from, uint32_t to, uint8_t step, uint8_t* out) {
        out[0] = from; out[1] = from >> 8; out[2] = from >> 16; out[3] = from >> 24;
        out[4] = to; out[5] = to >> 8; out[6] = to >> 16; out[7] = to >> 24;
        out[8] = step;
    }

    int parseReply(const uint8_t* in, int len, uint32_t& start, uint16_t& interval, float* out, int max) {
        if (len < REPLY_HEADER_LEN) {
            return -1;
        }
        start = (uint32_t)in[0] | ((uint32_t)in[1] << 8) | ((uint32_t)in[2] << 16) | ((uint32_t)in[3] << 24);
        interval = in[4] | (in[5] << 8);
        return Compressor::decompress(in + REPLY_HEADER_LEN, len - REPLY_HEADER_LEN, out, max);
    }
}