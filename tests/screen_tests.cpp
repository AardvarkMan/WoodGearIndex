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
static void forceClick(const char* label) {
    auto* text = findLabel(&mock_screen, label);
    assert(text && text->parent && text->parent->callback);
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
    auto* stop = findLabel(&mock_screen, "STOP")->parent;
    assert(!stop->disabled && !stop->has_bg_color);
    mock_timer.callback(&mock_timer);
    assert(shown("Ready"));
    click("FORWARD");
    assert(motor.moving() && AccelStepper::lastTarget == 113 && shown("Moving"));
    assert(!stop->disabled && stop->has_bg_color && stop->bg_color == 0xb72d38);
    assert(stop->has_pressed_bg_color && stop->pressed_bg_color == 0x8e222c);
    mock_timer.callback(&mock_timer);
    assert(shown("Moving."));
    mock_timer.callback(&mock_timer);
    assert(shown("Moving.."));
    assert(motor.service());
    screen.completed();
    assert(shown("Ready") && gear.angle() == 11.25 && !stop->has_bg_color && !stop->has_pressed_bg_color);
    mock_timer.callback(&mock_timer);
    assert(shown("Ready"));
    click("BACK");
    assert(motor.service());
    screen.completed();
    assert(gear.angle() == 0 && motor.logicalPosition() == 0);

    s.backlash = 2;
    click("FORWARD");
    auto* zero = findLabel(&mock_screen, "ZERO");
    assert(zero && zero->parent->disabled);
    forceClick("ZERO");
    assert(gear.angle() == 0 && motor.moving());
    assert(motor.service());
    screen.completed();
    assert(gear.angle() == 11.25 && gear.index() == 1);
    int callsBeforeZero = AccelStepper::moveCalls;
    int runsBeforeZero = AccelStepper::runCalls;
    click("ZERO");
    assert(gear.angle() == 0 && gear.index() == 0 && motor.logicalPosition() == 0);
    assert(shown("Index: 0  Rel: 0.0000 deg"));
    assert(AccelStepper::moveCalls == callsBeforeZero && AccelStepper::runCalls == runsBeforeZero);
    click("BACK");
    assert(AccelStepper::lastTarget == -133);
    assert(motor.service());
    screen.completed();
    click("FORWARD");
    assert(motor.service());
    screen.completed();
    assert(gear.angle() == 0 && motor.logicalPosition() == 0);
    click("Settings");
    click("Direction: normal");
    click("Save");
    assert(s.invert && gear.angle() == 0 && motor.logicalPosition() == 0 && shown("Ready"));
    click("FORWARD");
    assert(motor.service());
    screen.completed();
    click("Settings");
    click("Test +");
    auto* testStop = findLabel(&mock_screen, "STOP")->parent;
    assert(testStop != stop && !testStop->disabled && testStop->has_bg_color && testStop->bg_color == 0xb72d38);
    assert(testStop->has_pressed_bg_color && testStop->pressed_bg_color == 0x8e222c);
    mock_timer.callback(&mock_timer);
    assert(shown("Testing 50 pulses."));
    assert(motor.service());
    screen.completed();
    assert(gear.angle() == 0 && motor.logicalPosition() == 0 &&
           !testStop->has_bg_color && !testStop->has_pressed_bg_color);
    mock_timer.callback(&mock_timer);
    assert(shown("Test done; rel position reset"));
    click("Cancel");
    assert(shown("Ready"));

    click("Settings");
    click("Test +");
    testStop = findLabel(&mock_screen, "STOP")->parent;
    assert(!testStop->disabled && testStop->has_bg_color);
    click("STOP");
    assert(shown("Stopped; rel position reset") && !motor.moving() && !testStop->has_bg_color);
    int calls = AccelStepper::moveCalls;
    assert(!motor.service() && AccelStepper::moveCalls == calls);
    click("Test +");
    assert(AccelStepper::moveCalls == calls + 1 && motor.moving());
    click("STOP");
    click("Cancel");
    assert(shown("Ready") && gear.angle() == 0 && motor.logicalPosition() == 0);
    click("BACK");
    assert(motor.moving());
    calls = AccelStepper::moveCalls;
    click("STOP");
    assert(shown("Ready") && !motor.moving() && !stop->has_bg_color && !stop->has_pressed_bg_color);
    assert(!motor.service() && AccelStepper::moveCalls == calls);

    s.degrees = true;
    s.increment = 0.125;
    screen.update();
    click("FORWARD");
    assert(motor.service());
    screen.completed();
    assert(gear.angle() == 0.125);
    callsBeforeZero = AccelStepper::moveCalls;
    click("ZERO");
    assert(gear.angle() == 0 && gear.index() == 0 && shown("Rel: 0.0000 deg"));
    assert(AccelStepper::moveCalls == callsBeforeZero && s.increment == 0.125);
    s.degrees = false;
    s.calibrated = false;
    screen.update();
    assert(shown("Not calibrated"));
    click("FORWARD");
    assert(!motor.moving() && shown("Not calibrated"));
    click("STOP");
    click("FORWARD");
    assert(!motor.moving() && shown("Not calibrated"));
    s.divisions = 0;
    screen.update();
    assert(shown("Invalid settings"));
    click("STOP");
    click("FORWARD");
    assert(shown("Invalid settings") && !motor.moving());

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
    zero = findLabel(&mock_screen, "ZERO");
    assert(zero && zero->parent->disabled);
    forceClick("ZERO");
    assert(shown("Target limit"));
    double previousAngle = gear.angle();
    click("STOP");
    assert(shown("Ready") && gear.angle() == previousAngle);
    click("FORWARD");
    assert(shown("Target limit") && !motor.moving());
    click("STOP");
    click("ZERO");
    click("FORWARD");
    click("STOP");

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
    previousAngle = gear.angle();
    click("STOP");
    assert(shown("Ready") && gear.angle() == previousAngle);
    click("FORWARD");
    assert(shown("Motion limit") && !motor.moving());
    click("STOP");
    click("ZERO");

    Preferences::fail = true;
    click("Mode");
    assert(shown("Save failed"));
    calls = AccelStepper::moveCalls;
    click("STOP");
    assert(shown("Save required"));
    click("FORWARD");
    assert(!motor.moving() && AccelStepper::moveCalls == calls);
    click("Settings");
    click("Test +");
    assert(shown("Save settings first") && AccelStepper::moveCalls == calls);
    click("Save");
    assert(shown("Save failed; save required"));
    click("STOP");
    assert(shown("Save settings first"));
    click("Cancel");
    assert(shown("Save required"));
    Preferences::fail = false;
    click("Settings");
    click("Save");
    assert(shown("Ready"));
    assert(AccelStepper::moveCalls == calls);
    click("Settings");
    Preferences::fail = true;
    click("Save");
    assert(shown("Save failed; save required"));
    click("STOP");
    assert(shown("Save settings first"));
    click("Cancel");
    assert(shown("Save required"));
    click("FORWARD");
    assert(AccelStepper::moveCalls == calls);
    Preferences::fail = false;
    click("Settings");
    click("Save");
    assert(shown("Ready"));
    Settings loadAttempt;
    Preferences::fail = true;
    assert(!store.load(loadAttempt));
    screen.update();
    assert(shown("Save required"));
    click("STOP");
    click("FORWARD");
    assert(AccelStepper::moveCalls == calls);
    Preferences::fail = false;
    click("Settings");
    click("Save");
    assert(shown("Ready"));
}
