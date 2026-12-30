/**
 * @file hmi_stability_popup_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "hmi_stability_popup_gen.h"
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

static void hmi_stability_popup_set_subject_cb(lv_event_t * e);
static void hmi_stability_popup_button_0_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void hmi_stability_popup_set_subject_cb_2(lv_event_t * e);
static void hmi_stability_popup_set_subject_cb_3(lv_event_t * e);
static void hmi_stability_popup_button_1_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void hmi_stability_popup_set_subject_cb_4(lv_event_t * e);
static void hmi_stability_popup_set_subject_cb_5(lv_event_t * e);
static void hmi_stability_popup_button_2_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void hmi_stability_popup_set_subject_cb_6(lv_event_t * e);
static void hmi_stability_popup_set_subject_cb_7(lv_event_t * e);
static void hmi_stability_popup_button_3_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void hmi_stability_popup_set_subject_cb_8(lv_event_t * e);
static void hmi_stability_popup_set_subject_cb_9(lv_event_t * e);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * hmi_stability_popup_create(lv_obj_t * parent)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if LVGL_UI_PROJECT_CHECK_COMPILE_TARGET(LVGL_UI_PROJECT_TARGET_ALL)
    if (lvgl_ui_project_check_target(LVGL_UI_PROJECT_TARGET_ALL)) {
        lv_obj_t * hmi_overlay_0 = hmi_overlay_create(parent);
        lv_obj_set_name_static(hmi_overlay_0, "hmi_stability_popup_#");
        lv_obj_set_style_bg_opa(hmi_overlay_0, (255 * 40 / 100), 0);

        lv_obj_add_event_cb(hmi_overlay_0, hmi_stability_popup_set_subject_cb, LV_EVENT_CLICKED, NULL);
        lv_obj_t * lv_obj_0 = lv_obj_create(hmi_overlay_0);
        lv_obj_set_width(lv_obj_0, 625);
        lv_obj_set_height(lv_obj_0, 216);
        lv_obj_set_x(lv_obj_0, 631);
        lv_obj_set_y(lv_obj_0, 419);
        lv_obj_set_flex_flow(lv_obj_0, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_pad_all(lv_obj_0, 4, 0);
        lv_obj_set_style_pad_row(lv_obj_0, 4, 0);
        lv_obj_set_scrollable(lv_obj_0, false);
        lv_obj_add_style(lv_obj_0, &hmi_style_card, 0);
        lv_obj_t * button_0 = button_create(lv_obj_0, "3 samples", "settings_stab_3", hmi_font_18, NULL, COLOR_ACCENT, COLOR_ACCENT_TEXT, RADIUS_DEFAULT);
        lv_obj_set_width(button_0, lv_pct(100));
        lv_obj_set_height(button_0, 48);
        lv_subject_add_observer_obj(subject_hmi_stability, hmi_stability_popup_button_0_style_bg_color_binding_cb, button_0, NULL);
        lv_obj_add_event_cb(button_0, hmi_stability_popup_set_subject_cb_2, LV_EVENT_CLICKED, NULL);
        lv_obj_add_event_cb(button_0, hmi_stability_popup_set_subject_cb_3, LV_EVENT_CLICKED, NULL);
        lv_obj_add_event_cb(button_0, hmi_settings_on_stability_option, LV_EVENT_CLICKED, "0");

        lv_obj_t * button_1 = button_create(lv_obj_0, "5 samples", "settings_stab_5", hmi_font_18, NULL, COLOR_ACCENT, COLOR_ACCENT_TEXT, RADIUS_DEFAULT);
        lv_obj_set_width(button_1, lv_pct(100));
        lv_obj_set_height(button_1, 48);
        lv_subject_add_observer_obj(subject_hmi_stability, hmi_stability_popup_button_1_style_bg_color_binding_cb, button_1, NULL);
        lv_obj_add_event_cb(button_1, hmi_stability_popup_set_subject_cb_4, LV_EVENT_CLICKED, NULL);
        lv_obj_add_event_cb(button_1, hmi_stability_popup_set_subject_cb_5, LV_EVENT_CLICKED, NULL);
        lv_obj_add_event_cb(button_1, hmi_settings_on_stability_option, LV_EVENT_CLICKED, "1");

        lv_obj_t * button_2 = button_create(lv_obj_0, "7 samples", "settings_stab_7", hmi_font_18, NULL, COLOR_ACCENT, COLOR_ACCENT_TEXT, RADIUS_DEFAULT);
        lv_obj_set_width(button_2, lv_pct(100));
        lv_obj_set_height(button_2, 48);
        lv_subject_add_observer_obj(subject_hmi_stability, hmi_stability_popup_button_2_style_bg_color_binding_cb, button_2, NULL);
        lv_obj_add_event_cb(button_2, hmi_stability_popup_set_subject_cb_6, LV_EVENT_CLICKED, NULL);
        lv_obj_add_event_cb(button_2, hmi_stability_popup_set_subject_cb_7, LV_EVENT_CLICKED, NULL);
        lv_obj_add_event_cb(button_2, hmi_settings_on_stability_option, LV_EVENT_CLICKED, "2");

        lv_obj_t * button_3 = button_create(lv_obj_0, "10 samples", "settings_stab_10", hmi_font_18, NULL, COLOR_ACCENT, COLOR_ACCENT_TEXT, RADIUS_DEFAULT);
        lv_obj_set_width(button_3, lv_pct(100));
        lv_obj_set_height(button_3, 48);
        lv_subject_add_observer_obj(subject_hmi_stability, hmi_stability_popup_button_3_style_bg_color_binding_cb, button_3, NULL);
        lv_obj_add_event_cb(button_3, hmi_stability_popup_set_subject_cb_8, LV_EVENT_CLICKED, NULL);
        lv_obj_add_event_cb(button_3, hmi_stability_popup_set_subject_cb_9, LV_EVENT_CLICKED, NULL);
        lv_obj_add_event_cb(button_3, hmi_settings_on_stability_option, LV_EVENT_CLICKED, "3");

        the_root = hmi_overlay_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void hmi_stability_popup_set_subject_cb(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_popup, HMI_POPUP_NONE);
}

static void hmi_stability_popup_button_0_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_bg_color(obj, lv_subject_get_int(subject_hmi_stability) == 0 ? COLOR_ACCENT : HMI_COLOR_PANEL_ALT, 0);
}

static void hmi_stability_popup_set_subject_cb_2(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_stability, 0);
}

static void hmi_stability_popup_set_subject_cb_3(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_popup, HMI_POPUP_NONE);
}

static void hmi_stability_popup_button_1_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_bg_color(obj, lv_subject_get_int(subject_hmi_stability) == 1 ? COLOR_ACCENT : HMI_COLOR_PANEL_ALT, 0);
}

static void hmi_stability_popup_set_subject_cb_4(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_stability, 1);
}

static void hmi_stability_popup_set_subject_cb_5(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_popup, HMI_POPUP_NONE);
}

static void hmi_stability_popup_button_2_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_bg_color(obj, lv_subject_get_int(subject_hmi_stability) == 2 ? COLOR_ACCENT : HMI_COLOR_PANEL_ALT, 0);
}

static void hmi_stability_popup_set_subject_cb_6(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_stability, 2);
}

static void hmi_stability_popup_set_subject_cb_7(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_popup, HMI_POPUP_NONE);
}

static void hmi_stability_popup_button_3_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_bg_color(obj, lv_subject_get_int(subject_hmi_stability) == 3 ? COLOR_ACCENT : HMI_COLOR_PANEL_ALT, 0);
}

static void hmi_stability_popup_set_subject_cb_8(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_stability, 3);
}

static void hmi_stability_popup_set_subject_cb_9(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_popup, HMI_POPUP_NONE);
}

