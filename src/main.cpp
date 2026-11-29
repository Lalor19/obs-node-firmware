#ifndef PIO_UNIT_TESTING
#include <Arduino.h>
#include <Wire.h>
#include <hardware/watchdog.h>
#include "app/EventLogger.h"
#include "app/DataLogger.h"
#include "app/RequestHandler.h"
#include "hardware/Rtc.h"
#include "hardware/CsvStorage.h"
#include "hardware/AhoiModem.h"
#include "hardware/PressureSensor.h"

const uint8_t SURFACE_ADDRESS = 2;     // ahoi address of the surface modem
const uint32_t MODEM_BAUD = 115200;    // check against the modem's configuration
const uint32_t SENSOR_BAUD = 9600;     // Digiquartz default
const uint32_t WATCHDOG_MS = 8000;     // reboot if loop() stalls this long; longer than the 3 s sensor timeout

// TODO: set to the GPIO pins wired to the RS-232 level shifter (check the Adalogger pinout).
const pin_size_t SENSOR_TX_PIN = 10;
const pin_size_t SENSOR_RX_PIN = 11;

Rtc rtc(Wire);
CsvStorage storage("data");
SerialPIO sensorSerial(SENSOR_TX_PIN, SENSOR_RX_PIN);
PressureSensor sensor(sensorSerial);
DataLogger dataLogger(sensor, rtc, storage);
AhoiModem modem(Serial1, SURFACE_ADDRESS);
RequestHandler requestHandler(modem, storage);

time_t lastMinute = 0;

// Serial commands for the bench: T<unix time> sets the clock, N prints it.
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
    }
}

void setup() {
    Wire.begin();
    bool rtcOk = rtc.begin();
    bool sdOk = storage.begin();

    EventLogger::init("log.txt", rtcOk ? &rtc : nullptr);
    if (!rtcOk) EventLogger::write("rtc: DS3231 not found");
    if (!sdOk) EventLogger::write("storage: SD card not found");

    // Record whether the last restart came from the watchdog, i.e. after a hang.
    if (watchdog_enable_caused_reboot()) {
        EventLogger::write("watchdog: recovered from a hang");
    }

    sensorSerial.begin(SENSOR_BAUD);
    Serial1.begin(MODEM_BAUD);
    EventLogger::write("node started");

    rp2040.wdt_begin(WATCHDOG_MS);
}

void loop() {
    rp2040.wdt_reset();   // tell the watchdog the loop is still running
    handleSerialCommands();

    // Take one reading at the start of every minute.
    time_t minute = rtc.now() / 60;
    if (minute != lastMinute) {
        lastMinute = minute;
        dataLogger.sample();
    }

    // TODO: only during communication windows, and sleep in between.
    requestHandler.poll();
}
#endif