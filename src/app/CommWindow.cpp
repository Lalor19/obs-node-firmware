#include "CommWindow.h"

bool CommWindow::isOpen(time_t t) const {
    struct tm* now = gmtime(&t);
    return now->tm_mday == day &&
           now->tm_hour >= startHour &&
           now->tm_hour < endHour;
}