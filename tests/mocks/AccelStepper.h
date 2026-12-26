#pragma once
#include <Arduino.h>
#include <stdint.h>

class AccelStepper {
public:
    static constexpr int DRIVER = 1;
    inline static long lastTarget = 0;
    inline static bool inverted = false;
    inline static int moveCalls = 0;
    inline static int runCalls = 0;
    inline static bool constructorEnable = true;
    AccelStepper(uint8_t interface = 4, uint8_t pin1 = 2, uint8_t pin2 = 3,
                 uint8_t pin3 = 4, uint8_t pin4 = 5, bool enable = true) {
        constructorEnable = enable;
        if (enable && interface) {
            pinMode(pin1, OUTPUT);
            pinMode(pin2, OUTPUT);
            if (interface == 3 || interface == 6) pinMode(pin3, OUTPUT);
            if (interface == 4 || interface == 8) {
                pinMode(pin3, OUTPUT);
                pinMode(pin4, OUTPUT);
            }
        }
    }
    void setMinPulseWidth(unsigned int) {}
    void setMaxSpeed(float) {}
    void setAcceleration(float) {}
    void setPinsInverted(bool dir, bool, bool) { inverted = dir; }
    void moveTo(long pos) { ++moveCalls; target_ = lastTarget = pos; }
    bool run() { ++runCalls; current_ = target_; return true; }
    long distanceToGo() const { return target_ - current_; }
    long currentPosition() const { return current_; }
    void setCurrentPosition(long pos) { current_ = target_ = pos; }
private:
    long current_ = 0;
    long target_ = 0;
};
