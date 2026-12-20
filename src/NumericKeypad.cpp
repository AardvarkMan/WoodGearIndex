#include "NumericKeypad.h"
#include <math.h>
#include <stdlib.h>
#include <stdio.h>
#include <errno.h>
#include <string.h>

namespace {
lv_obj_t* dialog;
lv_obj_t* input;
lv_obj_t* error;
NumericKeypad::Callback done;
void* argument;
double lower, upper;
bool integers;
const char* keysDecimal[] = {"7", "8", "9", LV_SYMBOL_BACKSPACE, "\n",
                             "4", "5", "6", "C", "\n",
                             "1", "2", "3", ".", "\n",
                             "Cancel", "0", "OK", ""};
const char* keysInteger[] = {"7", "8", "9", LV_SYMBOL_BACKSPACE, "\n",
                             "4", "5", "6", "C", "\n",
                             "1", "2", "3", " ", "\n",
                             "Cancel", "0", "OK", ""};
}
void NumericKeypad::open(const char* title, double value, bool integer, double minimum,
                         double maximum, Callback callback, void* context) {
    integers = integer; lower = minimum; upper = maximum; done = callback; argument = context;
    dialog = lv_obj_create(lv_screen_active());
    lv_obj_set_size(dialog, 320, 240);
    lv_obj_center(dialog);
    lv_obj_set_style_pad_all(dialog, 4, 0);
    lv_obj_set_style_bg_color(dialog, lv_color_hex(0x171b22), 0);
    lv_obj_t* label = lv_label_create(dialog);
    lv_label_set_text(label, title);
    lv_obj_set_pos(label, 4, 0);
    input = lv_textarea_create(dialog);
    lv_obj_set_size(input, 180, 34);
    lv_obj_set_pos(input, 125, 0);
    lv_textarea_set_one_line(input, true);
    char text[32]; snprintf(text, sizeof(text), integer ? "%.0f" : "%.8g", value);
    lv_textarea_set_text(input, text);
    error = lv_label_create(dialog);
    lv_obj_set_pos(error, 4, 38);
    lv_obj_set_style_text_color(error, lv_color_hex(0xff7777), 0);
    lv_label_set_text(error, "");
    lv_obj_t* matrix = lv_buttonmatrix_create(dialog);
    lv_buttonmatrix_set_map(matrix, integer ? keysInteger : keysDecimal);
    lv_obj_set_pos(matrix, 0, 55);
    lv_obj_set_size(matrix, 308, 171);
    lv_obj_add_event_cb(matrix, event, LV_EVENT_VALUE_CHANGED, nullptr);
}
void NumericKeypad::event(lv_event_t* e) {
    lv_obj_t* matrix = static_cast<lv_obj_t*>(lv_event_get_target(e));
    const char* key = lv_buttonmatrix_get_button_text(matrix, lv_buttonmatrix_get_selected_button(matrix));
    if (!key) return;
    if (!strcmp(key, " ")) return;
    if (!strcmp(key, "Cancel")) { lv_obj_delete(dialog); return; }
    if (!strcmp(key, "C")) { lv_textarea_set_text(input, ""); return; }
    if (!strcmp(key, LV_SYMBOL_BACKSPACE)) { lv_textarea_delete_char(input); return; }
    if (strcmp(key, "OK")) {
        if (strlen(lv_textarea_get_text(input)) < 20) lv_textarea_add_text(input, key);
        return;
    }
    const char* text = lv_textarea_get_text(input);
    char* end = nullptr; errno = 0;
    double value = strtod(text, &end);
    if (!*text || !end || *end || errno == ERANGE || !isfinite(value) ||
        value < lower || value > upper || (integers && floor(value) != value)) {
        lv_label_set_text(error, "Enter a valid value in range");
        return;
    }
    lv_obj_delete(dialog);
    done(value, argument);
}
