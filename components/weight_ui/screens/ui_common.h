/**
 * @file ui_common.h
 * Shared helpers for the screens.
 *
 * The layout of every screen comes from the LVGL editor project
 * (lvgl_ui_project at the repo root). The files in this folder only fill in the
 * live values and implement the event callbacks named in the editor. They find
 * widgets by the `name` set there, so a renamed or deleted widget is skipped
 * and logged instead of crashing.
 */
#pragma once

#include <stdbool.h>
#include <stddef.h>
#include "lvgl.h"
#include "lvgl_ui_project.h"

/* Text from translations.xml in the current language */
#define TR(tag) lv_tr(#tag)

/* Switch the language of all screens. Does not save it. 0 = English, 1 = Japanese */
void ui_set_language(int lang);

/* Create a screen of the editor project and load it. The screen is deleted when
 * the next one is loaded, the same as for the screen changes made in the editor.
 * Call it on the LVGL task or with the display lock held. */
void ui_go(lv_obj_t *(*create)(void));

/* Find a widget by its name in the editor. NULL if it does not exist. */
lv_obj_t *ui_find(lv_obj_t *parent, const char *name);
/* Find a widget inside another one, e.g. the value_lbl of a card */
lv_obj_t *ui_find_in(lv_obj_t *parent, const char *name, const char *child);

/* These skip NULL widgets and do not redraw when nothing changed */
void ui_text(lv_obj_t *label, const char *text);
void ui_textf(lv_obj_t *label, const char *fmt, ...) __attribute__((format(printf, 2, 3)));
void ui_text_color(lv_obj_t *obj, lv_color_t color);
void ui_bg_color(lv_obj_t *obj, lv_color_t color);
void ui_hidden(lv_obj_t *obj, bool hidden);
void ui_subject(lv_subject_t *subject, int32_t value);

/* Text of a text field, "" if the field does not exist */
const char *ui_ta_get(lv_obj_t *ta);
void ui_ta_set(lv_obj_t *ta, const char *text);
void ui_ta_placeholder(lv_obj_t *ta, const char *text);

/* Run cb every period_ms until the screen is deleted. lv_timer_get_user_data() is the screen. */
void ui_screen_timer(lv_obj_t *screen, lv_timer_cb_t cb, uint32_t period_ms);

/* Copy text and cut it only between characters, never inside a Japanese one */
void ui_utf8_copy(char *dst, const char *src, size_t size);
/* Remove the last character */
void ui_utf8_backspace(char *text);

/* Show the signal strength of the current WiFi network on all WiFi icons */
void ui_update_wifi_level(void);
/* 0 (very weak) to 3 (strong) */
int ui_wifi_level(int rssi);

/* Short message at the top of the screen */
void ui_toast(const char *msg, lv_color_t bg);

/* Full screen "please wait". Safe to call from any task. */
void ui_loading_show(const char *msg);
void ui_loading_set_text(const char *msg);
void ui_loading_hide(void);

/* Model shown by the next model edit screen */
void screen_model_edit_set_id(const char *id); /* NULL = new model */
