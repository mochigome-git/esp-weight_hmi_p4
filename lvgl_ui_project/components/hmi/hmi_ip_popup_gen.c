/**
 * @file hmi_ip_popup_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "hmi_ip_popup_gen.h"
#include "../../lvgl_ui_project.h"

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

static lv_style_t * hmi_ip_popup_hmi_style_input_active_ref; /* set in create(), read by a binding callback */
static lv_style_t * hmi_ip_popup_hmi_style_cursor_off_ref; /* set in create(), read by a binding callback */
static void hmi_ip_popup_button_0_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void hmi_ip_popup_set_subject_cb(lv_event_t * e);
static void hmi_ip_popup_button_1_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void hmi_ip_popup_set_subject_cb_2(lv_event_t * e);
static void hmi_ip_popup_lv_obj_2_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void hmi_ip_popup_ip_ta_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void hmi_ip_popup_ip_ta_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject);
static void hmi_ip_popup_set_subject_cb_3(lv_event_t * e);
static void hmi_ip_popup_gateway_ta_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void hmi_ip_popup_gateway_ta_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject);
static void hmi_ip_popup_set_subject_cb_4(lv_event_t * e);
static void hmi_ip_popup_netmask_ta_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void hmi_ip_popup_netmask_ta_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject);
static void hmi_ip_popup_set_subject_cb_5(lv_event_t * e);
static void hmi_ip_popup_dns_ta_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void hmi_ip_popup_dns_ta_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject);
static void hmi_ip_popup_set_subject_cb_6(lv_event_t * e);
static void hmi_ip_popup_set_subject_cb_7(lv_event_t * e);
static void hmi_ip_popup_set_subject_cb_8(lv_event_t * e);
static void hmi_ip_popup_ip_keyboard_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void hmi_ip_popup_set_subject_cb_9(lv_event_t * e);
static void hmi_ip_popup_set_subject_cb_10(lv_event_t * e);
static void hmi_ip_popup_gateway_keyboard_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void hmi_ip_popup_set_subject_cb_11(lv_event_t * e);
static void hmi_ip_popup_set_subject_cb_12(lv_event_t * e);
static void hmi_ip_popup_netmask_keyboard_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void hmi_ip_popup_set_subject_cb_13(lv_event_t * e);
static void hmi_ip_popup_set_subject_cb_14(lv_event_t * e);
static void hmi_ip_popup_dns_keyboard_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void hmi_ip_popup_set_subject_cb_15(lv_event_t * e);
static void hmi_ip_popup_set_subject_cb_16(lv_event_t * e);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * hmi_ip_popup_create(lv_obj_t * parent)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if LVGL_UI_PROJECT_CHECK_COMPILE_TARGET(LVGL_UI_PROJECT_TARGET_ALL)
    if (lvgl_ui_project_check_target(LVGL_UI_PROJECT_TARGET_ALL)) {
        lv_obj_t * hmi_overlay_0 = hmi_overlay_create(parent);
        lv_obj_set_name_static(hmi_overlay_0, "hmi_ip_popup_#");

        lv_obj_t * lv_obj_0 = lv_obj_create(hmi_overlay_0);
        lv_obj_set_width(lv_obj_0, 780);
        lv_obj_set_height(lv_obj_0, 380);
        lv_obj_set_align(lv_obj_0, LV_ALIGN_TOP_MID);
        lv_obj_set_y(lv_obj_0, 18);
        lv_obj_set_style_pad_all(lv_obj_0, HMI_PAD, 0);
        lv_obj_set_scrollable(lv_obj_0, false);
        lv_obj_add_style(lv_obj_0, &hmi_style_card, 0);
        lv_obj_t * lv_label_0 = lv_label_create(lv_obj_0);
        lv_label_set_text(lv_label_0, "IP Settings");
        lv_label_set_translation_tag(lv_label_0, "ui_ip_settings");
        lv_obj_set_align(lv_label_0, LV_ALIGN_TOP_LEFT);
        lv_obj_set_style_text_font(lv_label_0, hmi_font_18, 0);
        lv_obj_set_style_text_color(lv_label_0, COLOR_DARK_TEXT, 0);

        lv_obj_t * lv_obj_1 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_1, 400);
        lv_obj_set_height(lv_obj_1, 48);
        lv_obj_set_align(lv_obj_1, LV_ALIGN_TOP_LEFT);
        lv_obj_set_y(lv_obj_1, 34);
        lv_obj_set_flex_flow(lv_obj_1, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_pad_column(lv_obj_1, HMI_PAD_S, 0);
        lv_obj_set_scrollable(lv_obj_1, false);
        lv_obj_add_style(lv_obj_1, &hmi_style_clear, 0);
        lv_obj_t * button_0 = button_create(lv_obj_1, "DHCP", "", hmi_font_14, NULL, COLOR_ACCENT, COLOR_ACCENT_TEXT, RADIUS_DEFAULT);
        lv_obj_set_width(button_0, 190);
        lv_obj_set_height(button_0, 48);
        lv_subject_add_observer_obj(subject_hmi_ip_static, hmi_ip_popup_button_0_style_bg_color_binding_cb, button_0, NULL);
        lv_obj_add_event_cb(button_0, hmi_ip_popup_set_subject_cb, LV_EVENT_CLICKED, NULL);
        lv_obj_add_event_cb(button_0, hmi_wifi_on_ip_mode, LV_EVENT_CLICKED, "0");

        lv_obj_t * button_1 = button_create(lv_obj_1, "Static", "ui_static", hmi_font_14, NULL, COLOR_ACCENT, COLOR_ACCENT_TEXT, RADIUS_DEFAULT);
        lv_obj_set_width(button_1, 190);
        lv_obj_set_height(button_1, 48);
        lv_subject_add_observer_obj(subject_hmi_ip_static, hmi_ip_popup_button_1_style_bg_color_binding_cb, button_1, NULL);
        lv_obj_add_event_cb(button_1, hmi_ip_popup_set_subject_cb_2, LV_EVENT_CLICKED, NULL);
        lv_obj_add_event_cb(button_1, hmi_wifi_on_ip_mode, LV_EVENT_CLICKED, "1");

        lv_obj_t * lv_obj_2 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_2, 740);
        lv_obj_set_height(lv_obj_2, 200);
        lv_obj_set_align(lv_obj_2, LV_ALIGN_TOP_LEFT);
        lv_obj_set_y(lv_obj_2, 88);
        lv_obj_set_clickable(lv_obj_2, false);
        lv_obj_set_scrollable(lv_obj_2, false);
        lv_subject_add_observer_obj(subject_hmi_ip_static, hmi_ip_popup_lv_obj_2_hidden_binding_cb, lv_obj_2, NULL);
        lv_obj_add_style(lv_obj_2, &hmi_style_clear, 0);
        lv_obj_t * lv_label_1 = lv_label_create(lv_obj_2);
        lv_label_set_text(lv_label_1, "IP Address");
        lv_label_set_translation_tag(lv_label_1, "ui_ip_address");
        lv_obj_set_align(lv_label_1, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(lv_label_1, 0);
        lv_obj_set_y(lv_label_1, 12);
        lv_obj_add_style(lv_label_1, &hmi_style_caption, 0);

        lv_obj_t * ip_ta = text_input_create(lv_obj_2, "192.168.1.50", "", false);
        lv_obj_set_name(ip_ta, "ip_ta");
        lv_obj_set_width(ip_ta, 280);
        lv_obj_set_align(ip_ta, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(ip_ta, 190);
        lv_obj_set_y(ip_ta, 2);
        lv_textarea_set_max_length(ip_ta, 15);
        lv_obj_set_style_text_font(ip_ta, hmi_font_16, 0);
        lv_obj_add_style(ip_ta, &hmi_style_input_active, 0);
        hmi_ip_popup_hmi_style_input_active_ref = &hmi_style_input_active;
        lv_subject_add_observer_obj(subject_hmi_field, hmi_ip_popup_ip_ta_style_enabled_cb, ip_ta, NULL);
        lv_obj_add_style(ip_ta, &hmi_style_cursor_off, LV_PART_CURSOR | LV_STATE_FOCUSED);
        hmi_ip_popup_hmi_style_cursor_off_ref = &hmi_style_cursor_off;
        lv_subject_add_observer_obj(subject_hmi_field, hmi_ip_popup_ip_ta_style_enabled_cb_2, ip_ta, NULL);
        lv_obj_add_event_cb(ip_ta, hmi_ip_popup_set_subject_cb_3, LV_EVENT_CLICKED, NULL);

        lv_obj_t * lv_label_2 = lv_label_create(lv_obj_2);
        lv_label_set_text(lv_label_2, "Gateway");
        lv_label_set_translation_tag(lv_label_2, "ui_gateway");
        lv_obj_set_align(lv_label_2, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(lv_label_2, 0);
        lv_obj_set_y(lv_label_2, 62);
        lv_obj_add_style(lv_label_2, &hmi_style_caption, 0);

        lv_obj_t * gateway_ta = text_input_create(lv_obj_2, "192.168.1.1", "", false);
        lv_obj_set_name(gateway_ta, "gateway_ta");
        lv_obj_set_width(gateway_ta, 280);
        lv_obj_set_align(gateway_ta, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(gateway_ta, 190);
        lv_obj_set_y(gateway_ta, 52);
        lv_textarea_set_max_length(gateway_ta, 15);
        lv_obj_set_style_text_font(gateway_ta, hmi_font_16, 0);
        lv_obj_add_style(gateway_ta, &hmi_style_input_active, 0);
        hmi_ip_popup_hmi_style_input_active_ref = &hmi_style_input_active;
        lv_subject_add_observer_obj(subject_hmi_field, hmi_ip_popup_gateway_ta_style_enabled_cb, gateway_ta, NULL);
        lv_obj_add_style(gateway_ta, &hmi_style_cursor_off, LV_PART_CURSOR | LV_STATE_FOCUSED);
        hmi_ip_popup_hmi_style_cursor_off_ref = &hmi_style_cursor_off;
        lv_subject_add_observer_obj(subject_hmi_field, hmi_ip_popup_gateway_ta_style_enabled_cb_2, gateway_ta, NULL);
        lv_obj_add_event_cb(gateway_ta, hmi_ip_popup_set_subject_cb_4, LV_EVENT_CLICKED, NULL);

        lv_obj_t * lv_label_3 = lv_label_create(lv_obj_2);
        lv_label_set_text(lv_label_3, "Netmask");
        lv_label_set_translation_tag(lv_label_3, "ui_netmask");
        lv_obj_set_align(lv_label_3, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(lv_label_3, 0);
        lv_obj_set_y(lv_label_3, 112);
        lv_obj_add_style(lv_label_3, &hmi_style_caption, 0);

        lv_obj_t * netmask_ta = text_input_create(lv_obj_2, "255.255.255.0", "", false);
        lv_obj_set_name(netmask_ta, "netmask_ta");
        lv_obj_set_width(netmask_ta, 280);
        lv_obj_set_align(netmask_ta, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(netmask_ta, 190);
        lv_obj_set_y(netmask_ta, 102);
        lv_textarea_set_max_length(netmask_ta, 15);
        lv_obj_set_style_text_font(netmask_ta, hmi_font_16, 0);
        lv_obj_add_style(netmask_ta, &hmi_style_input_active, 0);
        hmi_ip_popup_hmi_style_input_active_ref = &hmi_style_input_active;
        lv_subject_add_observer_obj(subject_hmi_field, hmi_ip_popup_netmask_ta_style_enabled_cb, netmask_ta, NULL);
        lv_obj_add_style(netmask_ta, &hmi_style_cursor_off, LV_PART_CURSOR | LV_STATE_FOCUSED);
        hmi_ip_popup_hmi_style_cursor_off_ref = &hmi_style_cursor_off;
        lv_subject_add_observer_obj(subject_hmi_field, hmi_ip_popup_netmask_ta_style_enabled_cb_2, netmask_ta, NULL);
        lv_obj_add_event_cb(netmask_ta, hmi_ip_popup_set_subject_cb_5, LV_EVENT_CLICKED, NULL);

        lv_obj_t * lv_label_4 = lv_label_create(lv_obj_2);
        lv_label_set_text(lv_label_4, "DNS (optional)");
        lv_label_set_translation_tag(lv_label_4, "ui_dns");
        lv_obj_set_align(lv_label_4, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(lv_label_4, 0);
        lv_obj_set_y(lv_label_4, 162);
        lv_obj_add_style(lv_label_4, &hmi_style_caption, 0);

        lv_obj_t * dns_ta = text_input_create(lv_obj_2, "8.8.8.8", "", false);
        lv_obj_set_name(dns_ta, "dns_ta");
        lv_obj_set_width(dns_ta, 280);
        lv_obj_set_align(dns_ta, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(dns_ta, 190);
        lv_obj_set_y(dns_ta, 152);
        lv_textarea_set_max_length(dns_ta, 15);
        lv_obj_set_style_text_font(dns_ta, hmi_font_16, 0);
        lv_obj_add_style(dns_ta, &hmi_style_input_active, 0);
        hmi_ip_popup_hmi_style_input_active_ref = &hmi_style_input_active;
        lv_subject_add_observer_obj(subject_hmi_field, hmi_ip_popup_dns_ta_style_enabled_cb, dns_ta, NULL);
        lv_obj_add_style(dns_ta, &hmi_style_cursor_off, LV_PART_CURSOR | LV_STATE_FOCUSED);
        hmi_ip_popup_hmi_style_cursor_off_ref = &hmi_style_cursor_off;
        lv_subject_add_observer_obj(subject_hmi_field, hmi_ip_popup_dns_ta_style_enabled_cb_2, dns_ta, NULL);
        lv_obj_add_event_cb(dns_ta, hmi_ip_popup_set_subject_cb_6, LV_EVENT_CLICKED, NULL);

        lv_obj_t * button_2 = button_create(lv_obj_0, "Cancel", "edit_cancel", hmi_font_14, NULL, HMI_COLOR_PANEL_ALT, COLOR_ACCENT_TEXT, RADIUS_DEFAULT);
        lv_obj_set_width(button_2, 160);
        lv_obj_set_height(button_2, 48);
        lv_obj_set_align(button_2, LV_ALIGN_BOTTOM_LEFT);
        lv_obj_add_event_cb(button_2, hmi_ip_popup_set_subject_cb_7, LV_EVENT_CLICKED, NULL);
        lv_obj_add_event_cb(button_2, hmi_wifi_on_ip_cancel, LV_EVENT_CLICKED, NULL);

        lv_obj_t * button_3 = button_create(lv_obj_0, "Save", "edit_save", hmi_font_14, NULL, COLOR_ACCENT, COLOR_ACCENT_TEXT, RADIUS_DEFAULT);
        lv_obj_set_width(button_3, 160);
        lv_obj_set_height(button_3, 48);
        lv_obj_set_align(button_3, LV_ALIGN_BOTTOM_RIGHT);
        lv_obj_add_event_cb(button_3, hmi_ip_popup_set_subject_cb_8, LV_EVENT_CLICKED, NULL);
        lv_obj_add_event_cb(button_3, hmi_wifi_on_ip_save, LV_EVENT_CLICKED, NULL);

        lv_obj_t * ip_keyboard = keyboard_create(hmi_overlay_0, ip_ta, LV_KEYBOARD_MODE_NUMBER);
        lv_obj_set_name(ip_keyboard, "ip_keyboard");
        lv_obj_set_width(ip_keyboard, 640);
        lv_obj_set_height(ip_keyboard, 320);
        lv_obj_set_align(ip_keyboard, LV_ALIGN_BOTTOM_MID);
        lv_subject_add_observer_obj(subject_hmi_field, hmi_ip_popup_ip_keyboard_hidden_binding_cb, ip_keyboard, NULL);
        lv_subject_add_observer_obj(subject_hmi_ip_static, hmi_ip_popup_ip_keyboard_hidden_binding_cb, ip_keyboard, NULL);
        lv_obj_set_style_text_font(ip_keyboard, hmi_font_16, 0);
        lv_obj_add_event_cb(ip_keyboard, hmi_ip_popup_set_subject_cb_9, LV_EVENT_READY, NULL);
        lv_obj_add_event_cb(ip_keyboard, hmi_wifi_on_ip_save, LV_EVENT_READY, NULL);
        lv_obj_add_event_cb(ip_keyboard, hmi_ip_popup_set_subject_cb_10, LV_EVENT_CANCEL, NULL);
        lv_obj_add_event_cb(ip_keyboard, hmi_wifi_on_ip_cancel, LV_EVENT_CANCEL, NULL);

        lv_obj_t * gateway_keyboard = keyboard_create(hmi_overlay_0, gateway_ta, LV_KEYBOARD_MODE_NUMBER);
        lv_obj_set_name(gateway_keyboard, "gateway_keyboard");
        lv_obj_set_width(gateway_keyboard, 640);
        lv_obj_set_height(gateway_keyboard, 320);
        lv_obj_set_align(gateway_keyboard, LV_ALIGN_BOTTOM_MID);
        lv_subject_add_observer_obj(subject_hmi_field, hmi_ip_popup_gateway_keyboard_hidden_binding_cb, gateway_keyboard, NULL);
        lv_subject_add_observer_obj(subject_hmi_ip_static, hmi_ip_popup_gateway_keyboard_hidden_binding_cb, gateway_keyboard, NULL);
        lv_obj_set_style_text_font(gateway_keyboard, hmi_font_16, 0);
        lv_obj_add_event_cb(gateway_keyboard, hmi_ip_popup_set_subject_cb_11, LV_EVENT_READY, NULL);
        lv_obj_add_event_cb(gateway_keyboard, hmi_wifi_on_ip_save, LV_EVENT_READY, NULL);
        lv_obj_add_event_cb(gateway_keyboard, hmi_ip_popup_set_subject_cb_12, LV_EVENT_CANCEL, NULL);
        lv_obj_add_event_cb(gateway_keyboard, hmi_wifi_on_ip_cancel, LV_EVENT_CANCEL, NULL);

        lv_obj_t * netmask_keyboard = keyboard_create(hmi_overlay_0, netmask_ta, LV_KEYBOARD_MODE_NUMBER);
        lv_obj_set_name(netmask_keyboard, "netmask_keyboard");
        lv_obj_set_width(netmask_keyboard, 640);
        lv_obj_set_height(netmask_keyboard, 320);
        lv_obj_set_align(netmask_keyboard, LV_ALIGN_BOTTOM_MID);
        lv_subject_add_observer_obj(subject_hmi_field, hmi_ip_popup_netmask_keyboard_hidden_binding_cb, netmask_keyboard, NULL);
        lv_subject_add_observer_obj(subject_hmi_ip_static, hmi_ip_popup_netmask_keyboard_hidden_binding_cb, netmask_keyboard, NULL);
        lv_obj_set_style_text_font(netmask_keyboard, hmi_font_16, 0);
        lv_obj_add_event_cb(netmask_keyboard, hmi_ip_popup_set_subject_cb_13, LV_EVENT_READY, NULL);
        lv_obj_add_event_cb(netmask_keyboard, hmi_wifi_on_ip_save, LV_EVENT_READY, NULL);
        lv_obj_add_event_cb(netmask_keyboard, hmi_ip_popup_set_subject_cb_14, LV_EVENT_CANCEL, NULL);
        lv_obj_add_event_cb(netmask_keyboard, hmi_wifi_on_ip_cancel, LV_EVENT_CANCEL, NULL);

        lv_obj_t * dns_keyboard = keyboard_create(hmi_overlay_0, dns_ta, LV_KEYBOARD_MODE_NUMBER);
        lv_obj_set_name(dns_keyboard, "dns_keyboard");
        lv_obj_set_width(dns_keyboard, 640);
        lv_obj_set_height(dns_keyboard, 320);
        lv_obj_set_align(dns_keyboard, LV_ALIGN_BOTTOM_MID);
        lv_subject_add_observer_obj(subject_hmi_field, hmi_ip_popup_dns_keyboard_hidden_binding_cb, dns_keyboard, NULL);
        lv_subject_add_observer_obj(subject_hmi_ip_static, hmi_ip_popup_dns_keyboard_hidden_binding_cb, dns_keyboard, NULL);
        lv_obj_set_style_text_font(dns_keyboard, hmi_font_16, 0);
        lv_obj_add_event_cb(dns_keyboard, hmi_ip_popup_set_subject_cb_15, LV_EVENT_READY, NULL);
        lv_obj_add_event_cb(dns_keyboard, hmi_wifi_on_ip_save, LV_EVENT_READY, NULL);
        lv_obj_add_event_cb(dns_keyboard, hmi_ip_popup_set_subject_cb_16, LV_EVENT_CANCEL, NULL);
        lv_obj_add_event_cb(dns_keyboard, hmi_wifi_on_ip_cancel, LV_EVENT_CANCEL, NULL);

        the_root = hmi_overlay_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void hmi_ip_popup_button_0_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_bg_color(obj, lv_subject_get_int(subject_hmi_ip_static) == 0 ? COLOR_ACCENT : HMI_COLOR_PANEL_ALT, 0);
}

static void hmi_ip_popup_set_subject_cb(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_ip_static, 0);
}

static void hmi_ip_popup_button_1_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_bg_color(obj, lv_subject_get_int(subject_hmi_ip_static) == 1 ? COLOR_ACCENT : HMI_COLOR_PANEL_ALT, 0);
}

static void hmi_ip_popup_set_subject_cb_2(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_ip_static, 1);
}

static void hmi_ip_popup_lv_obj_2_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_hmi_ip_static) == 0);
}

static void hmi_ip_popup_ip_ta_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, hmi_ip_popup_hmi_style_input_active_ref, 0, lv_subject_get_int(subject_hmi_field) == 1);
}

static void hmi_ip_popup_ip_ta_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, hmi_ip_popup_hmi_style_cursor_off_ref, LV_PART_CURSOR | LV_STATE_FOCUSED, lv_subject_get_int(subject_hmi_field) != 1);
}

static void hmi_ip_popup_set_subject_cb_3(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_field, 1);
}

static void hmi_ip_popup_gateway_ta_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, hmi_ip_popup_hmi_style_input_active_ref, 0, lv_subject_get_int(subject_hmi_field) == 2);
}

static void hmi_ip_popup_gateway_ta_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, hmi_ip_popup_hmi_style_cursor_off_ref, LV_PART_CURSOR | LV_STATE_FOCUSED, lv_subject_get_int(subject_hmi_field) != 2);
}

static void hmi_ip_popup_set_subject_cb_4(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_field, 2);
}

static void hmi_ip_popup_netmask_ta_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, hmi_ip_popup_hmi_style_input_active_ref, 0, lv_subject_get_int(subject_hmi_field) == 3);
}

static void hmi_ip_popup_netmask_ta_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, hmi_ip_popup_hmi_style_cursor_off_ref, LV_PART_CURSOR | LV_STATE_FOCUSED, lv_subject_get_int(subject_hmi_field) != 3);
}

static void hmi_ip_popup_set_subject_cb_5(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_field, 3);
}

static void hmi_ip_popup_dns_ta_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, hmi_ip_popup_hmi_style_input_active_ref, 0, lv_subject_get_int(subject_hmi_field) == 4);
}

static void hmi_ip_popup_dns_ta_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, hmi_ip_popup_hmi_style_cursor_off_ref, LV_PART_CURSOR | LV_STATE_FOCUSED, lv_subject_get_int(subject_hmi_field) != 4);
}

static void hmi_ip_popup_set_subject_cb_6(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_field, 4);
}

static void hmi_ip_popup_set_subject_cb_7(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_popup, HMI_POPUP_NONE);
}

static void hmi_ip_popup_set_subject_cb_8(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_popup, HMI_POPUP_NONE);
}

static void hmi_ip_popup_ip_keyboard_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_hmi_field) != 1 || lv_subject_get_int(subject_hmi_ip_static) == 0);
}

static void hmi_ip_popup_set_subject_cb_9(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_popup, HMI_POPUP_NONE);
}

static void hmi_ip_popup_set_subject_cb_10(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_popup, HMI_POPUP_NONE);
}

static void hmi_ip_popup_gateway_keyboard_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_hmi_field) != 2 || lv_subject_get_int(subject_hmi_ip_static) == 0);
}

static void hmi_ip_popup_set_subject_cb_11(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_popup, HMI_POPUP_NONE);
}

static void hmi_ip_popup_set_subject_cb_12(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_popup, HMI_POPUP_NONE);
}

static void hmi_ip_popup_netmask_keyboard_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_hmi_field) != 3 || lv_subject_get_int(subject_hmi_ip_static) == 0);
}

static void hmi_ip_popup_set_subject_cb_13(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_popup, HMI_POPUP_NONE);
}

static void hmi_ip_popup_set_subject_cb_14(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_popup, HMI_POPUP_NONE);
}

static void hmi_ip_popup_dns_keyboard_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_hmi_field) != 4 || lv_subject_get_int(subject_hmi_ip_static) == 0);
}

static void hmi_ip_popup_set_subject_cb_15(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_popup, HMI_POPUP_NONE);
}

static void hmi_ip_popup_set_subject_cb_16(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_popup, HMI_POPUP_NONE);
}

