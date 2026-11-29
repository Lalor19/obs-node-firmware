#ifndef PIO_UNIT_TESTING
#include <Arduino.h>
#include <Wire.h>
#include <hardware/watchdog.h>
#include <hardware/structs/watchdog.h>
#include <hardware/sync.h>
#include "app/EventLogger.h"
#include "app/DataLogger.h"
#include "app/RequestHandler.h"
#include "app/CommWindow.h"
#include "hardware/Rtc.h"
#include "hardware/CsvStorage.h"
#include "hardware/AhoiModem.h"
#include "hardware/ModemPower.h"
#include "hardware/PressureSensor.h"

const uint8_t SURFACE_ADDRESS = 2;     // ahoi address of the surface modem
const uint32_t MODEM_BAUD = 115200;    // check against the modem's configuration
const uint32_t SENSOR_BAUD = 9600;     // Digiquartz default
const uint32_t WATCHDOG_MS = 8000;     // reboot if loop() stalls this long; longer than the 3 s sensor timeout
const pin_size_t RTC_ALARM_PIN = 9;    // DS3231 SQW, goes low at the start of every minute
const pin_size_t MODEM_POWER_PIN = 10; // MOSFET gate: HIGH = modem on
const uint32_t MODEM_BOOT_MS = 3000;   // time for the modem to start after power-on; check with the real modem

const pin_size_t SENSOR_TX_PIN = 24;
const pin_size_t SENSOR_RX_PIN = 25;

Rtc rtc(Wire);
CsvStorage storage("data");
SerialPIO sensorSerial(SENSOR_TX_PIN, SENSOR_RX_PIN);
PressureSensor sensor(sensorSerial);
DataLogger dataLogger(sensor, rtc, storage);
AhoiModem modem(Serial1, SURFACE_ADDRESS);
ModemPower modemPower(MODEM_POWER_PIN, Serial1, MODEM_BAUD, MODEM_BOOT_MS);
RequestHandler requestHandler(modem, storage);
CommWindow window(1, 12, 15);          // 12:00-15:00 UTC on the 1st of each month.

bool rtcOk = false;
bool alarmOk = false;                  // False: no RTC alarm, so time readings with millis() instead
volatile bool alarmFired = false;      // Set by the interrupt, read in loop()
unsigned long lastSampleMs = 0;

void onRtcAlarm() {
    alarmFired = true;
}

// Serial commands for the bench: T<unix time> sets the clock, N prints it.
void handleSerialCommands() {
    if (!Serial.available()) {
        return;
    }
    String line = Serial.readStringUntil('\n');
    line.trim();

    if (line.startsWith("T")) {
        rtc.setTime(line.substring(1).toInt());
        alarmOk = rtc.enableMinuteAlarm();  
        EventLogger::write("rtc: time set");
    } else if (line == "N") {
        Serial.println((unsigned long)rtc.now());
    }
}

// Sleeps until any interrupt: the RTC alarm, the modem or USB serial.
void sleepUntilInterrupt() {
    // The watchdog is paused while asleep.
    hw_clear_bits(&watchdog_hw->ctrl, WATCHDOG_CTRL_ENABLE_BITS);

    // Interrupts off around the check, so an alarm that fires just before sleeping isn't missed:
    // A pending interrupt still wakes __wfi() straight away.
    noInterrupts();
    if (!alarmFired) {
        __wfi();
    }
    interrupts();

    rp2040.wdt_begin(WATCHDOG_MS);
}

void setup() {
    modemPower.begin();                     // Modem off until a window opens.

    Wire.begin();
    rtcOk = rtc.begin();
    bool sdOk = storage.begin();

    EventLogger::init("log.txt", rtcOk ? &rtc : nullptr);
    if (!rtcOk) EventLogger::write("rtc: DS3231 not found");
    if (!sdOk) EventLogger::write("storage: SD card not found");

    // Record whether the last restart came from the watchdog, i.e. after a hang.
    if (watchdog_enable_caused_reboot()) {
        EventLogger::write("watchdog: recovered from a hang");
    }

    pinMode(RTC_ALARM_PIN, INPUT_PULLUP);   // SQW needs a pull-up
    attachInterrupt(digitalPinToInterrupt(RTC_ALARM_PIN), onRtcAlarm, FALLING);
    alarmOk = rtcOk && rtc.enableMinuteAlarm();
    if (!alarmOk) EventLogger::write("rtc: minute alarm unavailable, not sleeping");

    sensorSerial.begin(SENSOR_BAUD);
    EventLogger::write("node started");

    rp2040.wdt_begin(WATCHDOG_MS);
}

void loop() {
    rp2040.wdt_reset();   // Tell the watchdog the loop is still running.
    handleSerialCommands();

    if (alarmOk) {
        // Normal case: the RTC alarm wakes the board once a minute.
        if (alarmFired) {
            alarmFired = false;
            rtc.clearAlarm();
            dataLogger.sample();
        }
    } else if (millis() - lastSampleMs >= 60000) {
        // Fallback without RTC alarm: time readings with millis(), no sleep.
        lastSampleMs = millis();
        dataLogger.sample();
    }

    // Modem on only during the window. Without an RTC the window can't be known,
    // so keep the modem on to stay reachable.
    modemPower.set(rtcOk ? window.isOpen(rtc.now()) : true);

    if (modemPower.isOn()) {
        requestHandler.poll();
    }

    if (alarmOk) {
        sleepUntilInterrupt();
    }
}
#endif