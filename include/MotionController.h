#pragma once
#include "Settings.h"
#include <AccelStepper.h>
#include <stdint.h>

class MotionController {
public:
    MotionController();
    void begin(const Settings& settings);
    bool move(int32_t logicalTarget, const Settings& settings);
    bool testMove(int direction, const Settings& settings);
    bool service();
    void setRelativeOrigin();
    void resetRelative();
    void stop();
    bool moving() const { return active_; }
    int32_t logicalPosition() const { return logicalPosition_; }
private:
    AccelStepper motor_;
    bool active_ = false;
    int direction_ = 0;
    int32_t logicalPosition_ = 0;
    int32_t targetLogical_ = 0;
    int64_t offset_ = 0;
};
