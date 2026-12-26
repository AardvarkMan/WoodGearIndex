#include "MainScreen.h"
#include "NumericKeypad.h"
#include <Preferences.h>
#include <cassert>
#include <string>

void NumericKeypad::open(const char*, double, bool, double, double, Callback, void*) {}

static lv_obj_t* findLabel(lv_obj_t* obj, const std::string& text) {
    if (obj->text == text) return obj;
    for (auto it = obj->children.rbegin(); it != obj->children.rend(); ++it) {
        if (auto* found = findLabel(*it, text)) return found;
    }
    return nullptr;
}
static void click(const char* label) {
    auto* text = findLabel(&mock_screen, label);
    assert(text && text->parent && text->parent->callback && !text->parent->disabled);
    lv_event_t event{text->parent->user_data};
    text->parent->callback(&event);
}
static bool shown(const char* text) { return findLabel(&mock_screen, text) != nullptr; }

int main() {
    Settings s;
    SettingsStore store;
    GearIndexer gear;
    MotionController motor;
    MainScreen screen;
    s.stepsPerDegree = 10;
    s.calibrated = true;
    motor.begin(s);
    screen.begin(s, store, gear, motor);
    assert(shown("Ready") && AccelStepper::moveCalls == 0);
    click("FORWARD");
    assert(motor.moving() && AccelStepper::lastTarget == 113 && shown("Moving"));
    assert(motor.service());
    screen.completed();
    assert(shown("Ready") && gear.angle() == 11.25);
    click("BACK");
    assert(motor.service());
    screen.completed();
    assert(gear.angle() == 0 && motor.logicalPosition() == 0);

    click("FORWARD");
    assert(motor.service());
    screen.completed();
    click("Settings");
    click("Direction: normal");
    click("Save");
    assert(s.invert && gear.angle() == 0 && motor.logicalPosition() == 0 && shown("Ready"));
    click("FORWARD");
    assert(motor.service());
    screen.completed();
    click("Settings");
    click("Test +");
    assert(motor.service());
    screen.completed();
    assert(gear.angle() == 0 && motor.logicalPosition() == 0);
    click("Cancel");
    assert(shown("Ready"));

    click("Settings");
    click("Test +");
    click("STOP");
    assert(shown("Stopped; exit and ACK"));
    int calls = AccelStepper::moveCalls;
    click("Test +");
    assert(AccelStepper::moveCalls == calls);
    click("Cancel");
    assert(shown("Stopped: ACK"));
    auto* settings = findLabel(&mock_screen, "Settings");
    assert(settings && settings->parent->disabled);
    click("ACK");
    assert(shown("Ready") && gear.angle() == 0 && motor.logicalPosition() == 0);
    click("BACK");
    assert(motor.moving());
    click("STOP");
    assert(shown("Stopped: ACK"));
    click("ACK");
    assert(shown("Ready"));

    s.calibrated = false;
    screen.update();
    assert(shown("Not calibrated"));
    click("FORWARD");
    assert(!motor.moving() && shown("Not calibrated"));
    s.divisions = 0;
    screen.update();
    assert(shown("Invalid settings"));

    s.divisions = 32;
    s.calibrated = true;
    s.degrees = true;
    s.increment = 360;
    s.stepsPerDegree = 1000000;
    screen.update();
    for (int i = 0; i < 5; ++i) {
        click("FORWARD");
        assert(motor.service());
        screen.completed();
    }
    click("FORWARD");
    assert(shown("Target limit") && !motor.moving());
    click("ACK");
    assert(shown("Ready"));

    s.increment = 214;
    s.backlash = 10;
    click("BACK");
    assert(motor.service());
    screen.completed();
    click("FORWARD");
    assert(motor.service());
    screen.completed();
    for (int i = 0; i < 9; ++i) {
        click("FORWARD");
        assert(motor.service());
        screen.completed();
    }
    click("FORWARD");
    assert(shown("Motion limit") && !motor.moving());
    click("ACK");
    assert(shown("Ready"));

    Preferences::fail = true;
    click("Mode");
    assert(shown("Save failed"));
    Preferences::fail = false;
    click("ACK");
    assert(shown("Ready"));
}
