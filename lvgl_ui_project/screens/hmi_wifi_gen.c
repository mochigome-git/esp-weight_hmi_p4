/**
 * @file hmi_wifi_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "hmi_wifi_gen.h"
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

static lv_style_t * hmi_wifi_hmi_style_input_active_ref; /* set in create(), read by a binding callback */
static lv_style_t * hmi_wifi_hmi_style_cursor_off_ref; /* set in create(), read by a binding callback */
static void hmi_wifi_set_subject_cb(lv_event_t * e);
static void hmi_wifi_set_subject_cb_2(lv_event_t * e);
static void hmi_wifi_set_subject_cb_3(lv_event_t * e);
static void hmi_wifi_set_subject_cb_4(lv_event_t * e);
static void hmi_wifi_hmi_wifi_icon_0_level_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void hmi_wifi_set_subject_cb_5(lv_event_t * e);
static void hmi_wifi_set_subject_cb_6(lv_event_t * e);
static void hmi_wifi_set_subject_cb_7(lv_event_t * e);
static void hmi_wifi_pwd_ta_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void hmi_wifi_pwd_ta_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject);
static void hmi_wifi_set_subject_cb_8(lv_event_t * e);
static void hmi_wifi_keyboard_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void hmi_wifi_set_subject_cb_9(lv_event_t * e);
static void hmi_wifi_set_subject_cb_10(lv_event_t * e);
static void hmi_wifi_hmi_ip_popup_0_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void hmi_wifi_hmi_disconnect_popup_0_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void hmi_wifi_set_subject_cb_11(lv_event_t * e);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * hmi_wifi_create(void)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if LVGL_UI_PROJECT_CHECK_COMPILE_TARGET(LVGL_UI_PROJECT_TARGET_ALL)
    if (lvgl_ui_project_check_target(LVGL_UI_PROJECT_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(NULL);
        lv_obj_set_name_static(lv_obj_0, "hmi_wifi_#");
        lv_obj_set_scrollable(lv_obj_0, false);

        lv_obj_add_style(lv_obj_0, &hmi_style_screen, 0);
        lv_obj_t * hmi_topbar_0 = hmi_topbar_create(lv_obj_0, "WiFi Setup", "wifi_title");
        lv_obj_t * button_0 = button_create(hmi_topbar_0, "back", "settings_back", hmi_font_14, icon_chevron_left, HMI_COLOR_PANEL_ALT, COLOR_ACCENT_TEXT, RADIUS_DEFAULT);
        lv_obj_set_width(button_0, 120);
        lv_obj_set_align(button_0, LV_ALIGN_LEFT_MID);
        lv_obj_set_height(button_0, 40);
        lv_obj_add_screen_create_event(button_0, LV_EVENT_CLICKED, hmi_settings_create, LV_SCREEN_LOAD_ANIM_NONE, 0, 0);

        lv_obj_t * button_1 = button_create(hmi_topbar_0, "rescan", "wifi_scan", hmi_font_14, icon_refresh, HMI_COLOR_PANEL_ALT, COLOR_ACCENT_TEXT, RADIUS_DEFAULT);
        lv_obj_set_width(button_1, 140);
        lv_obj_set_align(button_1, LV_ALIGN_RIGHT_MID);
        lv_obj_set_height(button_1, 40);
        lv_obj_add_event_cb(button_1, hmi_wifi_on_rescan, LV_EVENT_CLICKED, NULL);

        lv_obj_t * ssid_list = lv_obj_create(lv_obj_0);
        lv_obj_set_name(ssid_list, "ssid_list");
        lv_obj_set_width(ssid_list, 480);
        lv_obj_set_height(ssid_list, 622);
        lv_obj_set_y(ssid_list, 178);
        lv_obj_set_flex_flow(ssid_list, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_pad_row(ssid_list, HMI_PAD_S, 0);
        lv_obj_set_style_pad_top(ssid_list, 0, 0);
        lv_obj_add_style(ssid_list, &hmi_style_area, 0);
        lv_obj_t * hmi_wifi_row_0 = hmi_wifi_row_create(ssid_list, "OfficeWiFi", "-42dBm", 3, true, true, COLOR_ACCENT);
        lv_obj_add_event_cb(hmi_wifi_row_0, hmi_wifi_set_subject_cb, LV_EVENT_CLICKED, NULL);
        lv_obj_add_event_cb(hmi_wifi_row_0, hmi_wifi_on_ssid_picked, LV_EVENT_CLICKED, NULL);

        lv_obj_t * hmi_wifi_row_1 = hmi_wifi_row_create(ssid_list, "Factory_2G", "-58dBm", 2, true, false, lv_color_hex(0x2C2C2C));
        lv_obj_add_event_cb(hmi_wifi_row_1, hmi_wifi_set_subject_cb_2, LV_EVENT_CLICKED, NULL);
        lv_obj_add_event_cb(hmi_wifi_row_1, hmi_wifi_on_ssid_picked, LV_EVENT_CLICKED, NULL);

        lv_obj_t * hmi_wifi_row_2 = hmi_wifi_row_create(ssid_list, "MyNetwork", "-67dBm", 1, true, false, lv_color_hex(0x2C2C2C));
        lv_obj_add_event_cb(hmi_wifi_row_2, hmi_wifi_set_subject_cb_3, LV_EVENT_CLICKED, NULL);
        lv_obj_add_event_cb(hmi_wifi_row_2, hmi_wifi_on_ssid_picked, LV_EVENT_CLICKED, NULL);

        lv_obj_t * hmi_wifi_row_3 = hmi_wifi_row_create(ssid_list, "GuestNet", "-82dBm", 0, false, false, lv_color_hex(0x2C2C2C));
        lv_obj_add_event_cb(hmi_wifi_row_3, hmi_wifi_set_subject_cb_4, LV_EVENT_CLICKED, NULL);
        lv_obj_add_event_cb(hmi_wifi_row_3, hmi_wifi_on_ssid_picked, LV_EVENT_CLICKED, NULL);

        lv_obj_t * lv_obj_1 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_1, 456);
        lv_obj_set_height(lv_obj_1, 100);
        lv_obj_set_x(lv_obj_1, 12);
        lv_obj_set_y(lv_obj_1, 72);
        lv_obj_set_style_pad_all(lv_obj_1, 12, 0);
        lv_obj_set_scrollable(lv_obj_1, false);
        lv_obj_add_style(lv_obj_1, &hmi_style_card, 0);
        lv_obj_t * lv_label_0 = lv_label_create(lv_obj_1);
        lv_label_set_text(lv_label_0, "Current network");
        lv_label_set_translation_tag(lv_label_0, "wifi_current");
        lv_obj_set_align(lv_label_0, LV_ALIGN_TOP_LEFT);
        lv_obj_add_style(lv_label_0, &hmi_style_caption, 0);

        lv_obj_t * cur_ssid_lbl = lv_label_create(lv_obj_1);
        lv_obj_set_name(cur_ssid_lbl, "cur_ssid_lbl");
        lv_label_set_text(cur_ssid_lbl, "OfficeWiFi");
        lv_obj_set_width(cur_ssid_lbl, 166);
        lv_label_set_long_mode(cur_ssid_lbl, LV_LABEL_LONG_MODE_DOTS);
        lv_obj_set_align(cur_ssid_lbl, LV_ALIGN_TOP_LEFT);
        lv_obj_set_y(cur_ssid_lbl, 22);
        lv_obj_set_style_text_font(cur_ssid_lbl, hmi_font_18, 0);
        lv_obj_set_style_text_color(cur_ssid_lbl, COLOR_DARK_TEXT, 0);

        lv_obj_t * hmi_wifi_icon_0 = hmi_wifi_icon_create(lv_obj_1, lv_subject_get_int(subject_hmi_wifi_level), COLOR_ACCENT);
        lv_obj_set_align(hmi_wifi_icon_0, LV_ALIGN_TOP_LEFT);
        lv_obj_set_y(hmi_wifi_icon_0, 54);
        lv_subject_add_observer_obj(subject_hmi_wifi_level, hmi_wifi_hmi_wifi_icon_0_level_binding_cb, hmi_wifi_icon_0, NULL);

        lv_obj_t * cur_detail_lbl = lv_label_create(lv_obj_1);
        lv_obj_set_name(cur_detail_lbl, "cur_detail_lbl");
        lv_label_set_text(cur_detail_lbl, "-42 dBm    192.168.1.50    DHCP");
        lv_obj_set_width(cur_detail_lbl, 400);
        lv_label_set_long_mode(cur_detail_lbl, LV_LABEL_LONG_MODE_DOTS);
        lv_obj_set_align(cur_detail_lbl, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(cur_detail_lbl, 28);
        lv_obj_set_y(cur_detail_lbl, 56);
        lv_obj_set_style_text_font(cur_detail_lbl, hmi_font_14, 0);
        lv_obj_set_style_text_color(cur_detail_lbl, COLOR_ACCENT, 0);

        lv_obj_t * button_2 = button_create(lv_obj_1, "Static IP", "ui_static_ip", hmi_font_14, NULL, HMI_COLOR_PANEL_ALT, COLOR_ACCENT_TEXT, RADIUS_DEFAULT);
        lv_obj_set_width(button_2, 110);
        lv_obj_set_height(button_2, 44);
        lv_obj_set_align(button_2, LV_ALIGN_TOP_RIGHT);
        lv_obj_set_x(button_2, -148);
        lv_obj_add_event_cb(button_2, hmi_wifi_set_subject_cb_5, LV_EVENT_CLICKED, NULL);
        lv_obj_add_event_cb(button_2, hmi_wifi_set_subject_cb_6, LV_EVENT_CLICKED, NULL);
        lv_obj_add_event_cb(button_2, hmi_wifi_on_ip_settings_open, LV_EVENT_CLICKED, NULL);

        lv_obj_t * cur_btn = button_create(lv_obj_1, "Disconnect", "wifi_disconnect", hmi_font_18, NULL, HMI_COLOR_HIGH_DARK, COLOR_ACCENT_TEXT, RADIUS_DEFAULT);
        lv_obj_set_name(cur_btn, "cur_btn");
        lv_obj_set_width(cur_btn, 140);
        lv_obj_set_height(cur_btn, 44);
        lv_obj_set_align(cur_btn, LV_ALIGN_TOP_RIGHT);
        lv_obj_add_event_cb(cur_btn, hmi_wifi_set_subject_cb_7, LV_EVENT_CLICKED, NULL);
        lv_obj_add_event_cb(cur_btn, hmi_wifi_on_cur_btn, LV_EVENT_CLICKED, NULL);

        lv_obj_t * lv_obj_2 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_2, 800);
        lv_obj_set_height(lv_obj_2, 740);
        lv_obj_set_align(lv_obj_2, LV_ALIGN_TOP_RIGHT);
        lv_obj_set_y(lv_obj_2, 60);
        lv_obj_set_scrollable(lv_obj_2, false);
        lv_obj_add_style(lv_obj_2, &hmi_style_area, 0);
        lv_obj_t * lv_obj_3 = lv_obj_create(lv_obj_2);
        lv_obj_set_width(lv_obj_3, LV_SIZE_CONTENT);
        lv_obj_set_height(lv_obj_3, LV_SIZE_CONTENT);
        lv_obj_set_align(lv_obj_3, LV_ALIGN_TOP_RIGHT);
        lv_obj_set_y(lv_obj_3, 4);
        lv_obj_set_flex_flow(lv_obj_3, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_main_place(lv_obj_3, LV_FLEX_ALIGN_END, 0);
        lv_obj_set_style_flex_cross_place(lv_obj_3, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_flex_track_place(lv_obj_3, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_pad_column(lv_obj_3, 10, 0);
        lv_obj_set_clickable(lv_obj_3, false);
        lv_obj_set_scrollable(lv_obj_3, false);
        lv_obj_add_style(lv_obj_3, &hmi_style_clear, 0);
        lv_obj_t * conn_status_icon = monoicon_create(lv_obj_3, icon_check);
        lv_obj_set_name(conn_status_icon, "conn_status_icon");
        lv_obj_set_style_image_recolor(conn_status_icon, COLOR_ACCENT, 0);

        lv_obj_t * conn_status_lbl = lv_label_create(lv_obj_3);
        lv_obj_set_name(conn_status_lbl, "conn_status_lbl");
        lv_label_set_text(conn_status_lbl, "Connected");
        lv_label_set_translation_tag(conn_status_lbl, "status_connected");
        lv_obj_set_style_text_font(conn_status_lbl, hmi_font_14, 0);
        lv_obj_set_style_text_color(conn_status_lbl, COLOR_ACCENT, 0);

        lv_obj_t * net_status_lbl = lv_label_create(lv_obj_3);
        lv_obj_set_name(net_status_lbl, "net_status_lbl");
        lv_label_set_text(net_status_lbl, "DHCP");
        lv_obj_add_style(net_status_lbl, &hmi_style_caption, 0);

        lv_obj_t * pwd_lbl = lv_label_create(lv_obj_2);
        lv_obj_set_name(pwd_lbl, "pwd_lbl");
        lv_label_set_text(pwd_lbl, "Select a network to enter password");
        lv_label_set_translation_tag(pwd_lbl, "wifi_select_network");
        lv_obj_set_align(pwd_lbl, LV_ALIGN_TOP_LEFT);
        lv_obj_set_style_text_font(pwd_lbl, hmi_font_18, 0);
        lv_obj_set_style_text_color(pwd_lbl, COLOR_DARK_TEXT, 0);

        lv_obj_t * pwd_ta = text_input_create(lv_obj_2, "", "(no password)", false);
        lv_obj_set_name(pwd_ta, "pwd_ta");
        lv_obj_set_align(pwd_ta, LV_ALIGN_TOP_LEFT);
        lv_obj_set_y(pwd_ta, 40);
        lv_obj_set_style_text_font(pwd_ta, hmi_font_18, 0);
        lv_obj_set_width(pwd_ta, 600);
        lv_obj_add_style(pwd_ta, &hmi_style_input_active, 0);
        hmi_wifi_hmi_style_input_active_ref = &hmi_style_input_active;
        lv_subject_add_observer_obj(subject_hmi_field, hmi_wifi_pwd_ta_style_enabled_cb, pwd_ta, NULL);
        lv_obj_add_style(pwd_ta, &hmi_style_cursor_off, LV_PART_CURSOR | LV_STATE_FOCUSED);
        hmi_wifi_hmi_style_cursor_off_ref = &hmi_style_cursor_off;
        lv_subject_add_observer_obj(subject_hmi_field, hmi_wifi_pwd_ta_style_enabled_cb_2, pwd_ta, NULL);
        lv_obj_add_event_cb(pwd_ta, hmi_wifi_set_subject_cb_8, LV_EVENT_CLICKED, NULL);

        lv_obj_t * button_3 = button_create(lv_obj_2, "Connect", "wifi_connect", hmi_font_18, icon_check, COLOR_ACCENT, COLOR_ACCENT_TEXT, RADIUS_DEFAULT);
        lv_obj_set_width(button_3, 164);
        lv_obj_set_height(button_3, 46);
        lv_obj_set_align(button_3, LV_ALIGN_TOP_RIGHT);
        lv_obj_set_y(button_3, 40);
        lv_obj_add_event_cb(button_3, hmi_wifi_on_connect, LV_EVENT_CLICKED, NULL);

        lv_obj_t * keyboard = keyboard_create(lv_obj_0, pwd_ta, LV_KEYBOARD_MODE_TEXT_LOWER);
        lv_obj_set_name(keyboard, "keyboard");
        lv_obj_set_height(keyboard, 360);
        lv_subject_add_observer_obj(subject_hmi_field, hmi_wifi_keyboard_hidden_binding_cb, keyboard, NULL);
        lv_subject_add_observer_obj(subject_hmi_popup, hmi_wifi_keyboard_hidden_binding_cb, keyboard, NULL);
        lv_obj_set_style_text_font(keyboard, hmi_font_16, 0);
        lv_obj_add_event_cb(keyboard, hmi_wifi_set_subject_cb_9, LV_EVENT_READY, NULL);
        lv_obj_add_event_cb(keyboard, hmi_wifi_on_connect, LV_EVENT_READY, NULL);
        lv_obj_add_event_cb(keyboard, hmi_wifi_set_subject_cb_10, LV_EVENT_CANCEL, NULL);

        lv_obj_t * hmi_ip_popup_0 = hmi_ip_popup_create(lv_obj_0);
        lv_subject_add_observer_obj(subject_hmi_popup, hmi_wifi_hmi_ip_popup_0_hidden_binding_cb, hmi_ip_popup_0, NULL);

        lv_obj_t * hmi_disconnect_popup_0 = hmi_disconnect_popup_create(lv_obj_0);
        lv_subject_add_observer_obj(subject_hmi_popup, hmi_wifi_hmi_disconnect_popup_0_hidden_binding_cb, hmi_disconnect_popup_0, NULL);

        lv_obj_add_event_cb(lv_obj_0, hmi_wifi_set_subject_cb_11, LV_EVENT_SCREEN_LOADED, NULL);
        lv_obj_add_event_cb(lv_obj_0, hmi_wifi_on_screen_load, LV_EVENT_SCREEN_LOADED, NULL);
        lv_obj_add_event_cb(lv_obj_0, hmi_wifi_on_screen_unload, LV_EVENT_SCREEN_UNLOADED, NULL);

        the_root = lv_obj_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void hmi_wifi_set_subject_cb(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_field, 1);
}

static void hmi_wifi_set_subject_cb_2(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_field, 1);
}

static void hmi_wifi_set_subject_cb_3(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_field, 1);
}

static void hmi_wifi_set_subject_cb_4(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_field, 1);
}

static void hmi_wifi_hmi_wifi_icon_0_level_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    hmi_wifi_icon_set_level(obj, lv_subject_get_int(subject_hmi_wifi_level));
}

static void hmi_wifi_set_subject_cb_5(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_popup, HMI_POPUP_IP);
}

static void hmi_wifi_set_subject_cb_6(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_field, 1);
}

static void hmi_wifi_set_subject_cb_7(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_popup, HMI_POPUP_DISCONNECT);
}

static void hmi_wifi_pwd_ta_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, hmi_wifi_hmi_style_input_active_ref, 0, lv_subject_get_int(subject_hmi_field) == 1);
}

static void hmi_wifi_pwd_ta_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, hmi_wifi_hmi_style_cursor_off_ref, LV_PART_CURSOR | LV_STATE_FOCUSED, lv_subject_get_int(subject_hmi_field) != 1);
}

static void hmi_wifi_set_subject_cb_8(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_field, 1);
}

static void hmi_wifi_keyboard_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_hmi_field) != 1 || lv_subject_get_int(subject_hmi_popup) != HMI_POPUP_NONE);
}

static void hmi_wifi_set_subject_cb_9(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_field, 0);
}

static void hmi_wifi_set_subject_cb_10(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_field, 0);
}

static void hmi_wifi_hmi_ip_popup_0_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_hmi_popup) != HMI_POPUP_IP);
}

static void hmi_wifi_hmi_disconnect_popup_0_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_hmi_popup) != HMI_POPUP_DISCONNECT);
}

static void hmi_wifi_set_subject_cb_11(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_field, 0);
}

