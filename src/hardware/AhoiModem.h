#pragma once
#include <Arduino.h>
#include "interfaces/ILink.h"
#include "protocol/AhoiFrame.h"
#include "protocol/PacketType.h"

/** @brief Link to the ahoi modem.
 *  Sends messages as data packets to the surface modem,
 *  and passes on received request packets.
 */
class AhoiModem : public ILink {
public:
    /** @param serial The serial port the modem is connected to. 
     *  @param destination Address of the modem to communicate with.
     *  @param sendType Packet type for outgoing messages (seafloor: DATA, surface: REQUEST)
     *  @param receiveType Packet type passed on by receive() (seafloor: REQUEST, surface: DATA)
     */
    AhoiModem(Stream& serial, uint8_t destination, 
              PacketType sendType = PacketType::DATA, 
              PacketType receiveType = PacketType::REQUEST) 
              : serial(serial), destination(destination), 
              sendType(static_cast<uint8_t>(sendType)), 
              receiveType(static_cast<uint8_t>(receiveType)) {}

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
    uint8_t destination;
    uint8_t sendType;
    uint8_t receiveType;
    uint8_t seq = 0;
    AhoiFrame::Decoder decoder;
    uint32_t sentCount = 0;
    uint32_t ackCount = 0;
};