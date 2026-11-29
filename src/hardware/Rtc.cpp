#include "Rtc.h"

bool Rtc::begin() {
    return rtc.begin(&wire);
}

bool Rtc::setTime(time_t t) {
    rtc.adjust(DateTime(t));
    return true;
}

time_t Rtc::now() {
    return rtc.now().unixtime();
}

bool Rtc::enableMinuteAlarm() {
    rtc.disableAlarm(1);
    rtc.clearAlarm(1);
    rtc.clearAlarm(2);
    rtc.writeSqwPinMode(DS3231_OFF); 
    return rtc.setAlarm2(rtc.now(), DS3231_A2_PerMinute);   // Fires when seconds = 00.
}

void Rtc::clearAlarm() {
    rtc.clearAlarm(2);
}
