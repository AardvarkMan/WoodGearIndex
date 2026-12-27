#include <Arduino.h>
#include <lvgl.h>
#include "DisplayTouch.h"
#include "BoardPins.h"

#if BOARD_WIRING_VERIFIED
#error "Display diagnostics require the motion wiring lock to remain enabled"
#endif

namespace {
uint32_t started;
bool lvglPhase = false;
lv_obj_t* indicator;

void label(const char* text, int x, int y) {
    lv_obj_t* object = lv_label_create(lv_screen_active());
    lv_label_set_text(object, text);
    lv_obj_set_pos(object, x, y);
}

void colorBlock(uint32_t color, int x) {
    lv_obj_t* object = lv_obj_create(lv_screen_active());
    lv_obj_remove_style_all(object);
    lv_obj_set_pos(object, x, 65);
    lv_obj_set_size(object, 95, 95);
    lv_obj_set_style_bg_color(object, lv_color_hex(color), 0);
    lv_obj_set_style_bg_opa(object, LV_OPA_COVER, 0);
}

void showLvglPattern() {
    lv_obj_t* screen = lv_screen_active();
    lv_obj_set_style_bg_color(screen, lv_color_hex(0), 0);
    lv_obj_set_style_text_color(screen, lv_color_hex(0xffffff), 0);
    label("LVGL PARTIAL", 4, 4);
    label("TL", 4, 28);
    label("TR", 290, 28);
    label("BL", 4, 208);
    label("BR", 290, 208);
    colorBlock(0xff0000, 10);
    colorBlock(0x00ff00, 112);
    colorBlock(0x0000ff, 214);
    indicator = lv_obj_create(screen);
    lv_obj_remove_style_all(indicator);
    lv_obj_set_pos(indicator, 150, 180);
    lv_obj_set_size(indicator, 20, 20);
    lv_obj_set_style_bg_opa(indicator, LV_OPA_COVER, 0);
}
}

void setup() {
    Serial.begin(115200);
    Serial.println("Display-only diagnostic; motion is disabled");
    initDisplayTouch();
    drawNativeDisplayDiagnostic();
    started = millis();
    Serial.println("TFT direct pattern for 8 seconds, then LVGL pattern");
}

void loop() {
    uint32_t elapsed = millis() - started;
    if (!lvglPhase && elapsed >= 8000) {
        lvglPhase = true;
        showLvglPattern();
        Serial.println("LVGL pattern; square alternates to exercise partial updates");
    }
    if (lvglPhase) {
        static uint32_t lastChange = 0;
        if (elapsed - lastChange >= 1000) {
            lastChange = elapsed;
            lv_obj_set_style_bg_color(indicator,
                lv_color_hex((elapsed / 1000) % 2 ? 0xffffff : 0x555555), 0);
        }
        lv_timer_handler();
    }
}
