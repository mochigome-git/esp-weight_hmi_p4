/**
 * @file hmi_name_popup_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "hmi_name_popup_gen.h"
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

static lv_style_t * hmi_name_popup_hmi_style_input_active_ref; /* set in create(), read by a binding callback */
static lv_style_t * hmi_name_popup_hmi_style_cursor_off_ref; /* set in create(), read by a binding callback */
static void hmi_name_popup_model_name_ta_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void hmi_name_popup_model_name_ta_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject);
static void hmi_name_popup_set_subject_cb(lv_event_t * e);
static void hmi_name_popup_kb_abc_btn_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void hmi_name_popup_set_subject_cb_2(lv_event_t * e);
static void hmi_name_popup_set_subject_cb_3(lv_event_t * e);
static void hmi_name_popup_kb_hiragana_btn_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void hmi_name_popup_set_subject_cb_4(lv_event_t * e);
static void hmi_name_popup_set_subject_cb_5(lv_event_t * e);
static void hmi_name_popup_kb_katakana_btn_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void hmi_name_popup_set_subject_cb_6(lv_event_t * e);
static void hmi_name_popup_set_subject_cb_7(lv_event_t * e);
static void hmi_name_popup_set_subject_cb_8(lv_event_t * e);
static void hmi_name_popup_set_subject_cb_9(lv_event_t * e);
static void hmi_name_popup_model_name_keyboard_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void hmi_name_popup_set_subject_cb_10(lv_event_t * e);
static void hmi_name_popup_set_subject_cb_11(lv_event_t * e);
static void hmi_name_popup_model_name_hiragana_keyboard_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void hmi_name_popup_set_subject_cb_12(lv_event_t * e);
static void hmi_name_popup_set_subject_cb_13(lv_event_t * e);
static void hmi_name_popup_model_name_katakana_keyboard_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void hmi_name_popup_set_subject_cb_14(lv_event_t * e);
static void hmi_name_popup_set_subject_cb_15(lv_event_t * e);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * hmi_name_popup_create(lv_obj_t * parent)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if LVGL_UI_PROJECT_CHECK_COMPILE_TARGET(LVGL_UI_PROJECT_TARGET_ALL)
    if (lvgl_ui_project_check_target(LVGL_UI_PROJECT_TARGET_ALL)) {
        lv_obj_t * hmi_overlay_0 = hmi_overlay_create(parent);
        lv_obj_set_name_static(hmi_overlay_0, "hmi_name_popup_#");

        lv_obj_t * lv_obj_0 = lv_obj_create(hmi_overlay_0);
        lv_obj_set_width(lv_obj_0, 700);
        lv_obj_set_height(lv_obj_0, 160);
        lv_obj_set_align(lv_obj_0, LV_ALIGN_TOP_MID);
        lv_obj_set_y(lv_obj_0, 28);
        lv_obj_set_style_pad_all(lv_obj_0, HMI_PAD, 0);
        lv_obj_set_scrollable(lv_obj_0, false);
        lv_obj_add_style(lv_obj_0, &hmi_style_card, 0);
        lv_obj_t * lv_label_0 = lv_label_create(lv_obj_0);
        lv_label_set_text(lv_label_0, "Model name");
        lv_label_set_translation_tag(lv_label_0, "edit_name_title");
        lv_obj_set_align(lv_label_0, LV_ALIGN_TOP_LEFT);
        lv_obj_set_style_text_font(lv_label_0, hmi_font_18, 0);
        lv_obj_set_style_text_color(lv_label_0, COLOR_DARK_TEXT, 0);

        lv_obj_t * model_name_ta = text_input_create(lv_obj_0, "", "e.g. 200g sachet", false);
        lv_obj_set_name(model_name_ta, "model_name_ta");
        lv_obj_set_width(model_name_ta, 660);
        lv_obj_set_height(model_name_ta, 52);
        lv_obj_set_align(model_name_ta, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(model_name_ta, 0);
        lv_obj_set_y(model_name_ta, 34);
        lv_textarea_set_max_length(model_name_ta, 31);
        lv_obj_set_style_text_font(model_name_ta, hmi_font_18, 0);
        lv_obj_add_style(model_name_ta, &hmi_style_input_active, 0);
        hmi_name_popup_hmi_style_input_active_ref = &hmi_style_input_active;
        lv_subject_add_observer_obj(subject_hmi_field, hmi_name_popup_model_name_ta_style_enabled_cb, model_name_ta, NULL);
        lv_obj_add_style(model_name_ta, &hmi_style_cursor_off, LV_PART_CURSOR | LV_STATE_FOCUSED);
        hmi_name_popup_hmi_style_cursor_off_ref = &hmi_style_cursor_off;
        lv_subject_add_observer_obj(subject_hmi_field, hmi_name_popup_model_name_ta_style_enabled_cb_2, model_name_ta, NULL);
        lv_obj_add_event_cb(model_name_ta, hmi_name_popup_set_subject_cb, LV_EVENT_CLICKED, NULL);

        lv_obj_t * kb_abc_btn = button_create(lv_obj_0, "ABC", "", hmi_font_18, NULL, COLOR_ACCENT, COLOR_ACCENT_TEXT, RADIUS_DEFAULT);
        lv_obj_set_name(kb_abc_btn, "kb_abc_btn");
        lv_obj_set_width(kb_abc_btn, 110);
        lv_obj_set_height(kb_abc_btn, 44);
        lv_obj_set_align(kb_abc_btn, LV_ALIGN_BOTTOM_MID);
        lv_obj_set_x(kb_abc_btn, -118);
        lv_subject_add_observer_obj(subject_hmi_kana, hmi_name_popup_kb_abc_btn_style_bg_color_binding_cb, kb_abc_btn, NULL);
        lv_obj_add_event_cb(kb_abc_btn, hmi_name_popup_set_subject_cb_2, LV_EVENT_CLICKED, NULL);
        lv_obj_add_event_cb(kb_abc_btn, hmi_name_popup_set_subject_cb_3, LV_EVENT_CLICKED, NULL);

        lv_obj_t * kb_hiragana_btn = button_create(lv_obj_0, "かな", "", hmi_font_18, NULL, COLOR_ACCENT, COLOR_ACCENT_TEXT, RADIUS_DEFAULT);
        lv_obj_set_name(kb_hiragana_btn, "kb_hiragana_btn");
        lv_obj_set_width(kb_hiragana_btn, 110);
        lv_obj_set_height(kb_hiragana_btn, 44);
        lv_obj_set_align(kb_hiragana_btn, LV_ALIGN_BOTTOM_MID);
        lv_obj_set_x(kb_hiragana_btn, 0);
        lv_subject_add_observer_obj(subject_hmi_kana, hmi_name_popup_kb_hiragana_btn_style_bg_color_binding_cb, kb_hiragana_btn, NULL);
        lv_obj_add_event_cb(kb_hiragana_btn, hmi_name_popup_set_subject_cb_4, LV_EVENT_CLICKED, NULL);
        lv_obj_add_event_cb(kb_hiragana_btn, hmi_name_popup_set_subject_cb_5, LV_EVENT_CLICKED, NULL);

        lv_obj_t * kb_katakana_btn = button_create(lv_obj_0, "カナ", "", hmi_font_18, NULL, COLOR_ACCENT, COLOR_ACCENT_TEXT, RADIUS_DEFAULT);
        lv_obj_set_name(kb_katakana_btn, "kb_katakana_btn");
        lv_obj_set_width(kb_katakana_btn, 110);
        lv_obj_set_height(kb_katakana_btn, 44);
        lv_obj_set_align(kb_katakana_btn, LV_ALIGN_BOTTOM_MID);
        lv_obj_set_x(kb_katakana_btn, 118);
        lv_subject_add_observer_obj(subject_hmi_kana, hmi_name_popup_kb_katakana_btn_style_bg_color_binding_cb, kb_katakana_btn, NULL);
        lv_obj_add_event_cb(kb_katakana_btn, hmi_name_popup_set_subject_cb_6, LV_EVENT_CLICKED, NULL);
        lv_obj_add_event_cb(kb_katakana_btn, hmi_name_popup_set_subject_cb_7, LV_EVENT_CLICKED, NULL);

        lv_obj_t * button_0 = button_create(lv_obj_0, "Cancel", "edit_cancel", hmi_font_14, NULL, HMI_COLOR_PANEL_ALT, COLOR_ACCENT_TEXT, RADIUS_DEFAULT);
        lv_obj_set_width(button_0, 140);
        lv_obj_set_height(button_0, 44);
        lv_obj_set_align(button_0, LV_ALIGN_BOTTOM_LEFT);
        lv_obj_add_event_cb(button_0, hmi_name_popup_set_subject_cb_8, LV_EVENT_CLICKED, NULL);
        lv_obj_add_event_cb(button_0, hmi_model_edit_on_name_cancel, LV_EVENT_CLICKED, NULL);

        lv_obj_t * button_1 = button_create(lv_obj_0, "Save", "edit_save", hmi_font_14, NULL, COLOR_ACCENT, COLOR_ACCENT_TEXT, RADIUS_DEFAULT);
        lv_obj_set_width(button_1, 140);
        lv_obj_set_height(button_1, 44);
        lv_obj_set_align(button_1, LV_ALIGN_BOTTOM_RIGHT);
        lv_obj_add_event_cb(button_1, hmi_name_popup_set_subject_cb_9, LV_EVENT_CLICKED, NULL);
        lv_obj_add_event_cb(button_1, hmi_model_edit_on_name_save, LV_EVENT_CLICKED, NULL);

        lv_obj_t * model_name_keyboard = keyboard_create(hmi_overlay_0, model_name_ta, LV_KEYBOARD_MODE_TEXT_LOWER);
        lv_obj_set_name(model_name_keyboard, "model_name_keyboard");
        lv_obj_set_height(model_name_keyboard, 360);
        lv_obj_set_align(model_name_keyboard, LV_ALIGN_BOTTOM_MID);
        lv_subject_add_observer_obj(subject_hmi_field, hmi_name_popup_model_name_keyboard_hidden_binding_cb, model_name_keyboard, NULL);
        lv_subject_add_observer_obj(subject_hmi_kana, hmi_name_popup_model_name_keyboard_hidden_binding_cb, model_name_keyboard, NULL);
        lv_obj_set_style_text_font(model_name_keyboard, hmi_font_16, 0);
        lv_obj_add_event_cb(model_name_keyboard, hmi_name_popup_set_subject_cb_10, LV_EVENT_READY, NULL);
        lv_obj_add_event_cb(model_name_keyboard, hmi_model_edit_on_name_save, LV_EVENT_READY, NULL);
        lv_obj_add_event_cb(model_name_keyboard, hmi_name_popup_set_subject_cb_11, LV_EVENT_CANCEL, NULL);
        lv_obj_add_event_cb(model_name_keyboard, hmi_model_edit_on_name_cancel, LV_EVENT_CANCEL, NULL);

        lv_obj_t * model_name_hiragana_keyboard = hmi_hiragana_keyboard_create(hmi_overlay_0);
        lv_obj_set_name(model_name_hiragana_keyboard, "model_name_hiragana_keyboard");
        lv_subject_add_observer_obj(subject_hmi_field, hmi_name_popup_model_name_hiragana_keyboard_hidden_binding_cb, model_name_hiragana_keyboard, NULL);
        lv_subject_add_observer_obj(subject_hmi_kana, hmi_name_popup_model_name_hiragana_keyboard_hidden_binding_cb, model_name_hiragana_keyboard, NULL);
        lv_obj_add_event_cb(model_name_hiragana_keyboard, hmi_name_popup_set_subject_cb_12, LV_EVENT_READY, NULL);
        lv_obj_add_event_cb(model_name_hiragana_keyboard, hmi_model_edit_on_name_save, LV_EVENT_READY, NULL);
        lv_obj_add_event_cb(model_name_hiragana_keyboard, hmi_name_popup_set_subject_cb_13, LV_EVENT_CANCEL, NULL);
        lv_obj_add_event_cb(model_name_hiragana_keyboard, hmi_model_edit_on_name_cancel, LV_EVENT_CANCEL, NULL);

        lv_obj_t * model_name_katakana_keyboard = hmi_katakana_keyboard_create(hmi_overlay_0);
        lv_obj_set_name(model_name_katakana_keyboard, "model_name_katakana_keyboard");
        lv_subject_add_observer_obj(subject_hmi_field, hmi_name_popup_model_name_katakana_keyboard_hidden_binding_cb, model_name_katakana_keyboard, NULL);
        lv_subject_add_observer_obj(subject_hmi_kana, hmi_name_popup_model_name_katakana_keyboard_hidden_binding_cb, model_name_katakana_keyboard, NULL);
        lv_obj_add_event_cb(model_name_katakana_keyboard, hmi_name_popup_set_subject_cb_14, LV_EVENT_READY, NULL);
        lv_obj_add_event_cb(model_name_katakana_keyboard, hmi_model_edit_on_name_save, LV_EVENT_READY, NULL);
        lv_obj_add_event_cb(model_name_katakana_keyboard, hmi_name_popup_set_subject_cb_15, LV_EVENT_CANCEL, NULL);
        lv_obj_add_event_cb(model_name_katakana_keyboard, hmi_model_edit_on_name_cancel, LV_EVENT_CANCEL, NULL);

        the_root = hmi_overlay_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void hmi_name_popup_model_name_ta_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, hmi_name_popup_hmi_style_input_active_ref, 0, lv_subject_get_int(subject_hmi_field) == 1);
}

static void hmi_name_popup_model_name_ta_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, hmi_name_popup_hmi_style_cursor_off_ref, LV_PART_CURSOR | LV_STATE_FOCUSED, lv_subject_get_int(subject_hmi_field) != 1);
}

static void hmi_name_popup_set_subject_cb(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_field, 1);
}

static void hmi_name_popup_kb_abc_btn_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_bg_color(obj, lv_subject_get_int(subject_hmi_kana) == 0 ? COLOR_ACCENT : HMI_COLOR_PANEL_ALT, 0);
}

static void hmi_name_popup_set_subject_cb_2(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_kana, 0);
}

static void hmi_name_popup_set_subject_cb_3(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_field, 1);
}

static void hmi_name_popup_kb_hiragana_btn_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_bg_color(obj, lv_subject_get_int(subject_hmi_kana) == 1 ? COLOR_ACCENT : HMI_COLOR_PANEL_ALT, 0);
}

static void hmi_name_popup_set_subject_cb_4(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_kana, 1);
}

static void hmi_name_popup_set_subject_cb_5(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_field, 1);
}

static void hmi_name_popup_kb_katakana_btn_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_bg_color(obj, lv_subject_get_int(subject_hmi_kana) == 2 ? COLOR_ACCENT : HMI_COLOR_PANEL_ALT, 0);
}

static void hmi_name_popup_set_subject_cb_6(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_kana, 2);
}

static void hmi_name_popup_set_subject_cb_7(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_field, 1);
}

static void hmi_name_popup_set_subject_cb_8(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_popup, HMI_POPUP_NONE);
}

static void hmi_name_popup_set_subject_cb_9(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_popup, HMI_POPUP_NONE);
}

static void hmi_name_popup_model_name_keyboard_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_hmi_field) != 1 || lv_subject_get_int(subject_hmi_kana) != 0);
}

static void hmi_name_popup_set_subject_cb_10(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_popup, HMI_POPUP_NONE);
}

static void hmi_name_popup_set_subject_cb_11(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_popup, HMI_POPUP_NONE);
}

static void hmi_name_popup_model_name_hiragana_keyboard_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_hmi_field) != 1 || lv_subject_get_int(subject_hmi_kana) != 1);
}

static void hmi_name_popup_set_subject_cb_12(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_popup, HMI_POPUP_NONE);
}

static void hmi_name_popup_set_subject_cb_13(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_popup, HMI_POPUP_NONE);
}

static void hmi_name_popup_model_name_katakana_keyboard_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_hmi_field) != 1 || lv_subject_get_int(subject_hmi_kana) != 2);
}

static void hmi_name_popup_set_subject_cb_14(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_popup, HMI_POPUP_NONE);
}

static void hmi_name_popup_set_subject_cb_15(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_popup, HMI_POPUP_NONE);
}

