/**
 * @file hmi_disconnect_popup_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "hmi_disconnect_popup_gen.h"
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

static void hmi_disconnect_popup_set_subject_cb(lv_event_t * e);
static void hmi_disconnect_popup_set_subject_cb_2(lv_event_t * e);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * hmi_disconnect_popup_create(lv_obj_t * parent)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if LVGL_UI_PROJECT_CHECK_COMPILE_TARGET(LVGL_UI_PROJECT_TARGET_ALL)
    if (lvgl_ui_project_check_target(LVGL_UI_PROJECT_TARGET_ALL)) {
        lv_obj_t * hmi_overlay_0 = hmi_overlay_create(parent);
        lv_obj_set_name_static(hmi_overlay_0, "hmi_disconnect_popup_#");

        lv_obj_t * lv_obj_0 = lv_obj_create(hmi_overlay_0);
        lv_obj_set_width(lv_obj_0, 520);
        lv_obj_set_height(lv_obj_0, 200);
        lv_obj_set_align(lv_obj_0, LV_ALIGN_CENTER);
        lv_obj_set_style_pad_all(lv_obj_0, 24, 0);
        lv_obj_set_scrollable(lv_obj_0, false);
        lv_obj_add_style(lv_obj_0, &hmi_style_card, 0);
        lv_obj_t * lv_label_0 = lv_label_create(lv_obj_0);
        lv_label_set_text(lv_label_0, "Disconnect WiFi? Readings will not be sent until you reconnect.");
        lv_label_set_translation_tag(lv_label_0, "wifi_disconnect_confirm");
        lv_obj_set_width(lv_label_0, lv_pct(100));
        lv_obj_set_align(lv_label_0, LV_ALIGN_TOP_LEFT);
        lv_obj_set_style_text_font(lv_label_0, hmi_font_18, 0);
        lv_obj_set_style_text_color(lv_label_0, COLOR_DARK_TEXT, 0);

        lv_obj_t * button_0 = button_create(lv_obj_0, "Cancel", "edit_cancel", hmi_font_18, NULL, HMI_COLOR_PANEL_ALT, COLOR_ACCENT_TEXT, RADIUS_DEFAULT);
        lv_obj_set_width(button_0, 200);
        lv_obj_set_height(button_0, 56);
        lv_obj_set_align(button_0, LV_ALIGN_BOTTOM_LEFT);
        lv_obj_add_event_cb(button_0, hmi_disconnect_popup_set_subject_cb, LV_EVENT_CLICKED, NULL);

        lv_obj_t * button_1 = button_create(lv_obj_0, "Disconnect", "wifi_disconnect", hmi_font_18, NULL, HMI_COLOR_HIGH_DARK, COLOR_ACCENT_TEXT, RADIUS_DEFAULT);
        lv_obj_set_width(button_1, 200);
        lv_obj_set_height(button_1, 56);
        lv_obj_set_align(button_1, LV_ALIGN_BOTTOM_RIGHT);
        lv_obj_add_event_cb(button_1, hmi_disconnect_popup_set_subject_cb_2, LV_EVENT_CLICKED, NULL);
        lv_obj_add_event_cb(button_1, hmi_wifi_on_disconnect_confirm, LV_EVENT_CLICKED, NULL);

        the_root = hmi_overlay_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void hmi_disconnect_popup_set_subject_cb(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_popup, HMI_POPUP_NONE);
}

static void hmi_disconnect_popup_set_subject_cb_2(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_popup, HMI_POPUP_NONE);
}

