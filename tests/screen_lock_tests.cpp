#include "MainScreen.h"
#include "NumericKeypad.h"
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
int main() {
    Settings s;
    s.stepsPerDegree = 10;
    s.calibrated = true;
    SettingsStore store;
    GearIndexer gear;
    MotionController motor;
    MainScreen screen;
    motor.begin(s);
    screen.begin(s, store, gear, motor);
    assert(findLabel(&mock_screen, "Wiring locked"));
    click("STOP");
    click("FORWARD");
    assert(findLabel(&mock_screen, "Wiring locked") && !motor.moving());
    click("Settings");
    click("Test +");
    assert(findLabel(&mock_screen, "Test rejected; check wiring lock"));
    assert(AccelStepper::moveCalls == 0);
}
