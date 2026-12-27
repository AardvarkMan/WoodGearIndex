#include "GearIndexer.h"
#include <assert.h>
#include <cmath>
#include <cstdint>
#include <limits>

static int32_t move(GearIndexer& gear, const Settings& settings, int direction) {
    int32_t target = 0;
    double angle = 0;
    assert(gear.target(settings, direction, target, angle));
    gear.complete(angle);
    return target;
}

int main() {
    Settings s;
    GearIndexer gear;
    int32_t steps;
    double angle;
    assert(gear.readiness(s) == GearIndexer::Readiness::NotCalibrated);
    assert(!gear.target(s, 1, steps, angle));
    assert(!gear.target(s, -1, steps, angle));
    s.stepsPerDegree = 123.456;
    s.calibrated = true;
    assert(s.valid());
    assert(gear.readiness(s) == GearIndexer::Readiness::Ready);
    // A freshly constructed indexer accepts calibrated commands without a zero action.
    assert(move(gear, s, 1) == std::llround(11.25 * s.stepsPerDegree));
    assert(move(gear, s, -1) == 0);
    assert(move(gear, s, -1) == std::llround(-11.25 * s.stepsPerDegree));
    assert(move(gear, s, 1) == 0);
    s.divisions = 127;
    gear.rebase();
    for (int i = 1; i <= 127; ++i) {
        int32_t actual = move(gear, s, 1);
        assert(actual == std::llround(i * 360.0 / 127 * s.stepsPerDegree));
    }
    assert(std::fabs(gear.angle() - 360.0) < 1e-12);
    for (int i = 0; i < 127; ++i) move(gear, s, -1);
    assert(gear.angle() == 0);
    s.degrees = true; s.increment = 0.125;
    gear.rebase();
    assert(move(gear, s, 1) == std::llround(0.125 * s.stepsPerDegree));
    assert(move(gear, s, -1) == 0);
    move(gear, s, 1);
    s.degrees = false; s.divisions = 32;
    gear.rebase();
    assert(gear.angle() == 0.125);
    assert(move(gear, s, 1) == std::llround((0.125 + 11.25) * s.stepsPerDegree));
    assert(move(gear, s, -1) == std::llround(0.125 * s.stepsPerDegree));
    gear.resetRelative();
    assert(gear.angle() == 0);
    assert(gear.readiness(s) == GearIndexer::Readiness::Ready);
    assert(move(gear, s, 1) == std::llround(11.25 * s.stepsPerDegree));
    s.increment = std::numeric_limits<double>::quiet_NaN();
    assert(!s.valid());
    assert(gear.readiness(s) == GearIndexer::Readiness::InvalidSettings);
    s.increment = 1; s.stepsPerDegree = 0;
    assert(!s.valid());
    return 0;
}
