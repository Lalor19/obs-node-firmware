#pragma once
#include <stdint.h>
#include <string.h>
#include <vector>
#include "interfaces/ILink.h"

/** @brief Link for tests: returns a preset message and records everything sent. */
class LinkDouble : public ILink {
public:
    std::vector<uint8_t> incoming;              // Simulating an arriving message.
    std::vector<std::vector<uint8_t>> sent;     // Every message passed to send(), in order.
    bool sendOk = true;

    int receive(char* buf, int len) override {
        int n = (int)incoming.size() < len ? (int)incoming.size() : len;
        memcpy(buf, incoming.data(), n);
        incoming.clear();
        return n;
    }

    bool send(const char* buf, int len) override {
        sent.push_back(std::vector<uint8_t>(buf, buf + len));
        return sendOk;
    }
};