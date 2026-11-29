#pragma once 
#include <Arduino.h>

/** @brief Switches the modem's power through a MOSFET. */
class ModemPower {
public:
    /** @param pin MOSFET gate, HIGH = modem on.
     *  @param serial Serial port the modem is connected to.
     *  @param baud Modem baud rate.
     *  @param bootMs Time the modem needs after power-on.
     */
    ModemPower(pin_size_t pin, HardwareSerial& serial, uint32_t baud, uint32_t bootMs)
    : pin(pin), serial(serial), baud(baud), bootMs(bootMs) {}

    /** @brief Sets the pin up with the modem off. */
    void begin();

    /** @brief Switches the modem on or off; does nothing if it's already in that state. */
    void set(bool on);

    bool isOn() const { return on; }

private:
    pin_size_t pin;
    HardwareSerial& serial;
    uint32_t baud;
    uint32_t bootMs;
    bool on = false;
};