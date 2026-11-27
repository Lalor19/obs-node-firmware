#include "Compressor.h"
#include <math.h>

namespace Compressor {
    namespace {
        // Shifts bits 1 step left doubling the number.
        // Shifts bits 31 steps right leaving only the sign (+/-).
        uint32_t zigzag(int32_t v) {
            return ((uint32_t)v << 1) ^ (uint32_t)(v >> 31);
        }

        int32_t unzigzag(uint32_t u) {
            return (int32_t)(u >> 1) ^ -(int32_t)(u & 1);
        }
    }

    int compress(const float* in, int n, uint8_t* out, int max) {
        int pos = 0;
        int32_t previous = 0;

        for (int i = 0; i < n; i++) {
            int32_t current = lroundf(in[i] * 100.0f);  // Removes the two last decimals.
            uint32_t u = zigzag(current - previous);
            previous = current;

            // Varint: 7 bits per byte
            // Most significant bit set means another byte follows.
            while (u >= 0x80) {
                if (pos >= max) {
                    return -1;
                }
                out[pos++] = (uint8_t)(u | 0x80);
                u >>= 7;
            }
            if (pos>= max) {
                return -1;
            }
            out[pos++] = (uint8_t)u;
        }
        return pos;
    }

    int decompress(const uint8_t* in, int len, float* out, int max) {
        int pos = 0;
        int count = 0;
        int32_t previous = 0;

        while (pos < len) {
            if (count >= max) {
                return -1;
            }

            uint32_t u = 0;
            int shift = 0;
            while (true) {
                if (pos >= len || shift > 28) {
                    return -1;
                }
                uint8_t byte = in[pos++];
                u |= (uint32_t)(byte & 0x7F) << shift;
                if ((byte & 0x80) == 0) {
                    break;
                }
                shift += 7;
            }
            previous += unzigzag(u);
            out[count++] = previous / 100.0f;
        }
        return count;
    }
}