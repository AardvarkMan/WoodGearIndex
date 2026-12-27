#include "MainScreen.h"
#include "BoardPins.h"
#include "NumericKeypad.h"
#include "CalibrationScreen.h"
#include <Arduino.h>
#include <math.h>

namespace {
MainScreen* screen;
lv_obj_t* button(lv_obj_t* parent, const char* text, int x, int y, int w, int h,
                 lv_event_cb_t callback, int id) {
    lv_obj_t* b = lv_button_create(parent);
    lv_obj_set_pos(b, x, y);
    lv_obj_set_size(b, w, h);
    lv_obj_add_event_cb(b, callback, LV_EVENT_CLICKED, reinterpret_cast<void*>(id));
    lv_obj_t* label = lv_label_create(b);
    lv_label_set_text(label, text);
    lv_obj_center(label);
    return b;
}
void settingsClosed(void* p) { static_cast<MainScreen*>(p)->update(); }
}
void MainScreen::begin(Settings& s, SettingsStore& store, GearIndexer& i, MotionController& m) {
    screen = this; settings_ = &s; store_ = &store; indexer_ = &i; motion_ = &m;
    lv_obj_t* root = lv_screen_active();
    lv_obj_set_style_bg_color(root, lv_color_hex(0x10151e), 0);
    lv_obj_set_style_text_color(root, lv_color_hex(0xe8effa), 0);
    lv_obj_t* title = lv_label_create(root);
    lv_label_set_text(title, "Gear Indexer");
    lv_obj_set_style_text_font(title, &lv_font_montserrat_20, 0);
    lv_obj_set_pos(title, 8, 4);
    status_ = lv_label_create(root); lv_obj_set_pos(status_, 180, 8);
    controls_[0] = button(root, "Mode", 5, 33, 75, 38, action, 0);
    controls_[1] = button(root, "Edit", 85, 33, 60, 38, action, 1);
    value_ = lv_label_create(root); lv_obj_set_pos(value_, 155, 43);
    position_ = lv_label_create(root); lv_obj_set_pos(position_, 8, 79);
    increment_ = lv_label_create(root); lv_obj_set_pos(increment_, 8, 102);
    controls_[2] = button(root, "BACK", 5, 128, 150, 51, action, 2);
    controls_[3] = button(root, "FORWARD", 165, 128, 150, 51, action, 3);
    controls_[4] = button(root, "ZERO", 5, 187, 95, 44, action, 7);
    controls_[5] = button(root, "Settings", 106, 187, 104, 44, action, 5);
    stop_ = button(root, "STOP", 216, 187, 99, 44, action, 6);
    if (!lv_timer_create(animationTick, 300, this))
        Serial.println("FAULT: moving animation unavailable");
    refresh();
}
void MainScreen::save() {
    if (!store_->save(*settings_)) { fault_ = Fault::SaveFailed; Serial.println("FAULT: settings save failed"); }
}
void MainScreen::action(lv_event_t* e) {
    int id = static_cast<int>(reinterpret_cast<intptr_t>(lv_event_get_user_data(e)));
    MainScreen& s = *screen;
    if (id == 6) {
        if (s.motion_->moving()) {
            s.motion_->stop(); s.motion_->resetRelative(); s.indexer_->resetRelative();
            Serial.println("Software stop; relative position reset (not homed)");
        }
        if (s.fault_ != Fault::None) Serial.println("Fault acknowledged by STOP");
        s.fault_ = Fault::None;
    } else if (s.motion_->moving()) return;
    else if (s.fault_ != Fault::None) {
        Serial.println("Action rejected: inspect fault and press STOP");
        return;
    }
    else if (id == 0) { s.settings_->degrees = !s.settings_->degrees; s.indexer_->rebase(); s.save(); }
    else if (id == 1) {
        const Settings& st = *s.settings_;
        NumericKeypad::open(st.degrees ? "Degrees" : "Divisions", st.degrees ? st.increment : st.divisions,
                            !st.degrees, st.degrees ? 0.000001 : 1,
                            st.degrees ? 360 : 1000000, edited, &s);
    } else if (id == 2 || id == 3) {
        if (s.store_->requiresSave() || !BOARD_WIRING_VERIFIED ||
                          s.indexer_->readiness(*s.settings_) != GearIndexer::Readiness::Ready) {
            Serial.println("Move rejected: check storage, wiring, calibration or settings");
            s.refresh();
            return;
        }
        int32_t target;
        if (!s.indexer_->target(*s.settings_, id == 2 ? -1 : 1, target, s.pendingAngle_)) {
            s.fault_ = Fault::TargetLimit;
            Serial.println("FAULT: target exceeds numerical limits");
        } else if (!s.motion_->move(target, *s.settings_)) {
            s.fault_ = Fault::MotionLimit;
            Serial.println("FAULT: motion target or distance exceeds limits");
        }
    } else if (id == 5) {
        CalibrationScreen::open(*s.settings_, *s.store_, *s.indexer_, *s.motion_, settingsClosed, &s);
    } else if (id == 7) {
        s.motion_->setRelativeOrigin(); s.indexer_->resetRelative();
        Serial.println("Relative origin reset (not homed)");
    }
    s.refresh();
}
void MainScreen::edited(double value, void* context) {
    MainScreen& s = *static_cast<MainScreen*>(context);
    if (s.settings_->degrees) s.settings_->increment = value;
    else s.settings_->divisions = static_cast<uint32_t>(value);
    s.indexer_->rebase();
    s.save(); s.refresh();
}
void MainScreen::completed() {
    if (!SettingsScreen::motionComplete()) indexer_->complete(pendingAngle_);
    refresh();
}
void MainScreen::update() { refresh(); }
void MainScreen::animationTick(lv_timer_t* timer) {
    auto& s = *static_cast<MainScreen*>(lv_timer_get_user_data(timer));
    if (!s.motion_->moving()) { s.animationPhase_ = 0; return; }
    s.animationPhase_ = (s.animationPhase_ + 1) % 4;
    static const char* const frames[] = {"Moving", "Moving.", "Moving..", "Moving..."};
    lv_label_set_text(s.status_, frames[s.animationPhase_]);
    SettingsScreen::animate(s.animationPhase_);
}
void MainScreen::refresh() {
    const Settings& s = *settings_;
    if (!motion_->moving()) animationPhase_ = 0;
    GearIndexer::Readiness readiness = indexer_->readiness(s);
    const char* faultStatus = fault_ == Fault::SaveFailed ? "Save failed" :
        fault_ == Fault::TargetLimit ? "Target limit" :
        fault_ == Fault::MotionLimit ? "Motion limit" : "";
    const char* status = motion_->moving() ? "Moving" :
        fault_ != Fault::None ? faultStatus : !BOARD_WIRING_VERIFIED ? "Wiring locked" :
        store_->requiresSave() ? "Save required" :
        readiness == GearIndexer::Readiness::InvalidSettings ? "Invalid settings" :
        readiness == GearIndexer::Readiness::NotCalibrated ? "Not calibrated" : "Ready";
    lv_label_set_text(status_, status);
    char text[100];
    snprintf(text, sizeof(text), s.degrees ? "Deg: %.6g" : "Divisions: %.0f",
             s.degrees ? s.increment : static_cast<double>(s.divisions));
    lv_label_set_text(value_, text);
    double normalized = fmod(indexer_->angle(), 360.0);
    if (normalized < 0) normalized += 360;
    long long index = s.divisions ? indexer_->index() % s.divisions : 0;
    if (index < 0) index += s.divisions;
    if (s.degrees) snprintf(text, sizeof(text), "Rel: %.4f deg", normalized);
    else snprintf(text, sizeof(text), "Index: %lld  Rel: %.4f deg", index, normalized);
    lv_label_set_text(position_, text);
    snprintf(text, sizeof(text), "Increment: %.6g deg",
             s.degrees ? s.increment : s.divisions ? 360.0 / s.divisions : 0.0);
    lv_label_set_text(increment_, text);
    if (motion_->moving()) {
        lv_obj_set_style_bg_color(stop_, lv_color_hex(0xb72d38), 0);
        lv_obj_set_style_bg_color(stop_, lv_color_hex(0x8e222c), LV_STATE_PRESSED);
    } else {
        lv_obj_remove_local_style_prop(stop_, LV_STYLE_BG_COLOR, 0);
        lv_obj_remove_local_style_prop(stop_, LV_STYLE_BG_COLOR, LV_STATE_PRESSED);
    }
    for (int i = 0; i < 6; ++i) {
        bool disabled = motion_->moving() || fault_ != Fault::None;
        if (disabled) lv_obj_add_state(controls_[i], LV_STATE_DISABLED);
        else lv_obj_remove_state(controls_[i], LV_STATE_DISABLED);
    }
}
