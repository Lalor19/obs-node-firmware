#include "RequestHandler.h"
#include "EventLogger.h"
#include "Compressor.h"

namespace {
    const uint16_t SAMPLE_INTERVAL_S = 60;

    uint32_t readU32(const uint8_t* b) {
        return (uint32_t)b[0] | ((uint32_t)b[1] << 8) | 
               ((uint32_t)b[2] << 16) | ((uint32_t)b[3] << 24);
    }

    void writeU32(uint8_t* b, uint32_t v) {
        b[0] = v; b[1] = v >> 8; b[2] = v >> 16; b[3] = v >> 24;
    }
    void writeU16(uint8_t* b, uint16_t v) {
        b[0] = v; b[1] = v >> 8;
    }
}

bool RequestHandler::poll() {
    uint8_t request[REQUEST_LEN + 1];   // One extra byte to catch requests that are too long.
    int n = link.receive((char*)request, sizeof(request));
    if (n <= 0) {
        return false;   // Nothing received.
    }
    if (n != REQUEST_LEN) {
        EventLogger::write("requesthandler: malformed request");
        return false;
    }

    time_t from = readU32(request);
    time_t to = readU32(request + 4);
    int step = request[8];
    if (step < 1 || to < from) {
        EventLogger::write("requesthandler: invalid request");
        return false;
    }

    float values [MAX_VALUES];
    int total = storage.read(from, to, step, values, MAX_VALUES);
    uint16_t interval = SAMPLE_INTERVAL_S * step;

    // Sends the values in packets of at most MAX_REPLY bytes, each with its own header.
    int sent = 0;
    do {
        uint8_t reply[MAX_REPLY];
        writeU32(reply, (uint32_t)(from + sent * interval));
        writeU16(reply + 4, interval);
    
        // Fits as many remaining readings as the packet allows.
        int count = total - sent;
        int size = 0;
        while (count > 0) {
            size = Compressor::compress(values + sent, count, reply + REPLY_HEADER_LEN, MAX_REPLY - REPLY_HEADER_LEN);
            if (size >= 0) {
                break;
            }
            count--;
        }
        if (count == 0) {
            size = 0;
        }
        if (!link.send((const char*)reply, REPLY_HEADER_LEN + size)) {
            EventLogger::write("requesthandler: send failed");
            return false;
        }
        sent += count;
    } while (sent < total);

    return true;
}