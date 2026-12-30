/**
 * @file hmi_audio_popup_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "hmi_audio_popup_gen.h"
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

static void hmi_audio_popup_set_subject_cb(lv_event_t * e);
static void hmi_audio_popup_mute_btn_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void hmi_audio_popup_set_subject_cb_2(lv_event_t * e);
static void hmi_audio_popup_unmute_btn_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void hmi_audio_popup_set_subject_cb_3(lv_event_t * e);
static void hmi_audio_popup_set_subject_cb_4(lv_event_t * e);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * hmi_audio_popup_create(lv_obj_t * parent)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if LVGL_UI_PROJECT_CHECK_COMPILE_TARGET(LVGL_UI_PROJECT_TARGET_ALL)
    if (lvgl_ui_project_check_target(LVGL_UI_PROJECT_TARGET_ALL)) {
        lv_obj_t * hmi_overlay_0 = hmi_overlay_create(parent);
        lv_obj_set_name_static(hmi_overlay_0, "hmi_audio_popup_#");

        lv_obj_add_event_cb(hmi_overlay_0, hmi_audio_popup_set_subject_cb, LV_EVENT_CLICKED, NULL);
        lv_obj_t * lv_obj_0 = lv_obj_create(hmi_overlay_0);
        lv_obj_set_width(lv_obj_0, 600);
        lv_obj_set_height(lv_obj_0, 280);
        lv_obj_set_align(lv_obj_0, LV_ALIGN_CENTER);
        lv_obj_set_style_pad_all(lv_obj_0, HMI_PAD, 0);
        lv_obj_set_scrollable(lv_obj_0, false);
        lv_obj_add_style(lv_obj_0, &hmi_style_card, 0);
        lv_obj_t * lv_label_0 = lv_label_create(lv_obj_0);
        lv_label_set_text(lv_label_0, "Audio");
        lv_label_set_translation_tag(lv_label_0, "settings_audio");
        lv_obj_set_align(lv_label_0, LV_ALIGN_TOP_LEFT);
        lv_obj_set_style_text_font(lv_label_0, hmi_font_28, 0);
        lv_obj_set_style_text_color(lv_label_0, COLOR_DARK_TEXT, 0);

        lv_obj_t * volume_lbl = lv_label_create(lv_obj_0);
        lv_obj_set_name(volume_lbl, "volume_lbl");
        lv_label_bind_text(volume_lbl, subject_hmi_volume, "%d%%");
        lv_obj_set_align(volume_lbl, LV_ALIGN_TOP_RIGHT);
        lv_obj_set_style_text_font(volume_lbl, hmi_font_28, 0);
        lv_obj_set_style_text_color(volume_lbl, COLOR_ACCENT, 0);

        lv_obj_t * volume_slider = slider_create(lv_obj_0, subject_hmi_volume, 0, 100, COLOR_ACCENT);
        lv_obj_set_name(volume_slider, "volume_slider");
        lv_obj_set_width(volume_slider, 528);
        lv_obj_set_height(volume_slider, 24);
        lv_obj_set_align(volume_slider, LV_ALIGN_TOP_MID);
        lv_obj_set_y(volume_slider, 66);
        lv_obj_add_event_cb(volume_slider, hmi_settings_on_volume_changed, LV_EVENT_VALUE_CHANGED, NULL);
        lv_obj_add_event_cb(volume_slider, hmi_settings_on_volume_released, LV_EVENT_RELEASED, NULL);

        lv_obj_t * lv_obj_1 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_1, 552);
        lv_obj_set_height(lv_obj_1, 20);
        lv_obj_set_align(lv_obj_1, LV_ALIGN_TOP_MID);
        lv_obj_set_y(lv_obj_1, 106);
        lv_obj_set_flex_flow(lv_obj_1, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_main_place(lv_obj_1, LV_FLEX_ALIGN_SPACE_BETWEEN, 0);
        lv_obj_set_clickable(lv_obj_1, false);
        lv_obj_set_scrollable(lv_obj_1, false);
        lv_obj_add_style(lv_obj_1, &hmi_style_clear, 0);
        lv_obj_t * lv_label_1 = lv_label_create(lv_obj_1);
        lv_label_set_text(lv_label_1, "0");
        lv_obj_add_style(lv_label_1, &hmi_style_caption, 0);

        lv_obj_t * lv_label_2 = lv_label_create(lv_obj_1);
        lv_label_set_text(lv_label_2, "25");
        lv_obj_add_style(lv_label_2, &hmi_style_caption, 0);

        lv_obj_t * lv_label_3 = lv_label_create(lv_obj_1);
        lv_label_set_text(lv_label_3, "50");
        lv_obj_add_style(lv_label_3, &hmi_style_caption, 0);

        lv_obj_t * lv_label_4 = lv_label_create(lv_obj_1);
        lv_label_set_text(lv_label_4, "75");
        lv_obj_add_style(lv_label_4, &hmi_style_caption, 0);

        lv_obj_t * lv_label_5 = lv_label_create(lv_obj_1);
        lv_label_set_text(lv_label_5, "100");
        lv_obj_add_style(lv_label_5, &hmi_style_caption, 0);

        lv_obj_t * mute_btn = button_create(lv_obj_0, "Mute", "settings_mute", hmi_font_18, NULL, HMI_COLOR_PANEL_ALT, COLOR_ACCENT_TEXT, RADIUS_DEFAULT);
        lv_obj_set_name(mute_btn, "mute_btn");
        lv_obj_set_width(mute_btn, 200);
        lv_obj_set_height(mute_btn, 56);
        lv_obj_set_align(mute_btn, LV_ALIGN_BOTTOM_LEFT);
        lv_subject_add_observer_obj(subject_hmi_muted, hmi_audio_popup_mute_btn_hidden_binding_cb, mute_btn, NULL);
        lv_obj_add_event_cb(mute_btn, hmi_audio_popup_set_subject_cb_2, LV_EVENT_CLICKED, NULL);
        lv_obj_add_event_cb(mute_btn, hmi_settings_on_mute, LV_EVENT_CLICKED, NULL);

        lv_obj_t * unmute_btn = button_create(lv_obj_0, "Unmute", "settings_unmute", hmi_font_18, NULL, HMI_COLOR_HIGH_DARK, COLOR_ACCENT_TEXT, RADIUS_DEFAULT);
        lv_obj_set_name(unmute_btn, "unmute_btn");
        lv_obj_set_width(unmute_btn, 200);
        lv_obj_set_height(unmute_btn, 56);
        lv_obj_set_align(unmute_btn, LV_ALIGN_BOTTOM_LEFT);
        lv_subject_add_observer_obj(subject_hmi_muted, hmi_audio_popup_unmute_btn_hidden_binding_cb, unmute_btn, NULL);
        lv_obj_add_event_cb(unmute_btn, hmi_audio_popup_set_subject_cb_3, LV_EVENT_CLICKED, NULL);
        lv_obj_add_event_cb(unmute_btn, hmi_settings_on_unmute, LV_EVENT_CLICKED, NULL);

        lv_obj_t * button_0 = button_create(lv_obj_0, "Done", "ui_done", hmi_font_18, icon_check, COLOR_ACCENT, COLOR_ACCENT_TEXT, RADIUS_DEFAULT);
        lv_obj_set_width(button_0, 200);
        lv_obj_set_height(button_0, 56);
        lv_obj_set_align(button_0, LV_ALIGN_BOTTOM_RIGHT);
        lv_obj_add_event_cb(button_0, hmi_audio_popup_set_subject_cb_4, LV_EVENT_CLICKED, NULL);
        lv_obj_add_event_cb(button_0, hmi_settings_on_audio_done, LV_EVENT_CLICKED, NULL);

        the_root = hmi_overlay_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void hmi_audio_popup_set_subject_cb(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_popup, HMI_POPUP_NONE);
}

static void hmi_audio_popup_mute_btn_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_hmi_muted) == 1);
}

static void hmi_audio_popup_set_subject_cb_2(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_muted, 1);
}

static void hmi_audio_popup_unmute_btn_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_hmi_muted) == 0);
}

static void hmi_audio_popup_set_subject_cb_3(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_muted, 0);
}

static void hmi_audio_popup_set_subject_cb_4(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_popup, HMI_POPUP_NONE);
}

