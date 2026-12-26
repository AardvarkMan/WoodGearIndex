#include "MotionController.h"
#include "BoardPins.h"
#include "GearIndexer.h"
#include <Arduino.h>
#include <cassert>

MotionController motor;

int main() {
    assert(outputCount == 0 && writeCount == 0);
    Settings settings;
    settings.stepsPerDegree = 10;
    settings.calibrated = true;
    motor.begin(settings);
#if BOARD_WIRING_VERIFIED
    assert(pinEventCount == 4 && highWriteCount == 0);
    assert(!pinEvents[0].mode && pinEvents[0].pin == BoardPins::Step && pinEvents[0].value == LOW);
    assert(pinEvents[1].mode && pinEvents[1].pin == BoardPins::Step && pinEvents[1].value == OUTPUT);
    assert(!pinEvents[2].mode && pinEvents[2].pin == BoardPins::Dir && pinEvents[2].value == LOW);
    assert(pinEvents[3].mode && pinEvents[3].pin == BoardPins::Dir && pinEvents[3].value == OUTPUT);
    assert(!motor.service() && highWriteCount == 0);
    assert(motor.move(4, settings));
    assert(highWriteCount == 0);
    bool complete = false;
    for (int i = 0; i < 10 && !complete; ++i) {
        mockMicros += 1000000;
        complete = motor.service();
    }
    assert(complete && motor.logicalPosition() == 4);
    int stepHighs = 0;
    for (int i = 0; i < pinEventCount; ++i) {
        if (!pinEvents[i].mode && pinEvents[i].pin == BoardPins::Step && pinEvents[i].value == HIGH) ++stepHighs;
    }
    assert(stepHighs == 4);

    motor.resetRelative();
    settings.stepsPerDegree = 0.001;
    GearIndexer indexer;
    int32_t target;
    double angle;
    assert(indexer.target(settings, 1, target, angle));
    assert(target == 0);
    int eventsBefore = pinEventCount;
    assert(motor.move(target, settings));
    assert(motor.service());
    indexer.complete(angle);
    assert(indexer.angle() == 11.25 && pinEventCount == eventsBefore);
#else
    assert(pinEventCount == 0 && outputCount == 0 && writeCount == 0);
    assert(!motor.move(4, settings));
    assert(!motor.testMove(1, settings));
    assert(!motor.service());
    assert(pinEventCount == 0);
#endif
}
