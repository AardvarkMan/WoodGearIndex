#include "DisplayTouch.h"
#include "BoardPins.h"
#include <Arduino.h>
#include <SPI.h>
#include <TFT_eSPI.h>
#include <XPT2046_Touchscreen.h>
#include <lvgl.h>

namespace {
TFT_eSPI tft;
SPIClass touchSpi(VSPI);
XPT2046_Touchscreen touch(BoardPins::TouchCs, BoardPins::TouchIrq);
uint16_t pixels[320 * 20];
uint32_t tick() { return static_cast<uint32_t>(millis()); }

void flush(lv_display_t* display, const lv_area_t* area, uint8_t* data) {
    // LVGL produces native RGB565; TFT_eSPI swaps its bytes for SPI.
    // With LV_DRAW_BUF_STRIDE_ALIGN=1 each partial-render row is tightly packed.
    tft.startWrite();
    tft.setAddrWindow(area->x1, area->y1, area->x2 - area->x1 + 1, area->y2 - area->y1 + 1);
    tft.pushColors(reinterpret_cast<uint16_t*>(data),
                   (area->x2 - area->x1 + 1) * (area->y2 - area->y1 + 1), true);
    tft.endWrite();
    lv_display_flush_ready(display);
}
void readTouch(lv_indev_t*, lv_indev_data_t* data) {
    if (!touch.touched()) { data->state = LV_INDEV_STATE_RELEASED; return; }
    TS_Point p = touch.getPoint();
    // Typical CYD rotation-1 ranges. Verify and adjust for the physical panel.
    data->point.x = constrain(map(p.x, 200, 3700, 0, 319), 0, 319);
    data->point.y = constrain(map(p.y, 240, 3800, 0, 239), 0, 239);
    data->state = LV_INDEV_STATE_PRESSED;
}
}
#ifdef DISPLAY_DIAGNOSTIC
void drawNativeDisplayDiagnostic() {
    tft.fillScreen(TFT_BLACK);
    tft.setTextColor(TFT_WHITE, TFT_BLACK);
    tft.setTextSize(2);
    tft.drawString("TFT DIRECT", 4, 4);
    tft.drawString("TL", 4, 28);
    tft.drawRightString("TR", 315, 28, 2);
    tft.drawString("BL", 4, 208);
    tft.drawRightString("BR", 315, 208, 2);
    tft.fillRect(10, 65, 95, 95, TFT_RED);
    tft.fillRect(112, 65, 95, 95, TFT_GREEN);
    tft.fillRect(214, 65, 95, 95, TFT_BLUE);
}
#endif
void initDisplayTouch() {
    tft.init();
    tft.setRotation(1);
    pinMode(BoardPins::Backlight, OUTPUT);
    digitalWrite(BoardPins::Backlight, HIGH);
    touchSpi.begin(BoardPins::TouchClock, BoardPins::TouchMiso, BoardPins::TouchMosi, BoardPins::TouchCs);
    touch.begin(touchSpi);
    touch.setRotation(1);
    lv_init();
    lv_tick_set_cb(tick);
    lv_display_t* display = lv_display_create(320, 240);
    lv_display_set_color_format(display, LV_COLOR_FORMAT_RGB565);
    lv_theme_t* theme = lv_theme_default_init(display, lv_palette_main(LV_PALETTE_BLUE),
                                              lv_palette_main(LV_PALETTE_ORANGE), true,
                                              &lv_font_montserrat_14);
    lv_display_set_theme(display, theme);
    lv_display_set_flush_cb(display, flush);
    lv_display_set_buffers(display, pixels, nullptr, sizeof(pixels), LV_DISPLAY_RENDER_MODE_PARTIAL);
    lv_indev_t* input = lv_indev_create();
    lv_indev_set_type(input, LV_INDEV_TYPE_POINTER);
    lv_indev_set_read_cb(input, readTouch);
    Serial.println("Display and touch initialized");
}
