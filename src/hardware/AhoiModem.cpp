#include "AhoiModem.h"
#include "app/EventLogger.h"
#include "protocol/AhoiPacket.h"
#include "protocol/PacketType.h"
#include "protocol/StatusFlag.h"
#include <string.h>

bool AhoiModem::send(const char* buf, int len) {
    if (len < 0 || len > AhoiPacket::MAX_PAYLOAD) {
        EventLogger::write("modem: message too long for one packet");
        return false;
    }

    AhoiPacket p = {};
    p.src = 0;  // Modem fills in own address.
    p.dst = surface;
    p.type = static_cast<uint8_t>(PacketType::DATA);
    p.status = ACK_PLAIN;
    p.dsn = seq++;
    p.len = len;
    memcpy(p.payload, buf, len);

    uint8_t bytes[AhoiPacket::HEADER_LEN + AhoiPacket::MAX_PAYLOAD];
    int n = packetToBytes(p, bytes, sizeof(bytes));

    // Worst case, every byte is a stuffed DLE + 4 bytes for start and end markers.
    uint8_t framed[2 * sizeof(bytes) + 4];
    int size = AhoiFrame::encode(bytes, n, framed, sizeof(framed));
    if (size < 0) {
        return false;
    }

    if (serial.write(framed, size) != (size_t)size) {
        EventLogger::write("modem: serial write failed");
        return false;
    }
    sentCount++;
    return true;
}

int AhoiModem::receive(char* buf, int len) {
    while (serial.available() > 0) {
        if (!decoder.feed(serial.read())) {
            continue;
        }

        AhoiPacket p;
        if (!bytesToPacket(decoder.data(), decoder.length(), p)) {
            EventLogger::write("modem: received invalid packet");
            continue;
        }

        if (p.type == static_cast<uint8_t>(PacketType::ACK)) {
            ackCount++;
        } else if (p.type == static_cast<uint8_t>(PacketType::REQUEST)) {
            int n = p.len < len ? p.len : len;
            memcpy(buf, p.payload, n);
            return n;
        }
    }
    return 0;
}