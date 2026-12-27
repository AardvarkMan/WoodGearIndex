#include <Arduino.h>
#include <lvgl.h>
#include "DisplayTouch.h"
#include "Settings.h"
#include "GearIndexer.h"
#include "MotionController.h"
#include "MainScreen.h"

Settings settings;
SettingsStore store;
GearIndexer indexer;
MotionController motion;
MainScreen mainScreen;

void setup() {
    Serial.begin(115200);
    Serial.println("Gear Indexer starting");
    if (!store.load(settings)) Serial.println("Settings unavailable/invalid: safe defaults");
    Serial.printf("Calibration: %s, steps/degree %.6f\n", settings.calibrated ? "valid" : "invalid", settings.stepsPerDegree);
    motion.begin(settings);
    initDisplayTouch();
    mainScreen.begin(settings, store, indexer, motion);
}
void loop() {
    if (motion.service()) mainScreen.completed();
    static uint32_t lastUi = 0;
    uint32_t now = millis();
    if (now - lastUi >= 5) {
        lastUi = now;
        lv_timer_handler();
    }
}
