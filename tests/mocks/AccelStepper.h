#pragma once
#include <stdint.h>

class AccelStepper {
public:
    static constexpr int DRIVER = 1;
    inline static long lastTarget = 0;
    inline static bool inverted = false;
    AccelStepper(int, int, int, bool) {}
    void setMinPulseWidth(unsigned int) {}
    void setMaxSpeed(float) {}
    void setAcceleration(float) {}
    void setPinsInverted(bool dir, bool, bool) { inverted = dir; }
    void moveTo(long pos) { target_ = lastTarget = pos; }
    bool run() { current_ = target_; return true; }
    long distanceToGo() const { return target_ - current_; }
    long currentPosition() const { return current_; }
    void setCurrentPosition(long pos) { current_ = target_ = pos; }
private:
    long current_ = 0;
    long target_ = 0;
};
