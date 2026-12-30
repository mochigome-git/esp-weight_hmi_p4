/**
 * @file hmi_settings_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "hmi_settings_gen.h"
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

static void hmi_settings_set_subject_cb(lv_event_t * e);
static void hmi_settings_set_subject_cb_2(lv_event_t * e);
static void hmi_settings_set_subject_cb_3(lv_event_t * e);
static void hmi_settings_set_subject_cb_4(lv_event_t * e);
static void hmi_settings_set_subject_cb_5(lv_event_t * e);
static void hmi_settings_set_subject_cb_6(lv_event_t * e);
static void hmi_settings_set_subject_cb_7(lv_event_t * e);
static void hmi_settings_set_subject_cb_8(lv_event_t * e);
static void hmi_settings_hmi_unit_popup_0_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void hmi_settings_hmi_decimal_popup_0_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void hmi_settings_hmi_stability_popup_0_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void hmi_settings_hmi_audio_popup_0_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void hmi_settings_hmi_device_popup_0_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void hmi_settings_hmi_tenant_popup_0_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * hmi_settings_create(void)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if LVGL_UI_PROJECT_CHECK_COMPILE_TARGET(LVGL_UI_PROJECT_TARGET_ALL)
    if (lvgl_ui_project_check_target(LVGL_UI_PROJECT_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(NULL);
        lv_obj_set_name_static(lv_obj_0, "hmi_settings_#");
        lv_obj_set_scrollable(lv_obj_0, false);

        lv_obj_add_style(lv_obj_0, &hmi_style_screen, 0);
        lv_obj_t * hmi_topbar_0 = hmi_topbar_create(lv_obj_0, "Settings", "settings_title");
        lv_obj_t * button_0 = button_create(hmi_topbar_0, "back", "settings_back", hmi_font_14, icon_chevron_left, HMI_COLOR_PANEL_ALT, COLOR_ACCENT_TEXT, RADIUS_DEFAULT);
        lv_obj_set_width(button_0, 120);
        lv_obj_set_align(button_0, LV_ALIGN_LEFT_MID);
        lv_obj_set_height(button_0, 40);
        lv_obj_add_screen_create_event(button_0, LV_EVENT_CLICKED, hmi_main_create, LV_SCREEN_LOAD_ANIM_NONE, 0, 0);

        lv_obj_t * version_lbl = lv_label_create(hmi_topbar_0);
        lv_obj_set_name(version_lbl, "version_lbl");
        lv_label_set_text(version_lbl, "v1.0.4");
        lv_obj_set_align(version_lbl, LV_ALIGN_RIGHT_MID);
        lv_obj_add_style(version_lbl, &hmi_style_caption, 0);

        lv_obj_t * lv_obj_1 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_1, 1280);
        lv_obj_set_height(lv_obj_1, 740);
        lv_obj_set_y(lv_obj_1, 60);
        lv_obj_set_style_layout(lv_obj_1, LV_LAYOUT_GRID, 0);
        static const int32_t lv_obj_1_style_grid_column_dsc_array_0[] = {LV_GRID_FR(1), LV_GRID_FR(1), LV_GRID_TEMPLATE_LAST};
        lv_obj_set_style_grid_column_dsc_array(lv_obj_1, lv_obj_1_style_grid_column_dsc_array_0, 0);
        static const int32_t lv_obj_1_style_grid_row_dsc_array_0[] = {LV_GRID_FR(1), LV_GRID_FR(1), LV_GRID_FR(1), LV_GRID_FR(1), LV_GRID_FR(1), LV_GRID_FR(1), LV_GRID_TEMPLATE_LAST};
        lv_obj_set_style_grid_row_dsc_array(lv_obj_1, lv_obj_1_style_grid_row_dsc_array_0, 0);
        lv_obj_set_style_pad_gap(lv_obj_1, HMI_PAD_S, 0);
        lv_obj_set_scrollable(lv_obj_1, false);
        lv_obj_add_style(lv_obj_1, &hmi_style_area, 0);
        lv_obj_t * wifi_card = hmi_setting_card_create(lv_obj_1, "WiFi", "settings_wifi", "OfficeWiFi | connected", "sample_wifi_value", false);
        lv_obj_set_name(wifi_card, "wifi_card");
        lv_obj_set_style_grid_cell_column_pos(wifi_card, 0, 0);
        lv_obj_set_style_grid_cell_row_pos(wifi_card, 0, 0);
        lv_obj_add_screen_create_event(wifi_card, LV_EVENT_CLICKED, hmi_wifi_create, LV_SCREEN_LOAD_ANIM_NONE, 0, 0);

        lv_obj_t * mqtt_card = hmi_setting_card_create(lv_obj_1, "MQTT broker", "settings_mqtt", "broker.example.com:8883 | connected", "sample_mqtt_value", false);
        lv_obj_set_name(mqtt_card, "mqtt_card");
        lv_obj_set_style_grid_cell_column_pos(mqtt_card, 1, 0);
        lv_obj_set_style_grid_cell_row_pos(mqtt_card, 0, 0);
        lv_obj_add_screen_create_event(mqtt_card, LV_EVENT_CLICKED, hmi_mqtt_create, LV_SCREEN_LOAD_ANIM_NONE, 0, 0);

        lv_obj_t * unit_card = hmi_setting_card_create(lv_obj_1, "Unit", "settings_unit", "g", "", false);
        lv_obj_set_name(unit_card, "unit_card");
        lv_obj_set_style_grid_cell_column_pos(unit_card, 0, 0);
        lv_obj_set_style_grid_cell_row_pos(unit_card, 1, 0);
        lv_obj_add_event_cb(unit_card, hmi_settings_set_subject_cb, LV_EVENT_CLICKED, NULL);
        lv_obj_add_event_cb(unit_card, hmi_settings_on_unit_card, LV_EVENT_CLICKED, NULL);

        lv_obj_t * decimal_card = hmi_setting_card_create(lv_obj_1, "Decimal places", "settings_decimal", "1 decimal", "settings_dec_1", false);
        lv_obj_set_name(decimal_card, "decimal_card");
        lv_obj_set_style_grid_cell_column_pos(decimal_card, 1, 0);
        lv_obj_set_style_grid_cell_row_pos(decimal_card, 1, 0);
        lv_obj_add_event_cb(decimal_card, hmi_settings_set_subject_cb_2, LV_EVENT_CLICKED, NULL);
        lv_obj_add_event_cb(decimal_card, hmi_settings_on_decimal_card, LV_EVENT_CLICKED, NULL);

        lv_obj_t * scale_card = hmi_setting_card_create(lv_obj_1, "Scale", "settings_scale", "baud 9600 | zero 5.0", "", true);
        lv_obj_set_name(scale_card, "scale_card");
        lv_obj_set_style_grid_cell_column_pos(scale_card, 0, 0);
        lv_obj_set_style_grid_cell_row_pos(scale_card, 2, 0);

        lv_obj_t * stability_card = hmi_setting_card_create(lv_obj_1, "Stability", "settings_stability", "5 samples | +-0.5g", "sample_stability_value", false);
        lv_obj_set_name(stability_card, "stability_card");
        lv_obj_set_style_grid_cell_column_pos(stability_card, 1, 0);
        lv_obj_set_style_grid_cell_row_pos(stability_card, 2, 0);
        lv_obj_add_event_cb(stability_card, hmi_settings_set_subject_cb_3, LV_EVENT_CLICKED, NULL);
        lv_obj_add_event_cb(stability_card, hmi_settings_on_stability_card, LV_EVENT_CLICKED, NULL);

        lv_obj_t * audio_card = hmi_setting_card_create(lv_obj_1, "Audio", "settings_audio", "vol 70 | unmuted", "sample_audio_value", false);
        lv_obj_set_name(audio_card, "audio_card");
        lv_obj_set_style_grid_cell_column_pos(audio_card, 0, 0);
        lv_obj_set_style_grid_cell_row_pos(audio_card, 3, 0);
        lv_obj_add_event_cb(audio_card, hmi_settings_set_subject_cb_4, LV_EVENT_CLICKED, NULL);
        lv_obj_add_event_cb(audio_card, hmi_settings_on_audio_card, LV_EVENT_CLICKED, NULL);

        lv_obj_t * device_card = hmi_setting_card_create(lv_obj_1, "Device ID", "settings_device", "p4-scale-01 | D:00000000 | M:00000000", "", false);
        lv_obj_set_name(device_card, "device_card");
        lv_obj_set_style_grid_cell_column_pos(device_card, 1, 0);
        lv_obj_set_style_grid_cell_row_pos(device_card, 3, 0);
        lv_obj_add_event_cb(device_card, hmi_settings_set_subject_cb_5, LV_EVENT_CLICKED, NULL);
        lv_obj_add_event_cb(device_card, hmi_settings_set_subject_cb_6, LV_EVENT_CLICKED, NULL);
        lv_obj_add_event_cb(device_card, hmi_settings_on_device_card, LV_EVENT_CLICKED, NULL);

        lv_obj_t * tenant_card = hmi_setting_card_create(lv_obj_1, "Tenant", "settings_tenant", "gim | tenant-uuid", "", false);
        lv_obj_set_name(tenant_card, "tenant_card");
        lv_obj_set_style_grid_cell_column_pos(tenant_card, 0, 0);
        lv_obj_set_style_grid_cell_row_pos(tenant_card, 4, 0);
        lv_obj_add_event_cb(tenant_card, hmi_settings_set_subject_cb_7, LV_EVENT_CLICKED, NULL);
        lv_obj_add_event_cb(tenant_card, hmi_settings_set_subject_cb_8, LV_EVENT_CLICKED, NULL);
        lv_obj_add_event_cb(tenant_card, hmi_settings_on_tenant_card, LV_EVENT_CLICKED, NULL);

        lv_obj_t * about_card = hmi_setting_card_create(lv_obj_1, "About", "settings_about", "heap 24000kB | up 02:05", "", true);
        lv_obj_set_name(about_card, "about_card");
        lv_obj_set_style_grid_cell_column_pos(about_card, 1, 0);
        lv_obj_set_style_grid_cell_row_pos(about_card, 4, 0);

        lv_obj_t * lv_obj_2 = lv_obj_create(lv_obj_1);
        lv_obj_set_style_pad_hor(lv_obj_2, 16, 0);
        lv_obj_set_style_pad_ver(lv_obj_2, 10, 0);
        lv_obj_set_style_grid_cell_x_align(lv_obj_2, LV_GRID_ALIGN_STRETCH, 0);
        lv_obj_set_style_grid_cell_column_pos(lv_obj_2, 0, 0);
        lv_obj_set_style_grid_cell_column_span(lv_obj_2, 2, 0);
        lv_obj_set_style_grid_cell_y_align(lv_obj_2, LV_GRID_ALIGN_STRETCH, 0);
        lv_obj_set_style_grid_cell_row_pos(lv_obj_2, 5, 0);
        lv_obj_set_scrollable(lv_obj_2, false);
        lv_obj_add_style(lv_obj_2, &hmi_style_card, 0);
        lv_obj_t * lv_label_0 = lv_label_create(lv_obj_2);
        lv_label_set_text(lv_label_0, "Language");
        lv_label_set_translation_tag(lv_label_0, "settings_language");
        lv_obj_set_align(lv_label_0, LV_ALIGN_TOP_LEFT);
        lv_obj_add_style(lv_label_0, &hmi_style_caption, 0);

        lv_obj_t * lv_obj_3 = lv_obj_create(lv_obj_2);
        lv_obj_set_width(lv_obj_3, lv_pct(100));
        lv_obj_set_height(lv_obj_3, 48);
        lv_obj_set_align(lv_obj_3, LV_ALIGN_BOTTOM_LEFT);
        lv_obj_set_flex_flow(lv_obj_3, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_pad_column(lv_obj_3, HMI_PAD_S, 0);
        lv_obj_set_scrollable(lv_obj_3, false);
        lv_obj_add_style(lv_obj_3, &hmi_style_clear, 0);
        lv_obj_t * lang_en_btn = button_create(lv_obj_3, "English", "settings_lang_en", hmi_font_14, NULL, COLOR_ACCENT, COLOR_ACCENT_TEXT, RADIUS_DEFAULT);
        lv_obj_set_name(lang_en_btn, "lang_en_btn");
        lv_obj_set_width(lang_en_btn, 200);
        lv_obj_set_height(lang_en_btn, 48);
        lv_obj_add_event_cb(lang_en_btn, hmi_settings_on_lang_en, LV_EVENT_CLICKED, NULL);

        lv_obj_t * lang_ja_btn = button_create(lv_obj_3, "Japanese", "settings_lang_ja", hmi_font_14, NULL, HMI_COLOR_PANEL_ALT, COLOR_ACCENT_TEXT, RADIUS_DEFAULT);
        lv_obj_set_name(lang_ja_btn, "lang_ja_btn");
        lv_obj_set_width(lang_ja_btn, 200);
        lv_obj_set_height(lang_ja_btn, 48);
        lv_obj_add_event_cb(lang_ja_btn, hmi_settings_on_lang_ja, LV_EVENT_CLICKED, NULL);

        lv_obj_t * hmi_unit_popup_0 = hmi_unit_popup_create(lv_obj_0);
        lv_subject_add_observer_obj(subject_hmi_popup, hmi_settings_hmi_unit_popup_0_hidden_binding_cb, hmi_unit_popup_0, NULL);

        lv_obj_t * hmi_decimal_popup_0 = hmi_decimal_popup_create(lv_obj_0);
        lv_subject_add_observer_obj(subject_hmi_popup, hmi_settings_hmi_decimal_popup_0_hidden_binding_cb, hmi_decimal_popup_0, NULL);

        lv_obj_t * hmi_stability_popup_0 = hmi_stability_popup_create(lv_obj_0);
        lv_subject_add_observer_obj(subject_hmi_popup, hmi_settings_hmi_stability_popup_0_hidden_binding_cb, hmi_stability_popup_0, NULL);

        lv_obj_t * hmi_audio_popup_0 = hmi_audio_popup_create(lv_obj_0);
        lv_subject_add_observer_obj(subject_hmi_popup, hmi_settings_hmi_audio_popup_0_hidden_binding_cb, hmi_audio_popup_0, NULL);

        lv_obj_t * hmi_device_popup_0 = hmi_device_popup_create(lv_obj_0);
        lv_subject_add_observer_obj(subject_hmi_popup, hmi_settings_hmi_device_popup_0_hidden_binding_cb, hmi_device_popup_0, NULL);

        lv_obj_t * hmi_tenant_popup_0 = hmi_tenant_popup_create(lv_obj_0);
        lv_subject_add_observer_obj(subject_hmi_popup, hmi_settings_hmi_tenant_popup_0_hidden_binding_cb, hmi_tenant_popup_0, NULL);

        lv_obj_add_event_cb(lv_obj_0, hmi_settings_on_screen_load, LV_EVENT_SCREEN_LOADED, NULL);
        lv_obj_add_event_cb(lv_obj_0, hmi_settings_on_screen_unload, LV_EVENT_SCREEN_UNLOADED, NULL);

        the_root = lv_obj_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void hmi_settings_set_subject_cb(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_popup, HMI_POPUP_UNIT);
}

static void hmi_settings_set_subject_cb_2(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_popup, HMI_POPUP_DECIMAL);
}

static void hmi_settings_set_subject_cb_3(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_popup, HMI_POPUP_STABILITY);
}

static void hmi_settings_set_subject_cb_4(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_popup, HMI_POPUP_AUDIO);
}

static void hmi_settings_set_subject_cb_5(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_popup, HMI_POPUP_DEVICE);
}

static void hmi_settings_set_subject_cb_6(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_field, 1);
}

static void hmi_settings_set_subject_cb_7(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_popup, HMI_POPUP_TENANT);
}

static void hmi_settings_set_subject_cb_8(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_field, 1);
}

static void hmi_settings_hmi_unit_popup_0_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_hmi_popup) != HMI_POPUP_UNIT);
}

static void hmi_settings_hmi_decimal_popup_0_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_hmi_popup) != HMI_POPUP_DECIMAL);
}

static void hmi_settings_hmi_stability_popup_0_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_hmi_popup) != HMI_POPUP_STABILITY);
}

static void hmi_settings_hmi_audio_popup_0_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_hmi_popup) != HMI_POPUP_AUDIO);
}

static void hmi_settings_hmi_device_popup_0_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_hmi_popup) != HMI_POPUP_DEVICE);
}

static void hmi_settings_hmi_tenant_popup_0_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_hmi_popup) != HMI_POPUP_TENANT);
}

