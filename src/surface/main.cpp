#ifndef PIO_UNIT_TESTING
#include <Arduino.h>
#include <Wire.h>
#include <RTClib.h>
#include <hardware/watchdog.h>
#include "app/EventLogger.h"
#include "hardware/Rtc.h"
#include "hardware/CsvStorage.h"
#include "hardware/AhoiModem.h"
#include "protocol/AhoiPacket.h"
#include "protocol/PacketType.h"
#include "protocol/SegmentFormat.h"

const uint8_t NODE_ADDRESS = 1;               // ahoi address of the seafloor node's modem
const uint32_t MODEM_BAUD = 115200;           // check against the modem's configuration
const uint32_t WATCHDOG_MS = 8000;            // reboot if loop() stalls this long
const uint32_t REPLY_TIMEOUT_MS = 60000;      // a request is finished when no packet arrives for this long

Rtc rtc(Wire);
CsvStorage storage("received");
AhoiModem modem(Serial1, NODE_ADDRESS, PacketType::REQUEST, PacketType::DATA);

bool waiting = false;            // A request is sent, waiting for its reply.
uint32_t expectedNext = 0;       // Time the next value should have, to spot lost packets.
unsigned long lastPacketMs = 0;
int packetsThisRequest = 0;

void sendRequest(uint32_t from, uint32_t to, uint8_t step) {
    uint8_t request[SegmentFormat::REQUEST_LEN];
    SegmentFormat::buildRequest(from, to, step, request);
    if (!modem.send((const char*)request, sizeof(request))) {
        EventLogger::write("request: send failed");
        return;
    }
    waiting = true;
    expectedNext = from;
    lastPacketMs = millis();
    packetsThisRequest = 0;

    char msg[64];
    snprintf(msg, sizeof(msg), "request: sent %lu-%lu step %u", (unsigned long)from, (unsigned long)to, step);
    EventLogger::write(msg);
}

void handleReply(const uint8_t* bytes, int len) {
    uint32_t start;
    uint16_t interval;
    float values[AhoiPacket::MAX_PAYLOAD];
    int count = SegmentFormat::parseReply(bytes, len, start, interval, values, AhoiPacket::MAX_PAYLOAD);
    if (count < 0) {
        EventLogger::write("reply: invalid packet");
        return;
    }

    // Each packet has its own start time; a jump means a packet was lost.
    if (count > 0 && start != expectedNext) {
        char msg[64];
        snprintf(msg, sizeof(msg), "reply: gap, expected %lu got %lu", (unsigned long)expectedNext, (unsigned long)start);
        EventLogger::write(msg);
    }

    for (int i = 0; i < count; i++) {
        uint32_t t = start + i * interval;
        storage.write(t, values[i]);
        Serial.printf("%lu,%.2f\n", (unsigned long)t, values[i]);
    }
    if (count > 0) {
        expectedNext = start + count * interval;
    }
    lastPacketMs = millis();
    packetsThisRequest++;
}

void finishRequestIfDone() {
    if (!waiting || millis() - lastPacketMs < REPLY_TIMEOUT_MS) {
        return;
    }
    waiting = false;

    char msg[48];
    if (packetsThisRequest == 0) {
        snprintf(msg, sizeof(msg), "request: no reply");
    } else {
        snprintf(msg, sizeof(msg), "request: done, %d packets", packetsThisRequest);
    }
    EventLogger::write(msg);
}

// Serial commands: T<unix time> sets the clock, N prints it,
// R <YYYY-MM-DD HH:MM> <YYYY-MM-DD HH:MM> [step] requests a data segment (UTC).
void handleSerialCommands() {
    if (!Serial.available()) {
        return;
    }
    String line = Serial.readStringUntil('\n');
    line.trim();

    if (line.startsWith("T")) {
        rtc.setTime(line.substring(1).toInt());
        EventLogger::write("rtc: time set");
    } else if (line == "N") {
        Serial.println((unsigned long)rtc.now());
    } else if (line.startsWith("R")) {
        int y1, mo1, d1, h1, mi1, y2, mo2, d2, h2, mi2;
        unsigned long from, to;
        unsigned int step = 1;

        // Dates in UTC: R 2026-12-01 12:00 2026-12-01 16:00 [step]
        if (sscanf(line.c_str() + 1, "%d-%d-%d %d:%d %d-%d-%d %d:%d %u",
                   &y1, &mo1, &d1, &h1, &mi1, &y2, &mo2, &d2, &h2, &mi2, &step) >= 10) {
            from = DateTime(y1, mo1, d1, h1, mi1, 0).unixtime();
            to = DateTime(y2, mo2, d2, h2, mi2, 0).unixtime();
        // Unix times also work: R 1796126400 1796140800 [step]
        } else if (sscanf(line.c_str() + 1, "%lu %lu %u", &from, &to, &step) >= 2) {
            // Already in unix time.
        } else {
            Serial.println("usage: R <YYYY-MM-DD HH:MM> <YYYY-MM-DD HH:MM> [step]");
            return;
        }

        if (to < from || step < 1 || step > 255) {
            Serial.println("invalid request: check the times and step");
            return;
        }
        if (waiting) {
            Serial.println("busy: still waiting for the previous reply");
            return;
        }
        sendRequest(from, to, step);
    }
}

void setup() {
    Wire.begin();
    bool rtcOk = rtc.begin();
    bool sdOk = storage.begin();

    EventLogger::init("log.txt", rtcOk ? &rtc : nullptr);
    if (!rtcOk) EventLogger::write("rtc: DS3231 not found");
    if (!sdOk) EventLogger::write("storage: SD card not found");

    if (watchdog_enable_caused_reboot()) {
        EventLogger::write("watchdog: recovered from a hang");
    }

    Serial1.begin(MODEM_BAUD);
    EventLogger::write("surface started");

    rp2040.wdt_begin(WATCHDOG_MS);
}

void loop() {
    rp2040.wdt_reset();
    handleSerialCommands();

    char buf[AhoiPacket::MAX_PAYLOAD];
    int n;
    while ((n = modem.receive(buf, sizeof(buf))) > 0) {
        handleReply((const uint8_t*)buf, n);
    }

    finishRequestIfDone();
}
#endif