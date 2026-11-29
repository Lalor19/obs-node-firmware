#include "ModemPower.h"
#include "app/EventLogger.h"

void ModemPower::begin() {
    pinMode(pin, OUTPUT);
    digitalWrite(pin, LOW);
}

void ModemPower::set(bool turnOn) {
    if (turnOn == on) {
        return;
    }
    if (turnOn) {
        digitalWrite(pin, HIGH);
        delay(bootMs);  // Must stay below watchdog timeout.
        serial.begin(baud);
        EventLogger::write("modem: powered on"); 
    } else {
        serial.end();
        digitalWrite(pin, LOW);
        EventLogger::write("modem: powered off");
    }
    on = turnOn;
}