#pragma once
#include <lvgl.h>

class NumericKeypad {
public:
    using Callback = void (*)(double value, void* context);
    static void open(const char* title, double value, bool integer, double minimum,
                     double maximum, Callback callback, void* context);
private:
    static void event(lv_event_t* event);
};
