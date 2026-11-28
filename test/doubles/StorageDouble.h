#pragma once
#include <time.h>
#include <vector>
#include "interfaces/IStorage.h"

/** @brief Storage for tests: keeps readings in memory instead of on an SD card. */
class StorageDouble : public IStorage {
public:
    struct Reading { time_t t; float p; };
    std::vector<Reading> readings;

    bool write(time_t t, float p) override {
        readings.push_back({t, p});
        return true;
    }

    int read(time_t from, time_t to, int step, float* out, int max) override {
        if (step < 1) {
            step = 1;
        }
        int count = 0;
        int index = 0;
        for (const Reading& r : readings) {
            if (count >= max) {
                break;
            }
            if (r.t < from || r.t > to) {
                continue;
            }
            if (index % step == 0) {
                out[count++] = r.p;
            }
            index++;
        }
        return count;
    }
};