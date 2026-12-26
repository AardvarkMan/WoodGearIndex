#pragma once
#include "Settings.h"
#include "GearIndexer.h"
#include "MotionController.h"
#include <lvgl.h>

class SettingsScreen {
public:
    static void open(Settings& settings, SettingsStore& store, GearIndexer& indexer,
                     MotionController& motion, void (*closed)(void*, bool), void* context);
    static bool motionComplete();
private:
    static void event(lv_event_t* event);
    static void edited(double value, void* context);
    static void refresh();
};
