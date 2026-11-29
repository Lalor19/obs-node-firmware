#include <stdio.h>
#include "app/EventLogger.h"

namespace EventLogger {
    bool init(const char*, IRtc*) { return true; }
    void write(const char* msg) { printf("log: %s\n", msg); }
}