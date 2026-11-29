#pragma once
#include <Arduino.h>
#include "interfaces/ILink.h"
#include "protocol/AhoiFrame.h"

/** @brief Link to the ahoi modem.
 *  Sends messages as data packets to the surface modem,
 *  and passes on received request packets.
 */
class AhoiModem : public ILink {
public:
    /** @param serial The serial port the modem is connected to. 
     *  @param surface Address of the surface modem.
     */
    AhoiModem(Stream& serial, uint8_t surface) : serial(serial), surface(surface) {}

    /** @brief Checks for incoming bytes and 
     *  copies the payload of a received request into buf. 
     *  @return Number of bytes written to buf or 0 if no complete request arrived.
     */
    int receive(char* buf, int len) override;

    /** @brief Sends one message (max 128 bytes) as a DATA packet, requesting an ack. */
    bool send(const char* buf, int len) override;

    /** @brief Number of packets sent, for the transmission succes rate. */
    uint32_t packetsSent() const { return sentCount; }

    /** Number of acks received from surface modem. */
    uint32_t acksReceived() const { return ackCount; }

private:
    Stream& serial;
    uint8_t surface;
    uint8_t seq = 0;
    AhoiFrame::Decoder decoder;
    uint32_t sentCount = 0;
    uint32_t ackCount = 0;
};