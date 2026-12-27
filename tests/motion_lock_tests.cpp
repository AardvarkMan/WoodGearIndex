#include "MotionController.h"
#include <Arduino.h>
#include <assert.h>

int main() {
    Settings settings;
    settings.stepsPerDegree = 10;
    settings.calibrated = true;
    MotionController motor;
    assert(!AccelStepper::constructorEnable);
    assert(outputCount == 0 && writeCount == 0);
    motor.begin(settings);
    assert(!AccelStepper::constructorEnable);
    assert(outputCount == 0 && writeCount == 0);
    assert(!motor.move(100, settings));
    assert(!motor.testMove(1, settings));
    assert(!motor.service());
    assert(AccelStepper::moveCalls == 0 && AccelStepper::runCalls == 0);
}
