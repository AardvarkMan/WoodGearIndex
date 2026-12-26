#include "SettingsScreen.h"
#include "NumericKeypad.h"
#include <Arduino.h>
#include <stdio.h>

namespace {
Settings* live;
Settings draft;
SettingsStore* storage;
GearIndexer* indexer;
MotionController* motion;
void (*closeCallback)(void*);
void* closeContext;
lv_obj_t* panel;
lv_obj_t* labels[5];
lv_obj_t* controls[9];
lv_obj_t* warning;
lv_obj_t* stopControl;
lv_obj_t* addButton(const char* text, int x, int y, int w, int h, int id, lv_event_cb_t callback) {
    lv_obj_t* b = lv_button_create(panel);
    lv_obj_set_pos(b, x, y); lv_obj_set_size(b, w, h);
    lv_obj_add_event_cb(b, callback, LV_EVENT_CLICKED, reinterpret_cast<void*>(id));
    if (id >= 0 && id < 9) controls[id] = b;
    if (id == 9) stopControl = b;
    lv_obj_t* l = lv_label_create(b); lv_label_set_text(l, text); lv_obj_center(l);
    return l;
}
void setMoving(bool moving) {
    for (auto* control : controls) {
        if (moving) lv_obj_add_state(control, LV_STATE_DISABLED);
        else lv_obj_remove_state(control, LV_STATE_DISABLED);
    }
    if (moving) {
        lv_obj_set_style_bg_color(stopControl, lv_color_hex(0xb72d38), 0);
        lv_obj_set_style_bg_color(stopControl, lv_color_hex(0x8e222c), LV_STATE_PRESSED);
    } else {
        lv_obj_remove_local_style_prop(stopControl, LV_STYLE_BG_COLOR, 0);
        lv_obj_remove_local_style_prop(stopControl, LV_STYLE_BG_COLOR, LV_STATE_PRESSED);
    }
}
}
void SettingsScreen::open(Settings& settings, SettingsStore& store, GearIndexer& gear,
                          MotionController& controller, void (*closed)(void*), void* context) {
    live = &settings; draft = settings; storage = &store; indexer = &gear; motion = &controller;
    closeCallback = closed; closeContext = context;
    panel = lv_obj_create(lv_screen_active());
    lv_obj_set_size(panel, 320, 240); lv_obj_center(panel);
    lv_obj_set_style_pad_all(panel, 2, 0);
    lv_obj_set_style_bg_color(panel, lv_color_hex(0x10151e), 0);
    lv_obj_t* title = lv_label_create(panel);
    lv_label_set_text(title, "Calibration / Settings");
    lv_obj_set_pos(title, 4, 0);
    labels[0] = addButton("", 2, 22, 151, 34, 0, event);
    labels[1] = addButton("", 159, 22, 151, 34, 1, event);
    labels[2] = addButton("", 2, 59, 151, 34, 2, event);
    labels[3] = addButton("", 159, 59, 151, 34, 3, event);
    labels[4] = addButton("", 2, 96, 151, 34, 4, event);
    addButton("Test -", 159, 96, 72, 34, 7, event);
    addButton("Test +", 236, 96, 74, 34, 8, event);
    addButton("Cancel", 2, 180, 98, 40, 5, event);
    addButton("Save", 108, 180, 98, 40, 6, event);
    addButton("STOP", 212, 180, 98, 40, 9, event);
    warning = lv_label_create(panel); lv_obj_set_pos(warning, 3, 137);
    lv_label_set_text(warning, "Calibration resets rel position");
    refresh();
}
void SettingsScreen::refresh() {
    char text[40];
    snprintf(text, sizeof(text), "Steps/deg %.5g", draft.stepsPerDegree); lv_label_set_text(labels[0], text);
    snprintf(text, sizeof(text), "Backlash %.4g", draft.backlash); lv_label_set_text(labels[1], text);
    snprintf(text, sizeof(text), "Speed %.0f", draft.speed); lv_label_set_text(labels[2], text);
    snprintf(text, sizeof(text), "Accel %.0f", draft.acceleration); lv_label_set_text(labels[3], text);
    lv_label_set_text(labels[4], draft.invert ? "Direction: invert" : "Direction: normal");
}
void SettingsScreen::event(lv_event_t* e) {
    int id = static_cast<int>(reinterpret_cast<intptr_t>(lv_event_get_user_data(e)));
    if (id == 9) {
        if (motion->moving()) {
            motion->stop();
            motion->resetRelative();
            indexer->resetRelative();
            lv_label_set_text(warning, "Stopped; rel position reset");
            setMoving(false);
        } else lv_label_set_text(warning, storage->requiresSave() ?
                                 "Save settings first" : "Calibration resets rel position");
        return;
    }
    if (motion->moving()) return;
    if (id == 0) NumericKeypad::open("Steps/degree", draft.stepsPerDegree, false, 0.001, 1000000, edited, reinterpret_cast<void*>(0));
    if (id == 1) NumericKeypad::open("Backlash degrees", draft.backlash, false, 0, 10, edited, reinterpret_cast<void*>(1));
    if (id == 2) NumericKeypad::open("Speed steps/s", draft.speed, false, 1, 1000, edited, reinterpret_cast<void*>(2));
    if (id == 3) NumericKeypad::open("Accel steps/s2", draft.acceleration, false, 1, 10000, edited, reinterpret_cast<void*>(3));
    if (id == 4) { draft.invert = !draft.invert; refresh(); }
    if (id == 5) { lv_obj_delete(panel); panel = nullptr; closeCallback(closeContext); }
    if (id == 7 || id == 8) {
        if (storage->requiresSave()) {
            lv_label_set_text(warning, "Save settings first");
            return;
        }
        if (motion->testMove(id == 7 ? -1 : 1, draft)) {
            lv_label_set_text(warning, "Testing 50 pulses");
            setMoving(true);
        } else lv_label_set_text(warning, "Test rejected; check wiring lock");
    }
    if (id == 6) {
        if (motion->moving()) return;
        draft.calibrated = draft.stepsPerDegree >= 0.001;
        if (!draft.valid()) {
            lv_label_set_text(warning, "Invalid values");
            return;
        }
        if (!storage->save(draft)) {
            lv_label_set_text(warning, "Save failed; save required");
            Serial.println("FAULT: settings save failed");
            return;
        }
        bool changed = draft.stepsPerDegree != live->stepsPerDegree ||
                       draft.backlash != live->backlash || draft.invert != live->invert ||
                       draft.calibrated != live->calibrated;
        *live = draft;
        if (changed) { motion->resetRelative(); indexer->resetRelative(); }
        lv_obj_delete(panel); panel = nullptr; closeCallback(closeContext);
        Serial.println("Settings saved");
    }
}
bool SettingsScreen::motionComplete() {
    if (panel) {
        motion->resetRelative();
        indexer->resetRelative();
        lv_label_set_text(warning, "Test done; rel position reset");
        setMoving(false);
        return true;
    }
    return false;
}
void SettingsScreen::animate(unsigned phase) {
    if (!panel || !motion->moving()) return;
    static const char* const frames[] = {
        "Testing 50 pulses", "Testing 50 pulses.", "Testing 50 pulses..", "Testing 50 pulses..."
    };
    lv_label_set_text(warning, frames[phase % 4]);
}
void SettingsScreen::edited(double value, void* context) {
    int id = static_cast<int>(reinterpret_cast<intptr_t>(context));
    if (id == 0) draft.stepsPerDegree = value;
    if (id == 1) draft.backlash = value;
    if (id == 2) draft.speed = value;
    if (id == 3) draft.acceleration = value;
    refresh();
}
