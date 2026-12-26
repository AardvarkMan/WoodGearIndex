#include "Settings.h"
#include <Preferences.h>
#include <assert.h>
#include <limits>

int main() {
    SettingsStore store;
    Settings s;
    s.stepsPerDegree = 123.45;
    s.calibrated = true;
    s.backlash = 0.2;
    s.invert = true;
    assert(store.save(s));
    Settings loaded;
    assert(store.load(loaded));
    assert(loaded.calibrated && loaded.stepsPerDegree == s.stepsPerDegree);
    assert(loaded.backlash == s.backlash && loaded.invert);
    Preferences::data["stepsDeg"] = std::numeric_limits<double>::quiet_NaN();
    assert(!store.load(loaded));
    assert(!loaded.calibrated && loaded.stepsPerDegree == 0);
    assert(store.requiresSave());
    s.increment = 0;
    assert(!store.save(s));
    assert(store.requiresSave());
    s.increment = 1;
    assert(store.save(s));
    assert(!store.requiresSave());
    Preferences::fail = true;
    assert(!store.load(loaded));
    assert(store.requiresSave());
    assert(!store.save(Settings{}));
    assert(store.requiresSave());
    Preferences::fail = false;
    assert(store.save(s));
    assert(!store.requiresSave());
}
