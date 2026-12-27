#include "MotionController.h"
#include "BoardPins.h"
#include <Arduino.h>
#include <limits.h>
#include <math.h>

// The two unused DRIVER pins precede the constructor's output-enable argument.
MotionController::MotionController() : motor_(AccelStepper::DRIVER, BoardPins::Step, BoardPins::Dir, 0, 0, false) {}
void MotionController::begin(const Settings& s) {
    if (BOARD_WIRING_VERIFIED) {
        digitalWrite(BoardPins::Step, LOW);
        pinMode(BoardPins::Step, OUTPUT);
        digitalWrite(BoardPins::Dir, LOW);
        pinMode(BoardPins::Dir, OUTPUT);
    }
    motor_.setMinPulseWidth(10);
    motor_.setMaxSpeed(s.speed);
    motor_.setAcceleration(s.acceleration);
}
bool MotionController::move(int32_t target, const Settings& s) {
    if (active_ || !BOARD_WIRING_VERIFIED || !s.valid() || !s.calibrated) return false;
    int dir = (target > logicalPosition_) - (target < logicalPosition_);
    int64_t nextOffset = offset_;
    if (dir && direction_ && dir != direction_)
        nextOffset += static_cast<int64_t>(dir) * llround(s.backlash * s.stepsPerDegree);
    int64_t physicalTarget = static_cast<int64_t>(target) + nextOffset;
    if (physicalTarget < INT32_MIN + 2LL || physicalTarget > INT32_MAX - 2LL) return false;
    int64_t distance = physicalTarget - motor_.currentPosition();
    if (distance < -INT32_MAX + 2LL || distance > INT32_MAX - 2LL) return false;
    motor_.setPinsInverted(s.invert, false, false);
    motor_.setMaxSpeed(s.speed);
    motor_.setAcceleration(s.acceleration);
    offset_ = nextOffset;
    if (dir) direction_ = dir;
    targetLogical_ = target;
    motor_.moveTo(static_cast<long>(physicalTarget));
    active_ = true;
    Serial.printf("Motion target logical=%ld physical=%ld\n", static_cast<long>(target), static_cast<long>(physicalTarget));
    return true;
}
bool MotionController::testMove(int direction, const Settings& settings) {
    if (direction != -1 && direction != 1) return false;
    int64_t target = static_cast<int64_t>(logicalPosition_) + direction * 50;
    if (target < INT32_MIN + 2LL || target > INT32_MAX - 2LL) return false;
    Settings test = settings;
    test.calibrated = true;
    if (test.stepsPerDegree < 0.001) test.stepsPerDegree = 1;
    test.backlash = 0;
    return move(static_cast<int32_t>(target), test);
}
bool MotionController::service() {
    if (!active_) return false;
    motor_.run();
    if (motor_.distanceToGo() != 0) return false;
    active_ = false;
    logicalPosition_ = targetLogical_;
    Serial.println("Motion complete");
    return true;
}
void MotionController::setRelativeOrigin() {
    if (active_) return;
    motor_.setCurrentPosition(0);
    logicalPosition_ = 0;
    offset_ = 0;
}
void MotionController::resetRelative() {
    if (active_) return;
    setRelativeOrigin();
    direction_ = 0;
}
void MotionController::stop() {
    motor_.setCurrentPosition(motor_.currentPosition());
    active_ = false;
    direction_ = 0;
    offset_ = 0;
}
