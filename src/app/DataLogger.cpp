#include "DataLogger.h"
#include "EventLogger.h"
#include "protocol/MissingReading.h"

bool DataLogger::sample() {
    time_t t = clock.now();

    std::optional<float> p = sensor.read();
    if (!p) {
        EventLogger::write("datalogger: sensor read failed");
        storage.write(t, MISSING_READING);  // Keeps the one minute spacing. 
        return false;
    }

    if (!storage.write(t, *p)) {
        EventLogger::write("datalogger: storage write failed");
        return false;
    }
    return true;
}