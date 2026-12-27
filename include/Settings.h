#pragma once
#include <stdint.h>

struct Settings {
    double stepsPerDegree = 0;
    double backlash = 0;
    double increment = 1;
    double speed = 400;
    double acceleration = 200;
    uint32_t divisions = 32;
    bool invert = false;
    bool degrees = false;
    bool calibrated = false;
    bool valid() const;
};

class SettingsStore {
public:
    bool load(Settings& settings);
    bool save(const Settings& settings);
    bool requiresSave() const { return needsSave_; }
private:
    bool needsSave_ = false;
};
