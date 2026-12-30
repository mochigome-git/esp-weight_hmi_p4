/**
 * @file hmi_main_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "hmi_main_gen.h"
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

static void hmi_main_wifi_icon_level_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void hmi_main_set_subject_cb(lv_event_t * e);
static void hmi_main_hmi_lot_popup_0_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * hmi_main_create(void)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if LVGL_UI_PROJECT_CHECK_COMPILE_TARGET(LVGL_UI_PROJECT_TARGET_ALL)
    if (lvgl_ui_project_check_target(LVGL_UI_PROJECT_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(NULL);
        lv_obj_set_name_static(lv_obj_0, "hmi_main_#");
        lv_obj_set_scrollable(lv_obj_0, false);

        lv_obj_add_style(lv_obj_0, &hmi_style_screen, 0);
        lv_obj_t * lv_obj_1 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_1, 1280);
        lv_obj_set_height(lv_obj_1, 44);
        lv_obj_set_align(lv_obj_1, LV_ALIGN_TOP_LEFT);
        lv_obj_set_style_bg_color(lv_obj_1, COLOR_DARK_PANEL, 0);
        lv_obj_set_style_border_width(lv_obj_1, 0, 0);
        lv_obj_set_style_radius(lv_obj_1, 0, 0);
        lv_obj_set_style_pad_hor(lv_obj_1, HMI_PAD, 0);
        lv_obj_set_style_pad_ver(lv_obj_1, 0, 0);
        lv_obj_set_scrollable(lv_obj_1, false);
        lv_obj_t * device_lbl = lv_label_create(lv_obj_1);
        lv_obj_set_name(device_lbl, "device_lbl");
        lv_label_set_text(device_lbl, "p4-scale-01");
        lv_obj_set_width(device_lbl, 320);
        lv_label_set_long_mode(device_lbl, LV_LABEL_LONG_MODE_CLIP);
        lv_obj_set_align(device_lbl, LV_ALIGN_LEFT_MID);
        lv_obj_add_style(device_lbl, &hmi_style_caption, 0);

        lv_obj_t * clock_lbl = lv_label_create(lv_obj_1);
        lv_obj_set_name(clock_lbl, "clock_lbl");
        lv_label_set_text(clock_lbl, "09:41:00");
        lv_obj_set_width(clock_lbl, 110);
        lv_obj_set_style_text_align(clock_lbl, LV_TEXT_ALIGN_RIGHT, 0);
        lv_obj_set_align(clock_lbl, LV_ALIGN_RIGHT_MID);
        lv_obj_add_style(clock_lbl, &hmi_style_caption, 0);

        lv_obj_t * lv_obj_2 = lv_obj_create(lv_obj_1);
        lv_obj_set_width(lv_obj_2, LV_SIZE_CONTENT);
        lv_obj_set_height(lv_obj_2, 44);
        lv_obj_set_align(lv_obj_2, LV_ALIGN_RIGHT_MID);
        lv_obj_set_x(lv_obj_2, -88);
        lv_obj_set_flex_flow(lv_obj_2, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_main_place(lv_obj_2, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_flex_cross_place(lv_obj_2, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_flex_track_place(lv_obj_2, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_pad_column(lv_obj_2, 8, 0);
        lv_obj_set_scrollable(lv_obj_2, false);
        lv_obj_add_style(lv_obj_2, &hmi_style_clear, 0);
        lv_obj_t * wifi_icon = hmi_wifi_icon_create(lv_obj_2, lv_subject_get_int(subject_hmi_wifi_level), HMI_COLOR_PASS);
        lv_obj_set_name(wifi_icon, "wifi_icon");
        lv_subject_add_observer_obj(subject_hmi_wifi_level, hmi_main_wifi_icon_level_binding_cb, wifi_icon, NULL);

        lv_obj_t * mqtt_lbl = lv_label_create(lv_obj_2);
        lv_obj_set_name(mqtt_lbl, "mqtt_lbl");
        lv_label_set_text(mqtt_lbl, "MQTT");
        lv_obj_set_style_text_font(mqtt_lbl, hmi_font_16, 0);
        lv_obj_set_style_text_color(mqtt_lbl, HMI_COLOR_PASS, 0);

        lv_obj_t * lv_obj_3 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_3, 280);
        lv_obj_set_height(lv_obj_3, 756);
        lv_obj_set_align(lv_obj_3, LV_ALIGN_TOP_RIGHT);
        lv_obj_set_y(lv_obj_3, 44);
        lv_obj_set_flex_flow(lv_obj_3, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_flex_main_place(lv_obj_3, LV_FLEX_ALIGN_START, 0);
        lv_obj_set_style_flex_cross_place(lv_obj_3, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_flex_track_place(lv_obj_3, LV_FLEX_ALIGN_START, 0);
        lv_obj_set_style_pad_row(lv_obj_3, HMI_PAD_S, 0);
        lv_obj_set_scrollable(lv_obj_3, false);
        lv_obj_add_style(lv_obj_3, &hmi_style_area, 0);
        lv_obj_t * lv_label_0 = lv_label_create(lv_obj_3);
        lv_label_set_text(lv_label_0, "select model");
        lv_label_set_translation_tag(lv_label_0, "main_select_model");
        lv_obj_add_style(lv_label_0, &hmi_style_caption, 0);

        lv_obj_t * model_dropdown = dropdown_create(lv_obj_3, "200g sachet\n500g pouch\n1kg bag", 0, subject_hmi_model);
        lv_obj_set_name(model_dropdown, "model_dropdown");
        lv_obj_set_width(model_dropdown, lv_pct(100));
        lv_obj_set_style_pad_ver(model_dropdown, 12, 0);
        lv_obj_set_style_text_font(model_dropdown, hmi_font_14, 0);
        lv_obj_add_event_cb(model_dropdown, hmi_main_on_model_picked, LV_EVENT_VALUE_CHANGED, NULL);

        lv_obj_t * model_field = hmi_field_create(lv_obj_3, "model", "main_field_model", "200g sachet");
        lv_obj_set_name(model_field, "model_field");

        lv_obj_t * upper_field = hmi_field_create(lv_obj_3, "upper", "main_field_upper", "205.0");
        lv_obj_set_name(upper_field, "upper_field");

        lv_obj_t * standard_field = hmi_field_create(lv_obj_3, "standard", "main_field_std", "200.0");
        lv_obj_set_name(standard_field, "standard_field");

        lv_obj_t * lower_field = hmi_field_create(lv_obj_3, "lower", "main_field_lower", "195.0");
        lv_obj_set_name(lower_field, "lower_field");

        lv_obj_t * lv_obj_4 = lv_obj_create(lv_obj_3);
        lv_obj_set_width(lv_obj_4, lv_pct(100));
        lv_obj_set_height(lv_obj_4, 4);
        lv_obj_set_scrollable(lv_obj_4, false);
        lv_obj_add_style(lv_obj_4, &hmi_style_clear, 0);

        lv_obj_t * lv_obj_5 = lv_obj_create(lv_obj_3);
        lv_obj_set_width(lv_obj_5, lv_pct(100));
        lv_obj_set_height(lv_obj_5, 48);
        lv_obj_set_flex_flow(lv_obj_5, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_pad_column(lv_obj_5, HMI_PAD_S, 0);
        lv_obj_set_scrollable(lv_obj_5, false);
        lv_obj_add_style(lv_obj_5, &hmi_style_clear, 0);
        lv_obj_t * button_0 = button_create(lv_obj_5, "models", "main_btn_models", hmi_font_14, icon_menu, HMI_COLOR_PANEL_ALT, COLOR_ACCENT_TEXT, RADIUS_DEFAULT);
        lv_obj_set_height(button_0, 48);
        lv_obj_set_flex_grow(button_0, 1);
        lv_obj_add_screen_create_event(button_0, LV_EVENT_CLICKED, hmi_models_create, LV_SCREEN_LOAD_ANIM_NONE, 0, 0);

        lv_obj_t * button_1 = button_create(lv_obj_5, "setup", "main_btn_setup", hmi_font_14, icon_settings, HMI_COLOR_PANEL_ALT, COLOR_ACCENT_TEXT, RADIUS_DEFAULT);
        lv_obj_set_height(button_1, 48);
        lv_obj_set_flex_grow(button_1, 1);
        lv_obj_add_screen_create_event(button_1, LV_EVENT_CLICKED, hmi_settings_create, LV_SCREEN_LOAD_ANIM_NONE, 0, 0);

        lv_obj_t * runstop_btn = button_create(lv_obj_3, "READY", "main_btn_ready", hmi_font_28, NULL, HMI_COLOR_PASS_DARK, COLOR_ACCENT_TEXT, RADIUS_DEFAULT);
        lv_obj_set_name(runstop_btn, "runstop_btn");
        lv_obj_set_width(runstop_btn, lv_pct(100));
        lv_obj_set_height(runstop_btn, 64);
        lv_obj_add_event_cb(runstop_btn, hmi_main_on_runstop_btn, LV_EVENT_CLICKED, NULL);

        lv_obj_t * lv_obj_6 = lv_obj_create(lv_obj_3);
        lv_obj_set_width(lv_obj_6, lv_pct(100));
        lv_obj_set_flex_grow(lv_obj_6, 1);
        lv_obj_set_clickable(lv_obj_6, false);
        lv_obj_set_scrollable(lv_obj_6, false);
        lv_obj_add_style(lv_obj_6, &hmi_style_clear, 0);

        lv_obj_t * lv_obj_7 = lv_obj_create(lv_obj_3);
        lv_obj_set_width(lv_obj_7, lv_pct(100));
        lv_obj_set_height(lv_obj_7, 76);
        lv_obj_set_style_pad_hor(lv_obj_7, 10, 0);
        lv_obj_set_style_pad_ver(lv_obj_7, 6, 0);
        lv_obj_set_style_border_side(lv_obj_7, LV_BORDER_SIDE_LEFT, 0);
        lv_obj_set_style_border_width(lv_obj_7, 4, 0);
        lv_obj_set_style_border_color(lv_obj_7, HMI_COLOR_LOW, 0);
        lv_obj_set_scrollable(lv_obj_7, false);
        lv_obj_add_style(lv_obj_7, &hmi_style_card, 0);
        lv_obj_t * lv_label_1 = lv_label_create(lv_obj_7);
        lv_label_set_text(lv_label_1, "current lot");
        lv_label_set_translation_tag(lv_label_1, "main_lot_current");
        lv_obj_set_align(lv_label_1, LV_ALIGN_TOP_LEFT);
        lv_obj_add_style(lv_label_1, &hmi_style_caption, 0);

        lv_obj_t * lot_since_lbl = lv_label_create(lv_obj_7);
        lv_obj_set_name(lot_since_lbl, "lot_since_lbl");
        lv_label_set_text(lot_since_lbl, "since 09:36");
        lv_label_set_translation_tag(lot_since_lbl, "sample_lot_since");
        lv_obj_set_align(lot_since_lbl, LV_ALIGN_TOP_RIGHT);
        lv_obj_add_style(lot_since_lbl, &hmi_style_caption, 0);

        lv_obj_t * lot_val_lbl = lv_label_create(lv_obj_7);
        lv_obj_set_name(lot_val_lbl, "lot_val_lbl");
        lv_label_set_text(lot_val_lbl, "#3");
        lv_obj_set_align(lot_val_lbl, LV_ALIGN_BOTTOM_LEFT);
        lv_obj_set_style_text_font(lot_val_lbl, hmi_font_28, 0);
        lv_obj_set_style_text_color(lot_val_lbl, COLOR_DARK_TEXT, 0);

        lv_obj_t * newlot_btn = button_create(lv_obj_3, "NEW LOT", "main_btn_new_lot", hmi_font_28, NULL, HMI_COLOR_LOW_DARK, COLOR_ACCENT_TEXT, RADIUS_DEFAULT);
        lv_obj_set_name(newlot_btn, "newlot_btn");
        lv_obj_set_width(newlot_btn, lv_pct(100));
        lv_obj_set_height(newlot_btn, 64);
        lv_obj_add_event_cb(newlot_btn, hmi_main_set_subject_cb, LV_EVENT_CLICKED, NULL);
        lv_obj_add_event_cb(newlot_btn, hmi_main_on_newlot_btn, LV_EVENT_CLICKED, NULL);

        lv_obj_t * weight_card = lv_obj_create(lv_obj_0);
        lv_obj_set_name(weight_card, "weight_card");
        lv_obj_set_width(weight_card, 976);
        lv_obj_set_height(weight_card, 732);
        lv_obj_set_align(weight_card, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(weight_card, HMI_PAD);
        lv_obj_set_y(weight_card, 56);
        lv_obj_set_style_radius(weight_card, RADIUS_DEFAULT, 0);
        lv_obj_set_style_pad_all(weight_card, 20, 0);
        lv_obj_set_scrollable(weight_card, false);
        lv_obj_add_style(weight_card, &hmi_style_card, 0);
        lv_obj_t * lv_obj_8 = lv_obj_create(weight_card);
        lv_obj_set_width(lv_obj_8, 240);
        lv_obj_set_height(lv_obj_8, 32);
        lv_obj_set_align(lv_obj_8, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(lv_obj_8, 14);
        lv_obj_set_y(lv_obj_8, 14);
        lv_obj_set_style_bg_color(lv_obj_8, lv_color_hex(0x000000), 0);
        lv_obj_set_style_bg_opa(lv_obj_8, (255 * 40 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_8, 0, 0);
        lv_obj_set_style_radius(lv_obj_8, 16, 0);
        lv_obj_set_style_pad_all(lv_obj_8, 0, 0);
        lv_obj_set_scrollable(lv_obj_8, false);
        lv_obj_t * status_lbl = lv_label_create(lv_obj_8);
        lv_obj_set_name(status_lbl, "status_lbl");
        lv_label_set_text(status_lbl, "IDLE | model loaded");
        lv_label_set_translation_tag(status_lbl, "main_status_idle_model");
        lv_obj_set_align(status_lbl, LV_ALIGN_CENTER);
        lv_obj_set_style_text_font(status_lbl, hmi_font_14, 0);
        lv_obj_set_style_text_color(status_lbl, COLOR_DARK_TEXT, 0);

        lv_obj_t * lv_obj_9 = lv_obj_create(weight_card);
        lv_obj_set_width(lv_obj_9, LV_SIZE_CONTENT);
        lv_obj_set_height(lv_obj_9, 40);
        lv_obj_set_align(lv_obj_9, LV_ALIGN_TOP_RIGHT);
        lv_obj_set_x(lv_obj_9, -14);
        lv_obj_set_y(lv_obj_9, 10);
        lv_obj_set_style_bg_color(lv_obj_9, lv_color_hex(0x000000), 0);
        lv_obj_set_style_bg_opa(lv_obj_9, (255 * 40 / 100), 0);
        lv_obj_set_style_border_side(lv_obj_9, LV_BORDER_SIDE_LEFT, 0);
        lv_obj_set_style_border_width(lv_obj_9, 4, 0);
        lv_obj_set_style_border_color(lv_obj_9, HMI_COLOR_PASS, 0);
        lv_obj_set_style_radius(lv_obj_9, RADIUS_DEFAULT, 0);
        lv_obj_set_style_pad_hor(lv_obj_9, 14, 0);
        lv_obj_set_style_pad_ver(lv_obj_9, 0, 0);
        lv_obj_set_clickable(lv_obj_9, false);
        lv_obj_set_scrollable(lv_obj_9, false);
        lv_obj_t * pass_count_lbl = lv_label_create(lv_obj_9);
        lv_obj_set_name(pass_count_lbl, "pass_count_lbl");
        lv_label_set_text(pass_count_lbl, "PASS  123");
        lv_label_set_translation_tag(pass_count_lbl, "sample_pass_count");
        lv_obj_set_align(pass_count_lbl, LV_ALIGN_CENTER);
        lv_obj_set_style_text_font(pass_count_lbl, hmi_font_18, 0);
        lv_obj_set_style_text_color(pass_count_lbl, COLOR_DARK_TEXT, 0);

        lv_obj_t * weight_lbl = lv_label_create(weight_card);
        lv_obj_set_name(weight_lbl, "weight_lbl");
        lv_label_set_text(weight_lbl, "200.0");
        lv_obj_set_align(weight_lbl, LV_ALIGN_CENTER);
        lv_obj_set_style_text_font(weight_lbl, hmi_font_weight, 0);
        lv_obj_set_style_text_color(weight_lbl, COLOR_DARK_TEXT, 0);

        lv_obj_t * unit_lbl = lv_label_create(weight_card);
        lv_obj_set_name(unit_lbl, "unit_lbl");
        lv_label_set_text(unit_lbl, "g");
        lv_obj_set_align(unit_lbl, LV_ALIGN_CENTER);
        lv_obj_set_y(unit_lbl, 149);
        lv_obj_set_style_text_font(unit_lbl, hmi_font_28, 0);
        lv_obj_set_style_text_color(unit_lbl, HMI_COLOR_TEXT_MUTED, 0);

        lv_obj_t * alert_banner = lv_obj_create(weight_card);
        lv_obj_set_name(alert_banner, "alert_banner");
        lv_obj_set_width(alert_banner, lv_pct(94));
        lv_obj_set_height(alert_banner, 50);
        lv_obj_set_align(alert_banner, LV_ALIGN_BOTTOM_MID);
        lv_obj_set_y(alert_banner, -10);
        lv_obj_set_hidden(alert_banner, true);
        lv_obj_set_style_bg_color(alert_banner, lv_color_hex(0x000000), 0);
        lv_obj_set_style_bg_opa(alert_banner, (255 * 60 / 100), 0);
        lv_obj_set_style_border_width(alert_banner, 0, 0);
        lv_obj_set_style_radius(alert_banner, RADIUS_DEFAULT, 0);
        lv_obj_set_style_pad_hor(alert_banner, 14, 0);
        lv_obj_set_style_pad_ver(alert_banner, 8, 0);
        lv_obj_set_scrollable(alert_banner, false);
        lv_obj_t * alert_lbl = lv_label_create(alert_banner);
        lv_obj_set_name(alert_lbl, "alert_lbl");
        lv_label_set_text(alert_lbl, "Reading exceeds upper limit (205.0)");
        lv_label_set_translation_tag(alert_lbl, "sample_alert");
        lv_obj_set_align(alert_lbl, LV_ALIGN_LEFT_MID);
        lv_obj_set_style_text_font(alert_lbl, hmi_font_18, 0);
        lv_obj_set_style_text_color(alert_lbl, COLOR_DARK_TEXT, 0);

        lv_obj_t * button_2 = button_create(alert_banner, "dismiss", "main_btn_dismiss", hmi_font_14, NULL, lv_color_hex(0x555555), COLOR_ACCENT_TEXT, RADIUS_DEFAULT);
        lv_obj_set_width(button_2, 100);
        lv_obj_set_height(button_2, 32);
        lv_obj_set_align(button_2, LV_ALIGN_RIGHT_MID);
        lv_obj_add_event_cb(button_2, hmi_main_on_alert_dismiss, LV_EVENT_CLICKED, NULL);

        lv_obj_t * hmi_lot_popup_0 = hmi_lot_popup_create(lv_obj_0);
        lv_subject_add_observer_obj(subject_hmi_popup, hmi_main_hmi_lot_popup_0_hidden_binding_cb, hmi_lot_popup_0, NULL);

        lv_obj_add_event_cb(lv_obj_0, hmi_main_on_screen_load, LV_EVENT_SCREEN_LOADED, NULL);

        the_root = lv_obj_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void hmi_main_wifi_icon_level_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    hmi_wifi_icon_set_level(obj, lv_subject_get_int(subject_hmi_wifi_level));
}

static void hmi_main_set_subject_cb(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_popup, HMI_POPUP_LOT);
}

static void hmi_main_hmi_lot_popup_0_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_hmi_popup) != HMI_POPUP_LOT);
}

