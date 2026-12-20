#include "MotionController.h"
#include <assert.h>

int main() {
    Settings s;
    s.stepsPerDegree = 10;
    s.backlash = 2;
    s.calibrated = true;
    MotionController motor;
    motor.begin(s);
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
    motor.zero();
    s.calibrated = false;
    assert(!motor.move(100, s));
    assert(motor.testMove(1, s));
    assert(AccelStepper::lastTarget == 50);
    motor.stop();
    assert(!motor.moving());
}
