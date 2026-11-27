#pragma once
#include <stdint.h>

/** 
 * @brief Module for compressing pressure readings before transmission.
 * Values are rounded to two decimals, then stored as varint-encoded differences. 
 */
namespace Compressor {
    /** @brief Compresses an array of readings into bytes.
     *  @param in Readings to compress.
     *  @param n Number of readings in in.
     *  @param out Array the compressed bytes are written into.
     *  @param max Size of out.
     *  @return Number of bytes written, or -1 if out is too small.
     */
    int compress(const float* in, int n, uint8_t* out, int max);

    /** @brief Rstores readings from compressed bytes.
     *  @param in Compressed bytes.
     *  @param len Number of bytes in in.
     *  @param out Array the readings are written into.
     *  @param max Size of out.
     *  @return Number of readings written, or -1 if out is too small.
     */
    int decompress(const uint8_t* in, int len, float* out, int max);
}