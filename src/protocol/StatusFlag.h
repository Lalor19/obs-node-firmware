/*   Constants are based on the ahoi modem's firmware
 *   (src/types.h), TUHH, BSD 3-Clause license.
 *   https://collaborating.tuhh.de/e-24/public/ahoi/firmware
 */

 #pragma once
 #include <stdint.h>

 /** @brief Bits in the packet status field.
  *  Bits 0-1 hold the ack request, 2 the FEC flag and 3-7 are reserved (per ahoi docs).
  */
 enum StatusFlag : uint8_t {
    ACK_NONE = 0x00,    // No ack requested.
    ACK_PLAIN = 0x01,   // Request an ack.
    ACK_RANGING = 0x02, // Request an ack with ranging info.
    FEC = 0x04,         // Lower redundancy forward error correction.
 };

 const uint8_t ACK_MASK = 0x03;     // Isolates th ack request bits..