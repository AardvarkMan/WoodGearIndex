#include "MotionController.h"
#include "BoardPins.h"
#include <Arduino.h>
#include <assert.h>

int main() {
    Settings s;
    s.stepsPerDegree = 10;
    s.backlash = 2;
    s.calibrated = true;
    MotionController motor;
    assert(!AccelStepper::constructorEnable);
    assert(outputCount == 0 && writeCount == 0 && pinEventCount == 0);
    motor.begin(s);
    assert(!motor.moving());
    assert(outputCount == 2 && writeCount == 2 && highWriteCount == 0);
    assert(pinEventCount == 4);
    assert(!pinEvents[0].mode && pinEvents[0].pin == BoardPins::Step && pinEvents[0].value == LOW);
    assert(pinEvents[1].mode && pinEvents[1].pin == BoardPins::Step && pinEvents[1].value == OUTPUT);
    assert(!pinEvents[2].mode && pinEvents[2].pin == BoardPins::Dir && pinEvents[2].value == LOW);
    assert(pinEvents[3].mode && pinEvents[3].pin == BoardPins::Dir && pinEvents[3].value == OUTPUT);
    assert(AccelStepper::moveCalls == 0 && AccelStepper::runCalls == 0);
    assert(!motor.service());
    assert(AccelStepper::runCalls == 0);
    assert(motor.move(100, s));
    assert(!motor.move(200, s));
    assert(AccelStepper::lastTarget == 100);
    assert(motor.service());
    assert(motor.logicalPosition() == 100);
    assert(motor.move(0, s));
    assert(AccelStepper::lastTarget == -20);
    assert(motor.service());
    assert(motor.logicalPosition() == 0);
    s.invert = true;
    assert(motor.move(100, s));
    assert(AccelStepper::inverted);
    assert(motor.service());
    motor.resetRelative();
    s.calibrated = false;
    assert(!motor.move(100, s));
    assert(motor.testMove(1, s));
    assert(AccelStepper::lastTarget == 50);
    motor.stop();
    assert(!motor.moving());
    int runsAtStop = AccelStepper::runCalls;
    assert(!motor.service());
    assert(AccelStepper::runCalls == runsAtStop);
}
