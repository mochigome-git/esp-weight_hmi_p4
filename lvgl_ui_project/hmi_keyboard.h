/**
 * @file hmi_keyboard.h
 *
 * C code behind components/hmi/hmi_keyboard.xml
 */

#ifndef HMI_KEYBOARD_H
#define HMI_KEYBOARD_H

#ifdef __cplusplus
extern "C" {
#endif

#ifdef LV_LVGL_H_INCLUDE_SIMPLE
    #include "lvgl.h"
#else
    #include "lvgl/lvgl.h"
#endif

/* English keyboard: removes LVGL's Arabic key */
void hmi_keyboard_on_event(lv_event_t * e);

/* 12-key Japanese keyboard */
void hmi_kana_on_key(lv_event_t * e);

/* QWERTY Japanese keyboard. User data "katakana" gives katakana. */
void hmi_romaji_on_key(lv_event_t * e);

/* The text field that belongs to a Japanese keyboard */
lv_obj_t * hmi_keyboard_find_textarea(lv_obj_t * kb);

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*HMI_KEYBOARD_H*/
