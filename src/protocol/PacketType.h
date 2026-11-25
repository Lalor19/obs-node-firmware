/*   Constants are based on the ahoi modem's firmware
 *   (src/types.h), TUHH, BSD 3-Clause license.
 *   https://collaborating.tuhh.de/e-24/public/ahoi/firmware
 */

 #pragma once
 #include <stdint.h>

 /** @brief acoustic packet types. Per ahoi firmware: 0x00-0x7E are user-defined and 0x7F is reserved for acknowledgements. 
  *  0x00 is left unused because a packet that was not filled properly has all bytes at 0.
  */
 enum class PacketType : uint8_t {
    DATA = 0x01,    // Data transmission.
    REQUEST = 0x02, // Request for a data segment.
    ACK = 0x7F,     // Acknowledgement.
 };