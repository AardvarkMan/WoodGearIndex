#pragma once
#include "Settings.h"
#include "GearIndexer.h"
#include "MotionController.h"
#include <lvgl.h>

class MainScreen {
public:
    void begin(Settings& settings, SettingsStore& store, GearIndexer& indexer, MotionController& motion);
    void update();
    void completed();
private:
    static void action(lv_event_t* event);
    static void edited(double value, void* context);
    static void animationTick(lv_timer_t* timer);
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
    lv_obj_t* stop_;
    lv_obj_t* controls_[6];
    unsigned animationPhase_ = 0;
    double pendingAngle_ = 0;
    enum class Fault { None, SaveFailed, TargetLimit, MotionLimit };
    Fault fault_ = Fault::None;
};
