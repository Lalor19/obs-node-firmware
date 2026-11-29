#pragma once 
#include <time.h>

/** @brief Monthly communication window - in UTC. */
class CommWindow {
public:
    CommWindow(int day, int startHour, int endHour) 
    : day(day), startHour(startHour), endHour(endHour) {}

/** @brief True if t lies inside the window. */
bool isOpen(time_t t) const;

private:
    int day;
    int startHour;
    int endHour;    // The window closes at the start of this hour.
};