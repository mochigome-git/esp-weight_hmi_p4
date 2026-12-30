/**
 * @file hmi_mqtt_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "hmi_mqtt_gen.h"
#include "../lvgl_ui_project.h"

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/***********************
 *  STATIC VARIABLES
 **********************/

/***********************
 *  STATIC PROTOTYPES
 **********************/

static lv_style_t * hmi_mqtt_hmi_style_input_active_ref; /* set in create(), read by a binding callback */
static lv_style_t * hmi_mqtt_hmi_style_cursor_off_ref; /* set in create(), read by a binding callback */
static void hmi_mqtt_host_ta_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void hmi_mqtt_host_ta_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject);
static void hmi_mqtt_set_subject_cb(lv_event_t * e);
static void hmi_mqtt_port_ta_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void hmi_mqtt_port_ta_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject);
static void hmi_mqtt_set_subject_cb_2(lv_event_t * e);
static void hmi_mqtt_user_ta_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void hmi_mqtt_user_ta_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject);
static void hmi_mqtt_set_subject_cb_3(lv_event_t * e);
static void hmi_mqtt_pass_ta_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void hmi_mqtt_pass_ta_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject);
static void hmi_mqtt_set_subject_cb_4(lv_event_t * e);
static void hmi_mqtt_host_keyboard_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void hmi_mqtt_set_subject_cb_5(lv_event_t * e);
static void hmi_mqtt_set_subject_cb_6(lv_event_t * e);
static void hmi_mqtt_port_keyboard_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void hmi_mqtt_set_subject_cb_7(lv_event_t * e);
static void hmi_mqtt_set_subject_cb_8(lv_event_t * e);
static void hmi_mqtt_user_keyboard_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void hmi_mqtt_set_subject_cb_9(lv_event_t * e);
static void hmi_mqtt_set_subject_cb_10(lv_event_t * e);
static void hmi_mqtt_pass_keyboard_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void hmi_mqtt_set_subject_cb_11(lv_event_t * e);
static void hmi_mqtt_set_subject_cb_12(lv_event_t * e);
static void hmi_mqtt_set_subject_cb_13(lv_event_t * e);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * hmi_mqtt_create(void)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if LVGL_UI_PROJECT_CHECK_COMPILE_TARGET(LVGL_UI_PROJECT_TARGET_ALL)
    if (lvgl_ui_project_check_target(LVGL_UI_PROJECT_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(NULL);
        lv_obj_set_name_static(lv_obj_0, "hmi_mqtt_#");
        lv_obj_set_scrollable(lv_obj_0, false);

        lv_obj_add_style(lv_obj_0, &hmi_style_screen, 0);
        lv_obj_t * hmi_topbar_0 = hmi_topbar_create(lv_obj_0, "MQTT Broker", "mqtt_title");
        lv_obj_t * button_0 = button_create(hmi_topbar_0, "back", "settings_back", hmi_font_14, icon_chevron_left, HMI_COLOR_PANEL_ALT, COLOR_ACCENT_TEXT, RADIUS_DEFAULT);
        lv_obj_set_width(button_0, 120);
        lv_obj_set_align(button_0, LV_ALIGN_LEFT_MID);
        lv_obj_set_height(button_0, 40);
        lv_obj_add_screen_create_event(button_0, LV_EVENT_CLICKED, hmi_settings_create, LV_SCREEN_LOAD_ANIM_NONE, 0, 0);

        lv_obj_t * button_1 = button_create(hmi_topbar_0, "Connect", "mqtt_connect", hmi_font_14, icon_check, COLOR_ACCENT, COLOR_ACCENT_TEXT, RADIUS_DEFAULT);
        lv_obj_set_width(button_1, 160);
        lv_obj_set_align(button_1, LV_ALIGN_RIGHT_MID);
        lv_obj_set_height(button_1, 40);
        lv_obj_add_event_cb(button_1, hmi_mqtt_on_connect, LV_EVENT_CLICKED, NULL);

        lv_obj_t * lv_obj_1 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_1, 1256);
        lv_obj_set_height(lv_obj_1, LV_SIZE_CONTENT);
        lv_obj_set_align(lv_obj_1, LV_ALIGN_TOP_MID);
        lv_obj_set_y(lv_obj_1, 72);
        lv_obj_set_flex_flow(lv_obj_1, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_pad_all(lv_obj_1, 16, 0);
        lv_obj_set_style_pad_row(lv_obj_1, 16, 0);
        lv_obj_set_scrollable(lv_obj_1, false);
        lv_obj_add_style(lv_obj_1, &hmi_style_card, 0);
        lv_obj_t * lv_obj_2 = lv_obj_create(lv_obj_1);
        lv_obj_set_width(lv_obj_2, lv_pct(100));
        lv_obj_set_height(lv_obj_2, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_2, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_pad_column(lv_obj_2, 16, 0);
        lv_obj_set_scrollable(lv_obj_2, false);
        lv_obj_add_style(lv_obj_2, &hmi_style_clear, 0);
        lv_obj_t * lv_obj_3 = lv_obj_create(lv_obj_2);
        lv_obj_set_flex_grow(lv_obj_3, 1);
        lv_obj_set_height(lv_obj_3, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_3, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_pad_row(lv_obj_3, 6, 0);
        lv_obj_set_scrollable(lv_obj_3, false);
        lv_obj_add_style(lv_obj_3, &hmi_style_clear, 0);
        lv_obj_t * lv_label_0 = lv_label_create(lv_obj_3);
        lv_label_set_text(lv_label_0, "Broker host");
        lv_label_set_translation_tag(lv_label_0, "mqtt_host");
        lv_obj_add_style(lv_label_0, &hmi_style_caption, 0);

        lv_obj_t * host_ta = text_input_create(lv_obj_3, "broker.example.com", "broker.example.com", false);
        lv_obj_set_name(host_ta, "host_ta");
        lv_obj_set_width(host_ta, lv_pct(100));
        lv_obj_set_style_text_font(host_ta, hmi_font_18, 0);
        lv_obj_add_style(host_ta, &hmi_style_input_active, 0);
        hmi_mqtt_hmi_style_input_active_ref = &hmi_style_input_active;
        lv_subject_add_observer_obj(subject_hmi_field, hmi_mqtt_host_ta_style_enabled_cb, host_ta, NULL);
        lv_obj_add_style(host_ta, &hmi_style_cursor_off, LV_PART_CURSOR | LV_STATE_FOCUSED);
        hmi_mqtt_hmi_style_cursor_off_ref = &hmi_style_cursor_off;
        lv_subject_add_observer_obj(subject_hmi_field, hmi_mqtt_host_ta_style_enabled_cb_2, host_ta, NULL);
        lv_obj_add_event_cb(host_ta, hmi_mqtt_set_subject_cb, LV_EVENT_CLICKED, NULL);

        lv_obj_t * lv_obj_4 = lv_obj_create(lv_obj_2);
        lv_obj_set_width(lv_obj_4, 180);
        lv_obj_set_height(lv_obj_4, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_4, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_pad_row(lv_obj_4, 6, 0);
        lv_obj_set_scrollable(lv_obj_4, false);
        lv_obj_add_style(lv_obj_4, &hmi_style_clear, 0);
        lv_obj_t * lv_label_1 = lv_label_create(lv_obj_4);
        lv_label_set_text(lv_label_1, "Port");
        lv_label_set_translation_tag(lv_label_1, "mqtt_port");
        lv_obj_add_style(lv_label_1, &hmi_style_caption, 0);

        lv_obj_t * port_ta = text_input_create(lv_obj_4, "8883", "8883", false);
        lv_obj_set_name(port_ta, "port_ta");
        lv_textarea_set_max_length(port_ta, 5);
        lv_textarea_set_accepted_chars(port_ta, "0123456789");
        lv_obj_set_width(port_ta, lv_pct(100));
        lv_obj_set_style_text_font(port_ta, hmi_font_18, 0);
        lv_obj_add_style(port_ta, &hmi_style_input_active, 0);
        hmi_mqtt_hmi_style_input_active_ref = &hmi_style_input_active;
        lv_subject_add_observer_obj(subject_hmi_field, hmi_mqtt_port_ta_style_enabled_cb, port_ta, NULL);
        lv_obj_add_style(port_ta, &hmi_style_cursor_off, LV_PART_CURSOR | LV_STATE_FOCUSED);
        hmi_mqtt_hmi_style_cursor_off_ref = &hmi_style_cursor_off;
        lv_subject_add_observer_obj(subject_hmi_field, hmi_mqtt_port_ta_style_enabled_cb_2, port_ta, NULL);
        lv_obj_add_event_cb(port_ta, hmi_mqtt_set_subject_cb_2, LV_EVENT_CLICKED, NULL);
        lv_obj_add_event_cb(port_ta, hmi_mqtt_on_port_value_changed, LV_EVENT_VALUE_CHANGED, NULL);

        lv_obj_t * lv_obj_5 = lv_obj_create(lv_obj_2);
        lv_obj_set_width(lv_obj_5, 80);
        lv_obj_set_height(lv_obj_5, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_5, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_pad_row(lv_obj_5, 6, 0);
        lv_obj_set_scrollable(lv_obj_5, false);
        lv_obj_add_style(lv_obj_5, &hmi_style_clear, 0);
        lv_obj_t * lv_label_2 = lv_label_create(lv_obj_5);
        lv_label_set_text(lv_label_2, "TLS");
        lv_obj_add_style(lv_label_2, &hmi_style_caption, 0);

        lv_obj_t * tls_sw = switch_create(lv_obj_5, subject_hmi_tls, COLOR_ACCENT);
        lv_obj_set_name(tls_sw, "tls_sw");
        lv_obj_set_width(tls_sw, 80);
        lv_obj_set_height(tls_sw, 44);
        lv_obj_add_event_cb(tls_sw, hmi_mqtt_on_tls_changed, LV_EVENT_VALUE_CHANGED, NULL);

        lv_obj_t * lv_obj_6 = lv_obj_create(lv_obj_1);
        lv_obj_set_width(lv_obj_6, lv_pct(100));
        lv_obj_set_height(lv_obj_6, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_6, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_pad_column(lv_obj_6, 16, 0);
        lv_obj_set_scrollable(lv_obj_6, false);
        lv_obj_add_style(lv_obj_6, &hmi_style_clear, 0);
        lv_obj_t * lv_obj_7 = lv_obj_create(lv_obj_6);
        lv_obj_set_flex_grow(lv_obj_7, 1);
        lv_obj_set_height(lv_obj_7, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_7, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_pad_row(lv_obj_7, 6, 0);
        lv_obj_set_scrollable(lv_obj_7, false);
        lv_obj_add_style(lv_obj_7, &hmi_style_clear, 0);
        lv_obj_t * lv_label_3 = lv_label_create(lv_obj_7);
        lv_label_set_text(lv_label_3, "Username");
        lv_label_set_translation_tag(lv_label_3, "mqtt_user");
        lv_obj_add_style(lv_label_3, &hmi_style_caption, 0);

        lv_obj_t * user_ta = text_input_create(lv_obj_7, "user", "(optional)", false);
        lv_obj_set_name(user_ta, "user_ta");
        lv_obj_set_width(user_ta, lv_pct(100));
        lv_obj_set_style_text_font(user_ta, hmi_font_18, 0);
        lv_obj_add_style(user_ta, &hmi_style_input_active, 0);
        hmi_mqtt_hmi_style_input_active_ref = &hmi_style_input_active;
        lv_subject_add_observer_obj(subject_hmi_field, hmi_mqtt_user_ta_style_enabled_cb, user_ta, NULL);
        lv_obj_add_style(user_ta, &hmi_style_cursor_off, LV_PART_CURSOR | LV_STATE_FOCUSED);
        hmi_mqtt_hmi_style_cursor_off_ref = &hmi_style_cursor_off;
        lv_subject_add_observer_obj(subject_hmi_field, hmi_mqtt_user_ta_style_enabled_cb_2, user_ta, NULL);
        lv_obj_add_event_cb(user_ta, hmi_mqtt_set_subject_cb_3, LV_EVENT_CLICKED, NULL);

        lv_obj_t * lv_obj_8 = lv_obj_create(lv_obj_6);
        lv_obj_set_flex_grow(lv_obj_8, 1);
        lv_obj_set_height(lv_obj_8, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_8, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_pad_row(lv_obj_8, 6, 0);
        lv_obj_set_scrollable(lv_obj_8, false);
        lv_obj_add_style(lv_obj_8, &hmi_style_clear, 0);
        lv_obj_t * lv_label_4 = lv_label_create(lv_obj_8);
        lv_label_set_text(lv_label_4, "Password");
        lv_label_set_translation_tag(lv_label_4, "mqtt_pass");
        lv_obj_add_style(lv_label_4, &hmi_style_caption, 0);

        lv_obj_t * pass_ta = text_input_create(lv_obj_8, "password", "(optional)", true);
        lv_obj_set_name(pass_ta, "pass_ta");
        lv_obj_set_width(pass_ta, lv_pct(100));
        lv_obj_set_style_text_font(pass_ta, hmi_font_18, 0);
        lv_obj_add_style(pass_ta, &hmi_style_input_active, 0);
        hmi_mqtt_hmi_style_input_active_ref = &hmi_style_input_active;
        lv_subject_add_observer_obj(subject_hmi_field, hmi_mqtt_pass_ta_style_enabled_cb, pass_ta, NULL);
        lv_obj_add_style(pass_ta, &hmi_style_cursor_off, LV_PART_CURSOR | LV_STATE_FOCUSED);
        hmi_mqtt_hmi_style_cursor_off_ref = &hmi_style_cursor_off;
        lv_subject_add_observer_obj(subject_hmi_field, hmi_mqtt_pass_ta_style_enabled_cb_2, pass_ta, NULL);
        lv_obj_add_event_cb(pass_ta, hmi_mqtt_set_subject_cb_4, LV_EVENT_CLICKED, NULL);

        lv_obj_t * host_keyboard = keyboard_create(lv_obj_0, host_ta, LV_KEYBOARD_MODE_TEXT_LOWER);
        lv_obj_set_name(host_keyboard, "host_keyboard");
        lv_obj_set_height(host_keyboard, 360);
        lv_subject_add_observer_obj(subject_hmi_field, hmi_mqtt_host_keyboard_hidden_binding_cb, host_keyboard, NULL);
        lv_obj_set_style_text_font(host_keyboard, hmi_font_16, 0);
        lv_obj_add_event_cb(host_keyboard, hmi_mqtt_set_subject_cb_5, LV_EVENT_READY, NULL);
        lv_obj_add_event_cb(host_keyboard, hmi_mqtt_on_connect, LV_EVENT_READY, NULL);
        lv_obj_add_event_cb(host_keyboard, hmi_mqtt_set_subject_cb_6, LV_EVENT_CANCEL, NULL);

        lv_obj_t * port_keyboard = keyboard_create(lv_obj_0, port_ta, LV_KEYBOARD_MODE_NUMBER);
        lv_obj_set_name(port_keyboard, "port_keyboard");
        lv_obj_set_width(port_keyboard, 640);
        lv_obj_set_height(port_keyboard, 360);
        lv_subject_add_observer_obj(subject_hmi_field, hmi_mqtt_port_keyboard_hidden_binding_cb, port_keyboard, NULL);
        lv_obj_set_style_text_font(port_keyboard, hmi_font_16, 0);
        lv_obj_add_event_cb(port_keyboard, hmi_mqtt_set_subject_cb_7, LV_EVENT_READY, NULL);
        lv_obj_add_event_cb(port_keyboard, hmi_mqtt_on_connect, LV_EVENT_READY, NULL);
        lv_obj_add_event_cb(port_keyboard, hmi_mqtt_set_subject_cb_8, LV_EVENT_CANCEL, NULL);

        lv_obj_t * user_keyboard = keyboard_create(lv_obj_0, user_ta, LV_KEYBOARD_MODE_TEXT_LOWER);
        lv_obj_set_name(user_keyboard, "user_keyboard");
        lv_obj_set_height(user_keyboard, 360);
        lv_subject_add_observer_obj(subject_hmi_field, hmi_mqtt_user_keyboard_hidden_binding_cb, user_keyboard, NULL);
        lv_obj_set_style_text_font(user_keyboard, hmi_font_16, 0);
        lv_obj_add_event_cb(user_keyboard, hmi_mqtt_set_subject_cb_9, LV_EVENT_READY, NULL);
        lv_obj_add_event_cb(user_keyboard, hmi_mqtt_on_connect, LV_EVENT_READY, NULL);
        lv_obj_add_event_cb(user_keyboard, hmi_mqtt_set_subject_cb_10, LV_EVENT_CANCEL, NULL);

        lv_obj_t * pass_keyboard = keyboard_create(lv_obj_0, pass_ta, LV_KEYBOARD_MODE_TEXT_LOWER);
        lv_obj_set_name(pass_keyboard, "pass_keyboard");
        lv_obj_set_height(pass_keyboard, 360);
        lv_subject_add_observer_obj(subject_hmi_field, hmi_mqtt_pass_keyboard_hidden_binding_cb, pass_keyboard, NULL);
        lv_obj_set_style_text_font(pass_keyboard, hmi_font_16, 0);
        lv_obj_add_event_cb(pass_keyboard, hmi_mqtt_set_subject_cb_11, LV_EVENT_READY, NULL);
        lv_obj_add_event_cb(pass_keyboard, hmi_mqtt_on_connect, LV_EVENT_READY, NULL);
        lv_obj_add_event_cb(pass_keyboard, hmi_mqtt_set_subject_cb_12, LV_EVENT_CANCEL, NULL);

        lv_obj_add_event_cb(lv_obj_0, hmi_mqtt_set_subject_cb_13, LV_EVENT_SCREEN_LOADED, NULL);
        lv_obj_add_event_cb(lv_obj_0, hmi_mqtt_on_screen_load, LV_EVENT_SCREEN_LOADED, NULL);

        the_root = lv_obj_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void hmi_mqtt_host_ta_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, hmi_mqtt_hmi_style_input_active_ref, 0, lv_subject_get_int(subject_hmi_field) == 1);
}

static void hmi_mqtt_host_ta_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, hmi_mqtt_hmi_style_cursor_off_ref, LV_PART_CURSOR | LV_STATE_FOCUSED, lv_subject_get_int(subject_hmi_field) != 1);
}

static void hmi_mqtt_set_subject_cb(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_field, 1);
}

static void hmi_mqtt_port_ta_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, hmi_mqtt_hmi_style_input_active_ref, 0, lv_subject_get_int(subject_hmi_field) == 2);
}

static void hmi_mqtt_port_ta_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, hmi_mqtt_hmi_style_cursor_off_ref, LV_PART_CURSOR | LV_STATE_FOCUSED, lv_subject_get_int(subject_hmi_field) != 2);
}

static void hmi_mqtt_set_subject_cb_2(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_field, 2);
}

static void hmi_mqtt_user_ta_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, hmi_mqtt_hmi_style_input_active_ref, 0, lv_subject_get_int(subject_hmi_field) == 3);
}

static void hmi_mqtt_user_ta_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, hmi_mqtt_hmi_style_cursor_off_ref, LV_PART_CURSOR | LV_STATE_FOCUSED, lv_subject_get_int(subject_hmi_field) != 3);
}

static void hmi_mqtt_set_subject_cb_3(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_field, 3);
}

static void hmi_mqtt_pass_ta_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, hmi_mqtt_hmi_style_input_active_ref, 0, lv_subject_get_int(subject_hmi_field) == 4);
}

static void hmi_mqtt_pass_ta_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, hmi_mqtt_hmi_style_cursor_off_ref, LV_PART_CURSOR | LV_STATE_FOCUSED, lv_subject_get_int(subject_hmi_field) != 4);
}

static void hmi_mqtt_set_subject_cb_4(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_field, 4);
}

static void hmi_mqtt_host_keyboard_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_hmi_field) != 1);
}

static void hmi_mqtt_set_subject_cb_5(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_field, 0);
}

static void hmi_mqtt_set_subject_cb_6(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_field, 0);
}

static void hmi_mqtt_port_keyboard_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_hmi_field) != 2);
}

static void hmi_mqtt_set_subject_cb_7(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_field, 0);
}

static void hmi_mqtt_set_subject_cb_8(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_field, 0);
}

static void hmi_mqtt_user_keyboard_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_hmi_field) != 3);
}

static void hmi_mqtt_set_subject_cb_9(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_field, 0);
}

static void hmi_mqtt_set_subject_cb_10(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_field, 0);
}

static void hmi_mqtt_pass_keyboard_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_hmi_field) != 4);
}

static void hmi_mqtt_set_subject_cb_11(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_field, 0);
}

static void hmi_mqtt_set_subject_cb_12(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_field, 0);
}

static void hmi_mqtt_set_subject_cb_13(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_field, 0);
}

