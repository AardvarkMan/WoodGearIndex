#pragma once
#include <algorithm>
#include <string>
#include <vector>

struct lv_event_t { void* user_data; };
using lv_event_cb_t = void (*)(lv_event_t*);
struct lv_obj_t {
    lv_obj_t* parent = nullptr;
    std::vector<lv_obj_t*> children;
    std::string text;
    lv_event_cb_t callback = nullptr;
    void* user_data = nullptr;
    bool disabled = false;
};
inline lv_obj_t mock_screen;
inline int lv_font_montserrat_20;
constexpr int LV_EVENT_CLICKED = 1;
constexpr int LV_STATE_DISABLED = 1;
inline lv_obj_t* lv_screen_active() { return &mock_screen; }
inline lv_obj_t* lv_obj_create(lv_obj_t* parent) {
    auto* obj = new lv_obj_t;
    obj->parent = parent;
    parent->children.push_back(obj);
    return obj;
}
inline lv_obj_t* lv_button_create(lv_obj_t* parent) { return lv_obj_create(parent); }
inline lv_obj_t* lv_label_create(lv_obj_t* parent) { return lv_obj_create(parent); }
inline void lv_obj_delete(lv_obj_t* obj) {
    while (!obj->children.empty()) lv_obj_delete(obj->children.back());
    auto& siblings = obj->parent->children;
    siblings.erase(std::find(siblings.begin(), siblings.end(), obj));
    delete obj;
}
inline void lv_obj_set_pos(lv_obj_t*, int, int) {}
inline void lv_obj_set_size(lv_obj_t*, int, int) {}
inline void lv_obj_center(lv_obj_t*) {}
inline int lv_color_hex(int color) { return color; }
inline void lv_obj_set_style_bg_color(lv_obj_t*, int, int) {}
inline void lv_obj_set_style_text_color(lv_obj_t*, int, int) {}
inline void lv_obj_set_style_text_font(lv_obj_t*, int*, int) {}
inline void lv_obj_set_style_pad_all(lv_obj_t*, int, int) {}
inline void lv_label_set_text(lv_obj_t* obj, const char* text) { obj->text = text; }
inline void lv_obj_add_state(lv_obj_t* obj, int) { obj->disabled = true; }
inline void lv_obj_remove_state(lv_obj_t* obj, int) { obj->disabled = false; }
inline void lv_obj_add_event_cb(lv_obj_t* obj, lv_event_cb_t cb, int, void* data) {
    obj->callback = cb;
    obj->user_data = data;
}
inline void* lv_event_get_user_data(lv_event_t* event) { return event->user_data; }
