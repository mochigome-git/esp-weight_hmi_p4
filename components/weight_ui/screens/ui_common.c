/**
 * @file ui_common.c
 * Shared helpers for the screens, see ui_common.h
 */
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include "ui_common.h"
#include "esp_log.h"
#include "weight_wifi.h"
#include "bsp/esp32_p4_wifi6_touch_lcd_x.h"

static const char *TAG = "ui";

/* ------------------------------------------------------------------ language */

void ui_set_language(int lang)
{
    lv_translation_set_language(lang == 1 ? "jp" : "en");
}

/* ------------------------------------------------------------------- screens */

static void delete_unloaded_cb(lv_event_t *e)
{
    lv_obj_delete_async(lv_event_get_target_obj(e));
}

void ui_go(lv_obj_t *(*create)(void))
{
    lv_obj_t *scr = create();
    if (!scr)
    {
        ESP_LOGE(TAG, "screen could not be created");
        return;
    }
    lv_obj_add_event_cb(scr, delete_unloaded_cb, LV_EVENT_SCREEN_UNLOADED, NULL);
    lv_screen_load(scr);
}

static void delete_timer_cb(lv_event_t *e)
{
    lv_timer_delete(lv_event_get_user_data(e));
}

void ui_screen_timer(lv_obj_t *screen, lv_timer_cb_t cb, uint32_t period_ms)
{
    lv_timer_t *t = lv_timer_create(cb, period_ms, screen);
    if (t)
        lv_obj_add_event_cb(screen, delete_timer_cb, LV_EVENT_DELETE, t);
}

/* ------------------------------------------------------------------- widgets */

lv_obj_t *ui_find(lv_obj_t *parent, const char *name)
{
    lv_obj_t *obj = parent ? lv_obj_find_by_name(parent, name) : NULL;
    if (parent && !obj)
        ESP_LOGW(TAG, "widget '%s' is not in the exported screen", name);
    return obj;
}

lv_obj_t *ui_find_in(lv_obj_t *parent, const char *name, const char *child)
{
    return ui_find(ui_find(parent, name), child);
}

void ui_text(lv_obj_t *label, const char *text)
{
    if (!label || !text)
        return;
    const char *cur = lv_label_get_text(label);
    if (cur && strcmp(cur, text) == 0)
        return;
    lv_label_set_text(label, text);
}

void ui_textf(lv_obj_t *label, const char *fmt, ...)
{
    char buf[192];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(buf, sizeof(buf), fmt, ap);
    va_end(ap);
    ui_text(label, buf);
}

void ui_text_color(lv_obj_t *obj, lv_color_t color)
{
    if (obj && !lv_color_eq(lv_obj_get_style_text_color(obj, 0), color))
        lv_obj_set_style_text_color(obj, color, 0);
}

void ui_bg_color(lv_obj_t *obj, lv_color_t color)
{
    lv_style_value_t v;
    if (!obj)
        return;
    if (lv_obj_get_local_style_prop(obj, LV_STYLE_BG_COLOR, &v, 0) == LV_STYLE_RES_FOUND &&
        lv_color_eq(v.color, color))
        return;
    lv_obj_set_style_bg_color(obj, color, 0);
}

void ui_hidden(lv_obj_t *obj, bool hidden)
{
    if (obj && lv_obj_is_hidden(obj) != hidden)
        lv_obj_set_hidden(obj, hidden);
}

void ui_subject(lv_subject_t *subject, int32_t value)
{
    if (lv_subject_get_int(subject) != value)
        lv_subject_set_int(subject, value);
}

const char *ui_ta_get(lv_obj_t *ta)
{
    const char *t = ta ? lv_textarea_get_text(ta) : NULL;
    return t ? t : "";
}

void ui_ta_set(lv_obj_t *ta, const char *text)
{
    if (ta)
        lv_textarea_set_text(ta, text ? text : "");
}

void ui_ta_placeholder(lv_obj_t *ta, const char *text)
{
    if (ta)
        lv_textarea_set_placeholder_text(ta, text);
}

/* ---------------------------------------------------------------------- text */

void ui_utf8_copy(char *dst, const char *src, size_t size)
{
    if (size == 0)
        return;
    size_t len = src ? strlen(src) : 0;
    if (len >= size)
    {
        len = size - 1;
        while (len > 0 && ((unsigned char)src[len] & 0xC0) == 0x80)
            len--; /* src[len] continues a character, so step back to its start */
    }
    memcpy(dst, src ? src : "", len);
    dst[len] = '\0';
}

void ui_utf8_backspace(char *text)
{
    size_t len = strlen(text);
    if (len == 0)
        return;
    do
    {
        len--;
    } while (len > 0 && ((unsigned char)text[len] & 0xC0) == 0x80);
    text[len] = '\0';
}

/* --------------------------------------------------------------------- toast */

void ui_toast(const char *msg, lv_color_t bg)
{
    lv_obj_t *toast = lv_obj_create(lv_layer_top());
    lv_obj_set_size(toast, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
    lv_obj_set_style_bg_color(toast, bg, 0);
    lv_obj_set_style_border_width(toast, 0, 0);
    lv_obj_set_style_radius(toast, RADIUS_DEFAULT, 0);
    lv_obj_set_style_pad_hor(toast, 28, 0);
    lv_obj_set_style_pad_ver(toast, 16, 0);
    lv_obj_set_scrollable(toast, false);
    lv_obj_set_clickable(toast, false);
    lv_obj_align(toast, LV_ALIGN_TOP_MID, 0, 60);

    lv_obj_t *l = lv_label_create(toast);
    lv_obj_set_style_text_color(l, COLOR_DARK_TEXT, 0);
    lv_obj_set_style_text_font(l, hmi_font_18, 0);
    lv_label_set_text(l, msg);

    lv_obj_delete_delayed(toast, 2500);
}

/* ------------------------------------------------------------------- loading */

static lv_obj_t *s_overlay;
static lv_obj_t *s_loading_lbl;

void ui_loading_show(const char *msg)
{
    bsp_display_lock(portMAX_DELAY);
    if (!s_overlay)
    {
        s_overlay = lv_obj_create(lv_layer_top());
        lv_obj_remove_style_all(s_overlay);
        lv_obj_set_size(s_overlay, LV_PCT(100), LV_PCT(100));
        lv_obj_set_style_bg_color(s_overlay, lv_color_black(), 0);
        lv_obj_set_style_bg_opa(s_overlay, LV_OPA_70, 0);
        lv_obj_set_scrollable(s_overlay, false);
        lv_obj_set_clickable(s_overlay, true); /* block touches behind it */

        lv_obj_t *card = lv_obj_create(s_overlay);
        lv_obj_set_size(card, 420, 200);
        lv_obj_center(card);
        lv_obj_set_style_bg_color(card, COLOR_DARK_PANEL, 0);
        lv_obj_set_style_border_width(card, 0, 0);
        lv_obj_set_style_radius(card, RADIUS_DEFAULT, 0);
        lv_obj_set_scrollable(card, false);

        lv_obj_t *spinner = lv_spinner_create(card);
        lv_obj_set_size(spinner, 60, 60);
        lv_obj_align(spinner, LV_ALIGN_TOP_MID, 0, 10);

        s_loading_lbl = lv_label_create(card);
        lv_obj_set_style_text_color(s_loading_lbl, COLOR_DARK_TEXT, 0);
        lv_obj_set_style_text_font(s_loading_lbl, hmi_font_18, 0);
        lv_obj_set_style_text_align(s_loading_lbl, LV_TEXT_ALIGN_CENTER, 0);
        lv_obj_set_width(s_loading_lbl, 380);
        lv_obj_align(s_loading_lbl, LV_ALIGN_BOTTOM_MID, 0, -10);
    }
    lv_label_set_text(s_loading_lbl, msg ? msg : "");
    lv_obj_set_hidden(s_overlay, false);
    bsp_display_unlock();
}

void ui_loading_set_text(const char *msg)
{
    bsp_display_lock(portMAX_DELAY);
    ui_text(s_loading_lbl, msg);
    bsp_display_unlock();
}

void ui_loading_hide(void)
{
    bsp_display_lock(portMAX_DELAY);
    ui_hidden(s_overlay, true);
    bsp_display_unlock();
}

/* ---------------------------------------------------------------------- wifi */

int ui_wifi_level(int rssi)
{
    return rssi >= -55 ? 3 : rssi >= -66 ? 2 : rssi >= -78 ? 1 : 0;
}

void ui_update_wifi_level(void)
{
    weight_wifi_info_t wi;
    weight_wifi_get_info(&wi);
    ui_subject(subject_hmi_wifi_level, wi.state == WEIGHT_WIFI_CONNECTED ? ui_wifi_level(wi.rssi) : 0);
}
