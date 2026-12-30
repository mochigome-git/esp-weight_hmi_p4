/**
 * @file lvgl_ui_project_gen.h
 */

#ifndef LVGL_PRO_LVGL_UI_PROJECT_GEN_H
#define LVGL_PRO_LVGL_UI_PROJECT_GEN_H

#ifndef UI_SUBJECT_STRING_LENGTH
#define UI_SUBJECT_STRING_LENGTH 256
#endif

#ifdef __cplusplus
extern "C" {
#endif

/*********************
 *      INCLUDES
 *********************/

#ifdef LV_LVGL_H_INCLUDE_SIMPLE
    #include "lvgl.h"
#else
    #include "lvgl/lvgl.h"
#endif

#if defined(LV_USE_XML) && LV_USE_XML
    #include "lv_xml/lv_xml.h"
#endif



/* Prototypes for target functions, needed by responsive const definitions */

void lvgl_ui_project_set_target(uint32_t target);
uint32_t lvgl_ui_project_get_target(void);
bool lvgl_ui_project_check_target(uint32_t target);

/*********************
 *      DEFINES
 *********************/

#define LVGL_UI_PROJECT_TARGET_UNDEFINED  (0 << 1)
#define LVGL_UI_PROJECT_TARGET_TARGET1    (1 << 1)
#define LVGL_UI_PROJECT_TARGET_ALL        0x0FFFFFFF

/* By default compile for all targets, allowing to switch to any targets at runtime */
#ifndef LVGL_UI_PROJECT_COMPILE_TARGET
#define LVGL_UI_PROJECT_COMPILE_TARGET LVGL_UI_PROJECT_TARGET_ALL
#endif

#define LVGL_UI_PROJECT_CHECK_COMPILE_TARGET(target) (LVGL_UI_PROJECT_COMPILE_TARGET & (target) ? 1 : 0)

/**
 * Smallest spacing/padding unit
 */
#define SPACE_XS (2)
/**
 * Small spacing/padding unit
 */
#define SPACE_SM (4)
/**
 * Default spacing/padding unit
 */
#define SPACE_MD (8)
/**
 * Large spacing/padding unit
 */
#define SPACE_LG (16)
/**
 * Extra-large spacing/padding unit
 */
#define SPACE_XL (32)
/**
 * Default corner radius
 */
#define RADIUS_DEFAULT (12)
/**
 * Default border width
 */
#define BORDER_WIDTH (1)
/**
 * Default icon size
 */
#define ICON_SIZE (20)
/**
 * Large icon size (number pad)
 */
#define ICON_SIZE_LG (32)
/**
 * Used to dim down contant
 */
#define OPA_MUTED ((255 * 35 / 100))
/**
 * Light theme screen background
 */
#define COLOR_LIGHT_BG (lv_color_hex(0xEEF1F6))
/**
 * Light theme panel/card background
 */
#define COLOR_LIGHT_PANEL (lv_color_hex(0xFFFFFF))
/**
 * Light theme primary text
 */
#define COLOR_LIGHT_TEXT (lv_color_hex(0x1B1F27))
/**
 * Dark theme screen background
 */
#define COLOR_DARK_BG (lv_color_hex(0x1A1A1A))
/**
 * Dark theme panel/card background
 */
#define COLOR_DARK_PANEL (lv_color_hex(0x2C2C2C))
/**
 * Dark theme primary text
 */
#define COLOR_DARK_TEXT (lv_color_hex(0xFFFFFF))
/**
 * Dark theme control keys of the keyboard
 */
#define COLOR_DARK_KEY (lv_color_hex(0x454545))
/**
 * Accent / active control color
 */
#define COLOR_ACCENT (lv_color_hex(0x4A90E2))
/**
 * Text/icon drawn on top of the accent color
 */
#define COLOR_ACCENT_TEXT (lv_color_hex(0xFFFFFF))
/**
 * Destructive / warning color
 */
#define COLOR_DANGER (lv_color_hex(0xE5484D))
/**
 * Neutral track behind sliders/arcs/bars
 */
#define COLOR_TRACK (lv_color_hex(0x9AA3B2))
/**
 * Neutral button
 */
#define HMI_COLOR_PANEL_ALT (lv_color_hex(0x333333))
/**
 * Captions
 */
#define HMI_COLOR_TEXT_MUTED (lv_color_hex(0x9A9A9A))
/**
 * Inactive text
 */
#define HMI_COLOR_TEXT_DIM (lv_color_hex(0x666666))
/**
 * PASS green
 */
#define HMI_COLOR_PASS (lv_color_hex(0x2A8A4A))
/**
 * Green button
 */
#define HMI_COLOR_PASS_DARK (lv_color_hex(0x1E6F3E))
/**
 * HIGH red
 */
#define HMI_COLOR_HIGH (lv_color_hex(0xB03030))
/**
 * Red button
 */
#define HMI_COLOR_HIGH_DARK (lv_color_hex(0x7A2020))
/**
 * LOW amber
 */
#define HMI_COLOR_LOW (lv_color_hex(0xB8860B))
/**
 * Amber button
 */
#define HMI_COLOR_LOW_DARK (lv_color_hex(0x8A6408))
/**
 * Default padding
 */
#define HMI_PAD (12)
/**
 * Small padding / gap
 */
#define HMI_PAD_S (6)
#define HMI_POPUP_NONE (0)
#define HMI_POPUP_UNIT (1)
#define HMI_POPUP_DECIMAL (2)
#define HMI_POPUP_STABILITY (3)
#define HMI_POPUP_AUDIO (4)
#define HMI_POPUP_DEVICE (5)
#define HMI_POPUP_TENANT (6)
#define HMI_POPUP_LOT (7)
#define HMI_POPUP_IP (8)
#define HMI_POPUP_DISCONNECT (9)
#define HMI_POPUP_NAME (10)


#ifndef LV_XML_EVAL_STRING_BUF_SIZE
    #define LV_XML_EVAL_STRING_BUF_SIZE 256
#endif

/**
 * Animation path of a style transition with a `bezier(…)` easing. The control
 * points come from the transition descriptor's `user_data`, as a transition
 * descriptor cannot store animation parameters itself.
 */
static inline int32_t lvgl_ui_project_style_transition_bezier_path_helper(const lv_anim_t * a)
{
    const lv_anim_bezier3_para_t * para = (const lv_anim_bezier3_para_t *)lv_anim_get_user_data(a);
    if(para == NULL) return lv_anim_path_linear(a);

    lv_anim_t a_tmp = *a;
    lv_anim_set_bezier3_param(&a_tmp, para->x1, para->y1, para->x2, para->y2);
    return lv_anim_path_custom_bezier3(&a_tmp);
}

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 * GLOBAL VARIABLES
 **********************/

/*-------------------
 * Permanent screens
 *------------------*/

extern lv_obj_t * screen_components;

/*----------------
 * Global styles
 *----------------*/

extern lv_style_t style_screen_light;
extern lv_style_t style_screen_dark;
extern lv_style_t style_panel_light;
extern lv_style_t style_panel_dark;
extern lv_style_t style_text_accent;
extern lv_style_t style_text_muted;
extern lv_style_t style_scrollbar;
extern lv_style_t hmi_style_screen;
extern lv_style_t hmi_style_card;
extern lv_style_t hmi_style_area;
extern lv_style_t hmi_style_clear;
extern lv_style_t hmi_style_caption;
extern lv_style_t hmi_style_key;
extern lv_style_t hmi_style_key_control;
extern lv_style_t hmi_style_key_pressed;
extern lv_style_t hmi_style_input_active;
extern lv_style_t hmi_style_cursor_off;

/*----------------
 * Fonts
 *----------------*/

/* Targets: any */
extern lv_font_t * font_body_symbols;
extern lv_font_t * font_body;
extern lv_font_t * font_h5;
extern lv_font_t * font_h4;
extern lv_font_t * font_h3;
extern lv_font_t * font_h2;
extern lv_font_t * font_h1;
extern lv_font_t * hmi_font_14;
extern lv_font_t * hmi_font_16;
extern lv_font_t * hmi_font_18;
extern lv_font_t * hmi_font_28;
extern lv_font_t * hmi_font_32;
extern lv_font_t * hmi_font_weight;


/*----------------
 * Images
 *----------------*/

/* Targets: any */
extern const void * icon_arrow_down;
extern const void * icon_arrow_left;
extern const void * icon_arrow_right;
extern const void * icon_arrow_up;
extern const void * icon_battery;
extern const void * icon_battery_full;
extern const void * icon_bell;
extern const void * icon_bluetooth;
extern const void * icon_calendar;
extern const void * icon_camera;
extern const void * icon_check;
extern const void * icon_chevron_down;
extern const void * icon_chevron_left;
extern const void * icon_chevron_right;
extern const void * icon_chevron_up;
extern const void * icon_clock;
extern const void * icon_close;
extern const void * icon_download;
extern const void * icon_edit;
extern const void * icon_heart;
extern const void * icon_home;
extern const void * icon_info;
extern const void * icon_lock;
extern const void * icon_mail;
extern const void * icon_menu;
extern const void * icon_minus;
extern const void * icon_moon;
extern const void * icon_pause;
extern const void * icon_play;
extern const void * icon_plus;
extern const void * icon_power;
extern const void * icon_refresh;
extern const void * icon_search;
extern const void * icon_settings;
extern const void * icon_signal;
extern const void * icon_star;
extern const void * icon_sun;
extern const void * icon_trash;
extern const void * icon_unlock;
extern const void * icon_upload;
extern const void * icon_user;
extern const void * icon_volume;
extern const void * icon_wifi;
extern const void * icon_wifi_high;
extern const void * icon_wifi_low;
extern const void * icon_wifi_zero;
extern const void * icon_backspace;

/*----------------
 * Subjects
 *----------------*/

extern lv_subject_t * subject_theme_dark;
extern lv_subject_t * subject_brightness;
extern lv_subject_t * subject_show_keyboard;
extern lv_subject_t * subject_hmi_popup;
extern lv_subject_t * subject_hmi_field;
extern lv_subject_t * subject_hmi_layout;
extern lv_subject_t * subject_hmi_katakana;
extern lv_subject_t * subject_hmi_unit;
extern lv_subject_t * subject_hmi_decimal;
extern lv_subject_t * subject_hmi_stability;
extern lv_subject_t * subject_hmi_volume;
extern lv_subject_t * subject_hmi_muted;
extern lv_subject_t * subject_hmi_wifi_level;
extern lv_subject_t * subject_hmi_model;
extern lv_subject_t * subject_hmi_tls;
extern lv_subject_t * subject_hmi_ip_static;

/**********************
 * GLOBAL PROTOTYPES
 **********************/

/*----------------
 * Event Callbacks
 *----------------*/

void hmi_keyboard_on_event(lv_event_t * e);
void hmi_settings_on_volume_changed(lv_event_t * e);
void hmi_settings_on_volume_released(lv_event_t * e);
void hmi_settings_on_mute(lv_event_t * e);
void hmi_settings_on_unmute(lv_event_t * e);
void hmi_settings_on_audio_done(lv_event_t * e);
void hmi_settings_on_decimal_option(lv_event_t * e);
void hmi_settings_on_device_cancel(lv_event_t * e);
void hmi_settings_on_device_save(lv_event_t * e);
void hmi_wifi_on_disconnect_confirm(lv_event_t * e);
void hmi_wifi_on_ip_mode(lv_event_t * e);
void hmi_wifi_on_ip_cancel(lv_event_t * e);
void hmi_wifi_on_ip_save(lv_event_t * e);
void hmi_kana_on_key(lv_event_t * e);
void hmi_romaji_on_key(lv_event_t * e);
void hmi_main_on_lot_confirm(lv_event_t * e);
void hmi_model_edit_on_name_cancel(lv_event_t * e);
void hmi_model_edit_on_name_save(lv_event_t * e);
void hmi_settings_on_stability_option(lv_event_t * e);
void hmi_settings_on_tenant_cancel(lv_event_t * e);
void hmi_settings_on_tenant_save(lv_event_t * e);
void hmi_settings_on_unit_option(lv_event_t * e);
void hmi_main_on_model_picked(lv_event_t * e);
void hmi_main_on_runstop_btn(lv_event_t * e);
void hmi_main_on_newlot_btn(lv_event_t * e);
void hmi_main_on_alert_dismiss(lv_event_t * e);
void hmi_main_on_screen_load(lv_event_t * e);
void hmi_model_edit_on_field_click(lv_event_t * e);
void hmi_model_edit_on_delete(lv_event_t * e);
void hmi_model_edit_on_numpad_btn(lv_event_t * e);
void hmi_model_edit_on_screen_load(lv_event_t * e);
void hmi_models_on_new(lv_event_t * e);
void hmi_models_on_row_click(lv_event_t * e);
void hmi_models_on_screen_load(lv_event_t * e);
void hmi_mqtt_on_connect(lv_event_t * e);
void hmi_mqtt_on_port_value_changed(lv_event_t * e);
void hmi_mqtt_on_tls_changed(lv_event_t * e);
void hmi_mqtt_on_screen_load(lv_event_t * e);
void hmi_settings_on_unit_card(lv_event_t * e);
void hmi_settings_on_decimal_card(lv_event_t * e);
void hmi_settings_on_stability_card(lv_event_t * e);
void hmi_settings_on_audio_card(lv_event_t * e);
void hmi_settings_on_device_card(lv_event_t * e);
void hmi_settings_on_tenant_card(lv_event_t * e);
void hmi_settings_on_lang_en(lv_event_t * e);
void hmi_settings_on_lang_ja(lv_event_t * e);
void hmi_settings_on_screen_load(lv_event_t * e);
void hmi_settings_on_screen_unload(lv_event_t * e);
void hmi_wifi_on_rescan(lv_event_t * e);
void hmi_wifi_on_ssid_picked(lv_event_t * e);
void hmi_wifi_on_ip_settings_open(lv_event_t * e);
void hmi_wifi_on_cur_btn(lv_event_t * e);
void hmi_wifi_on_connect(lv_event_t * e);
void hmi_wifi_on_screen_load(lv_event_t * e);
void hmi_wifi_on_screen_unload(lv_event_t * e);

/*----------------
 * Easing Callbacks
 *----------------*/

/**
 * Initialize the component library
 */

void lvgl_ui_project_init_gen(const char * asset_path);

/**********************
 *      MACROS
 **********************/

/**********************
 *   POST INCLUDES
 **********************/

/*Include all the widgets, components and screens of this library*/
#include "components/controls/arc/arc_gen.h"
#include "components/controls/bar/bar_gen.h"
#include "components/controls/button/button_gen.h"
#include "components/controls/checkbox/checkbox_gen.h"
#include "components/controls/dropdown/dropdown_gen.h"
#include "components/controls/keyboard/keyboard_gen.h"
#include "components/controls/slider/slider_gen.h"
#include "components/controls/switch/switch_gen.h"
#include "components/controls/text_box/text_box_gen.h"
#include "components/controls/text_input/text_input_gen.h"
#include "components/hmi/hmi_audio_popup_gen.h"
#include "components/hmi/hmi_decimal_popup_gen.h"
#include "components/hmi/hmi_device_popup_gen.h"
#include "components/hmi/hmi_disconnect_popup_gen.h"
#include "components/hmi/hmi_edit_field_gen.h"
#include "components/hmi/hmi_field_gen.h"
#include "components/hmi/hmi_ip_popup_gen.h"
#include "components/hmi/hmi_keyboard_gen.h"
#include "components/hmi/hmi_lot_popup_gen.h"
#include "components/hmi/hmi_model_row_gen.h"
#include "components/hmi/hmi_name_popup_gen.h"
#include "components/hmi/hmi_overlay_gen.h"
#include "components/hmi/hmi_setting_card_gen.h"
#include "components/hmi/hmi_stability_popup_gen.h"
#include "components/hmi/hmi_tenant_popup_gen.h"
#include "components/hmi/hmi_topbar_gen.h"
#include "components/hmi/hmi_unit_popup_gen.h"
#include "components/hmi/hmi_wifi_icon_gen.h"
#include "components/hmi/hmi_wifi_row_gen.h"
#include "components/images/image/image_gen.h"
#include "components/images/monoicon/monoicon_gen.h"
#include "components/layout/base_box/base_box_gen.h"
#include "components/layout/column/column_gen.h"
#include "components/layout/container/container_gen.h"
#include "components/layout/panel/panel_gen.h"
#include "components/layout/row/row_gen.h"
#include "components/list/list_item/list_item_gen.h"
#include "components/list/list_section/list_section_gen.h"
#include "components/list/list_separator/list_separator_gen.h"
#include "components/list/list/list_gen.h"
#include "components/typography/h1/h1_gen.h"
#include "components/typography/h2/h2_gen.h"
#include "components/typography/h3/h3_gen.h"
#include "components/typography/h4/h4_gen.h"
#include "components/typography/h5/h5_gen.h"
#include "components/typography/text/text_gen.h"
#include "screens/hmi_main_gen.h"
#include "screens/hmi_model_edit_gen.h"
#include "screens/hmi_models_gen.h"
#include "screens/hmi_mqtt_gen.h"
#include "screens/hmi_settings_gen.h"
#include "screens/hmi_wifi_gen.h"
#include "screens/screen_components_gen.h"

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LVGL_PRO_LVGL_UI_PROJECT_GEN_H*/