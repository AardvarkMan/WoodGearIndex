#include "Settings.h"
#include <Preferences.h>
bool SettingsStore::load(Settings& s) {
    Preferences p;
    if (!p.begin("gear-index", true)) { needsSave_ = true; return false; }
    Settings v;
    v.stepsPerDegree = p.getDouble("stepsDeg", 0);
    v.backlash = p.getDouble("backlash", 0);
    v.increment = p.getDouble("increment", 1);
    v.speed = p.getDouble("speed", 400);
    v.acceleration = p.getDouble("accel", 200);
    v.divisions = p.getUInt("divisions", 32);
    v.invert = p.getBool("invert", false);
    v.degrees = p.getBool("degrees", false);
    v.calibrated = p.getBool("calibrated", false);
    p.end();
    if (!v.valid()) { s = Settings{}; needsSave_ = true; return false; }
    s = v;
    return true;
}

bool SettingsStore::save(const Settings& s) {
    if (!s.valid()) { needsSave_ = true; return false; }
    Preferences p;
    if (!p.begin("gear-index", false)) { needsSave_ = true; return false; }
    bool ok = p.putBool("calibrated", false) &&
        p.putDouble("stepsDeg", s.stepsPerDegree) &&
        p.putDouble("backlash", s.backlash) &&
        p.putDouble("increment", s.increment) &&
        p.putDouble("speed", s.speed) &&
        p.putDouble("accel", s.acceleration) &&
        p.putUInt("divisions", s.divisions) &&
        p.putBool("invert", s.invert) &&
        p.putBool("degrees", s.degrees) &&
        p.putBool("calibrated", s.calibrated);
    p.end();
    needsSave_ = !ok;
    return ok;
}
