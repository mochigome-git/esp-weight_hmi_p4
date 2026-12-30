/**
 * @file hmi_keyboard.c
 *
 * Shared code of the keyboards. The preview uses it after a build (Ctrl+B),
 * the firmware uses it unchanged.
 */

#include "hmi_keyboard.h"

#define K(w)    (LV_BUTTONMATRIX_CTRL_POPOVER | (w))                                    /* Letter */
#define G(w)    (LV_BUTTONMATRIX_CTRL_CHECKED | (w))                                    /* Gray key */
#define C(w)    (LV_BUTTONMATRIX_CTRL_NO_REPEAT | LV_BUTTONMATRIX_CTRL_CLICK_TRIG | G(w))   /* Control key */

/* LVGL's own key maps without the Arabic key. The Editor's LVGL has that key turned on. */
static const char * const MAP_LOWER[] = {
    "1#", "q", "w", "e", "r", "t", "y", "u", "i", "o", "p", LV_SYMBOL_BACKSPACE, "\n",
    "ABC", "a", "s", "d", "f", "g", "h", "j", "k", "l", LV_SYMBOL_NEW_LINE, "\n",
    "_", "-", "z", "x", "c", "v", "b", "n", "m", ".", ",", ":", "\n",
    LV_SYMBOL_KEYBOARD, LV_SYMBOL_LEFT, " ", LV_SYMBOL_RIGHT, LV_SYMBOL_OK, ""
};

static const char * const MAP_UPPER[] = {
    "1#", "Q", "W", "E", "R", "T", "Y", "U", "I", "O", "P", LV_SYMBOL_BACKSPACE, "\n",
    "abc", "A", "S", "D", "F", "G", "H", "J", "K", "L", LV_SYMBOL_NEW_LINE, "\n",
    "_", "-", "Z", "X", "C", "V", "B", "N", "M", ".", ",", ":", "\n",
    LV_SYMBOL_KEYBOARD, LV_SYMBOL_LEFT, " ", LV_SYMBOL_RIGHT, LV_SYMBOL_OK, ""
};

static const lv_buttonmatrix_ctrl_t CTRL_TEXT[] = {
    C(5), K(4), K(4), K(4), K(4), K(4), K(4), K(4), K(4), K(4), K(4), G(7),
    C(6), K(3), K(3), K(3), K(3), K(3), K(3), K(3), K(3), K(3), G(7),
    G(K(1)), G(K(1)), K(1), K(1), K(1), K(1), K(1), K(1), K(1), G(K(1)), G(K(1)), G(K(1)),
    C(2), G(2), 6, G(2), C(2)
};

static const char * const MAP_SPECIAL[] = {
    "1", "2", "3", "4", "5", "6", "7", "8", "9", "0", LV_SYMBOL_BACKSPACE, "\n",
    "abc", "+", "&", "/", "*", "=", "%", "!", "?", "#", "<", ">", "\n",
    "\\", "@", "$", "(", ")", "{", "}", "[", "]", ";", "\"", "'", "\n",
    LV_SYMBOL_KEYBOARD, LV_SYMBOL_LEFT, " ", LV_SYMBOL_RIGHT, LV_SYMBOL_OK, ""
};

static const lv_buttonmatrix_ctrl_t CTRL_SPECIAL[] = {
    K(1), K(1), K(1), K(1), K(1), K(1), K(1), K(1), K(1), K(1), G(2),
    C(2), K(1), K(1), K(1), K(1), K(1), K(1), K(1), K(1), K(1), K(1), K(1),
    K(1), K(1), K(1), K(1), K(1), K(1), K(1), K(1), K(1), K(1), K(1), K(1),
    C(2), G(2), 6, G(2), C(2)
};

void hmi_keyboard_on_event(lv_event_t * e)
{
    if(lv_event_get_code(e) != LV_EVENT_SIZE_CHANGED) return;

    lv_obj_t * kb = lv_event_get_current_target(e);

    /* keyboard.xml covers the Arabic key for previews that run without this code.
     * Here the key is gone and the cover would lie on the arrow key. This event
     * comes during a layout update, so delete the cover after it. */
    lv_obj_t * cover = lv_obj_get_child(kb, 0);
    if(cover && !lv_obj_is_hidden(cover)) {
        lv_obj_set_hidden(cover, true);
        lv_obj_delete_async(cover);
    }

    /* LVGL shares the maps between all keyboards, so setting them once is enough */
    const char * const * map = lv_buttonmatrix_get_map(kb);
    if(map == MAP_LOWER || map == MAP_UPPER || map == MAP_SPECIAL) return;

    lv_keyboard_set_map(kb, LV_KEYBOARD_MODE_TEXT_LOWER, MAP_LOWER, CTRL_TEXT);
    lv_keyboard_set_map(kb, LV_KEYBOARD_MODE_TEXT_UPPER, MAP_UPPER, CTRL_TEXT);
    lv_keyboard_set_map(kb, LV_KEYBOARD_MODE_SPECIAL, MAP_SPECIAL, CTRL_SPECIAL);
}

/* The Japanese keyboards sit next to an English one, which knows the text field.
 * Look at the neighbors, so no object names are needed. */
lv_obj_t * hmi_keyboard_find_textarea(lv_obj_t * kb)
{
    lv_obj_t * parent = lv_obj_get_parent(kb);
    uint32_t count = lv_obj_get_child_count(parent);
    for(uint32_t i = 0; i < count; i++) {
        lv_obj_t * child = lv_obj_get_child(parent, (int32_t)i);
        if(lv_obj_check_type(child, &lv_keyboard_class)) return lv_keyboard_get_textarea(child);
    }
    return NULL;
}
