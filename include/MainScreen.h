#pragma once
#include "Settings.h"
#include "GearIndexer.h"
#include "MotionController.h"
#include <lvgl.h>

class MainScreen {
public:
    void begin(Settings& settings, SettingsStore& store, GearIndexer& indexer, MotionController& motion);
    void update(bool testStopped = false);
    void completed();
private:
    static void action(lv_event_t* event);
    static void edited(double value, void* context);
    void refresh();
    void save();
    Settings* settings_;
    SettingsStore* store_;
    GearIndexer* indexer_;
    MotionController* motion_;
    lv_obj_t* status_;
    lv_obj_t* value_;
    lv_obj_t* position_;
    lv_obj_t* increment_;
    lv_obj_t* controls_[7];
    double pendingAngle_ = 0;
    enum class Fault { None, Stopped, SaveFailed, TargetLimit, MotionLimit };
    Fault fault_ = Fault::None;
};
