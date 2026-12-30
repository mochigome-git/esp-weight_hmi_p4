/**
 * @file hmi_kana_keyboard.c
 *
 * Typing for components/hmi/hmi_hiragana_keyboard.xml and hmi_katakana_keyboard.xml.
 * The preview uses this file after a build (Ctrl+B). The firmware can use it unchanged.
 */

#ifdef LV_LVGL_H_INCLUDE_SIMPLE
    #include "lvgl.h"
#else
    #include "lvgl/lvgl.h"
#endif

#include <string.h>

void hmi_kana_on_key(lv_event_t * e);

/* First text field in obj or below it, so no object names are needed */
static lv_obj_t * find_textarea(lv_obj_t * obj)
{
    if(lv_obj_check_type(obj, &lv_textarea_class)) return obj;

    uint32_t count = lv_obj_get_child_count(obj);
    for(uint32_t i = 0; i < count; i++) {
        lv_obj_t * found = find_textarea(lv_obj_get_child(obj, (int32_t)i));
        if(found) return found;
    }
    return NULL;
}

void hmi_kana_on_key(lv_event_t * e)
{
    lv_obj_t * kb = lv_event_get_current_target(e);
    uint32_t id = lv_buttonmatrix_get_selected_button(kb);
    if(id == LV_BUTTONMATRIX_BUTTON_NONE) return;

    const char * key = lv_buttonmatrix_get_button_text(kb, id);
    lv_obj_t * ta = find_textarea(lv_obj_get_parent(kb));
    if(key == NULL || ta == NULL) return;

    if(strcmp(key, LV_SYMBOL_OK) == 0) lv_obj_send_event(kb, LV_EVENT_READY, NULL);
    else if(strcmp(key, LV_SYMBOL_KEYBOARD) == 0) lv_obj_send_event(kb, LV_EVENT_CANCEL, NULL);
    else if(strcmp(key, LV_SYMBOL_LEFT) == 0) lv_textarea_cursor_left(ta);
    else if(strcmp(key, LV_SYMBOL_RIGHT) == 0) lv_textarea_cursor_right(ta);
    else if(strcmp(key, LV_SYMBOL_BACKSPACE) == 0) lv_textarea_delete_char(ta);
    else lv_textarea_add_text(ta, key);
}
