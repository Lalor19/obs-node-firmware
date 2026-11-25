/*   Command constants are based on the ahoi modem's firmware
 *   (src/aci/aci_types.h), TUHH, BSD 3-Clause license.
 *   https://collaborating.tuhh.de/e-24/public/ahoi/firmware
 */

 #pragma once
 #include <stdint.h>

 /** @brief Commands to configure or query the modem itself.
  * Per ahoi firmware: 0x80 and up.
  */

enum class CommandType : uint8_t {
    CONFIG = 0x83,      // Read the modem configuration (getConfig).
    ID = 0x84,          // Get or set the modem address (set by sending a payload containing the id).
    BATVOLTAGE = 0x85,  // Read the modem's battery voltage(getBatVoltage).
    RESET = 0x87,       // Restart the modem (reset).
    POWERLEVEL = 0xB8,  // Get or set the transmit power level (getPowerLevel).
    PACKETSTAT = 0xC0,  // Read packet statistics (getPacketStat).
};