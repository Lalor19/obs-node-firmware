#pragma once
#include "interfaces/IRtc.h"
#include <Wire.h>
#include <RTClib.h>

/** @brief Real-time clock based on the DS3231*/
class Rtc : public IRtc{
public:
    explicit Rtc(TwoWire& wire) : wire(wire) {}

    /** @brief Initialises the clock. Returns false if the DS3231 is not found. */
    bool begin();

    /** @brief Sets the time, t is unix time (seconds since 1970-01-01, UTC). */
    bool setTime(time_t t);
    time_t now() override;

    /** @brief Makes the SQW pin go low at the start of every minute.
     *  @return False on failure.
     */
    bool enableMinuteAlarm();

    /** @brief Clears the alarm, so SQW goes high again until the next mnute. */
    void clearAlarm();

private:
    TwoWire& wire; 
    RTC_DS3231 rtc;
};