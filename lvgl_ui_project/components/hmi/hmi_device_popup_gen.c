/**
 * @file hmi_device_popup_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "hmi_device_popup_gen.h"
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

static lv_style_t * hmi_device_popup_hmi_style_input_active_ref; /* set in create(), read by a binding callback */
static lv_style_t * hmi_device_popup_hmi_style_cursor_off_ref; /* set in create(), read by a binding callback */
static void hmi_device_popup_device_name_ta_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void hmi_device_popup_device_name_ta_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject);
static void hmi_device_popup_set_subject_cb(lv_event_t * e);
static void hmi_device_popup_device_id_ta_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void hmi_device_popup_device_id_ta_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject);
static void hmi_device_popup_set_subject_cb_2(lv_event_t * e);
static void hmi_device_popup_machine_id_ta_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void hmi_device_popup_machine_id_ta_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject);
static void hmi_device_popup_set_subject_cb_3(lv_event_t * e);
static void hmi_device_popup_set_subject_cb_4(lv_event_t * e);
static void hmi_device_popup_set_subject_cb_5(lv_event_t * e);
static void hmi_device_popup_device_name_keyboard_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void hmi_device_popup_set_subject_cb_6(lv_event_t * e);
static void hmi_device_popup_set_subject_cb_7(lv_event_t * e);
static void hmi_device_popup_device_id_keyboard_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void hmi_device_popup_set_subject_cb_8(lv_event_t * e);
static void hmi_device_popup_set_subject_cb_9(lv_event_t * e);
static void hmi_device_popup_machine_id_keyboard_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void hmi_device_popup_set_subject_cb_10(lv_event_t * e);
static void hmi_device_popup_set_subject_cb_11(lv_event_t * e);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * hmi_device_popup_create(lv_obj_t * parent)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if LVGL_UI_PROJECT_CHECK_COMPILE_TARGET(LVGL_UI_PROJECT_TARGET_ALL)
    if (lvgl_ui_project_check_target(LVGL_UI_PROJECT_TARGET_ALL)) {
        lv_obj_t * hmi_overlay_0 = hmi_overlay_create(parent);
        lv_obj_set_name_static(hmi_overlay_0, "hmi_device_popup_#");

        lv_obj_t * lv_obj_0 = lv_obj_create(hmi_overlay_0);
        lv_obj_set_width(lv_obj_0, 700);
        lv_obj_set_height(lv_obj_0, 390);
        lv_obj_set_align(lv_obj_0, LV_ALIGN_TOP_MID);
        lv_obj_set_y(lv_obj_0, 28);
        lv_obj_set_style_pad_all(lv_obj_0, HMI_PAD, 0);
        lv_obj_set_scrollable(lv_obj_0, false);
        lv_obj_add_style(lv_obj_0, &hmi_style_card, 0);
        lv_obj_t * lv_label_0 = lv_label_create(lv_obj_0);
        lv_label_set_text(lv_label_0, "Device ID");
        lv_label_set_translation_tag(lv_label_0, "settings_device");
        lv_obj_set_align(lv_label_0, LV_ALIGN_TOP_LEFT);
        lv_obj_set_style_text_font(lv_label_0, hmi_font_18, 0);
        lv_obj_set_style_text_color(lv_label_0, COLOR_DARK_TEXT, 0);

        lv_obj_t * lv_label_1 = lv_label_create(lv_obj_0);
        lv_label_set_text(lv_label_1, "Device name");
        lv_label_set_translation_tag(lv_label_1, "ui_device_name");
        lv_obj_set_align(lv_label_1, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(lv_label_1, 0);
        lv_obj_set_y(lv_label_1, 34);
        lv_obj_add_style(lv_label_1, &hmi_style_caption, 0);

        lv_obj_t * device_name_ta = text_input_create(lv_obj_0, "p4-scale-01", "e.g. hmi-w-p4-3", false);
        lv_obj_set_name(device_name_ta, "device_name_ta");
        lv_obj_set_width(device_name_ta, 660);
        lv_obj_set_align(device_name_ta, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(device_name_ta, 0);
        lv_obj_set_y(device_name_ta, 54);
        lv_textarea_set_max_length(device_name_ta, 31);
        lv_obj_set_style_text_font(device_name_ta, hmi_font_18, 0);
        lv_obj_add_style(device_name_ta, &hmi_style_input_active, 0);
        hmi_device_popup_hmi_style_input_active_ref = &hmi_style_input_active;
        lv_subject_add_observer_obj(subject_hmi_field, hmi_device_popup_device_name_ta_style_enabled_cb, device_name_ta, NULL);
        lv_obj_add_style(device_name_ta, &hmi_style_cursor_off, LV_PART_CURSOR | LV_STATE_FOCUSED);
        hmi_device_popup_hmi_style_cursor_off_ref = &hmi_style_cursor_off;
        lv_subject_add_observer_obj(subject_hmi_field, hmi_device_popup_device_name_ta_style_enabled_cb_2, device_name_ta, NULL);
        lv_obj_add_event_cb(device_name_ta, hmi_device_popup_set_subject_cb, LV_EVENT_CLICKED, NULL);

        lv_obj_t * lv_label_2 = lv_label_create(lv_obj_0);
        lv_label_set_text(lv_label_2, "Device ID");
        lv_label_set_translation_tag(lv_label_2, "settings_device");
        lv_obj_set_align(lv_label_2, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(lv_label_2, 0);
        lv_obj_set_y(lv_label_2, 112);
        lv_obj_add_style(lv_label_2, &hmi_style_caption, 0);

        lv_obj_t * device_id_ta = text_input_create(lv_obj_0, "00000000-0000-0000-0000-000000000000", "xxxxxxxx-xxxx-xxxx-xxxx-xxxxxxxxxxxx", false);
        lv_obj_set_name(device_id_ta, "device_id_ta");
        lv_obj_set_width(device_id_ta, 660);
        lv_obj_set_align(device_id_ta, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(device_id_ta, 0);
        lv_obj_set_y(device_id_ta, 132);
        lv_textarea_set_max_length(device_id_ta, 36);
        lv_obj_set_style_text_font(device_id_ta, hmi_font_14, 0);
        lv_obj_add_style(device_id_ta, &hmi_style_input_active, 0);
        hmi_device_popup_hmi_style_input_active_ref = &hmi_style_input_active;
        lv_subject_add_observer_obj(subject_hmi_field, hmi_device_popup_device_id_ta_style_enabled_cb, device_id_ta, NULL);
        lv_obj_add_style(device_id_ta, &hmi_style_cursor_off, LV_PART_CURSOR | LV_STATE_FOCUSED);
        hmi_device_popup_hmi_style_cursor_off_ref = &hmi_style_cursor_off;
        lv_subject_add_observer_obj(subject_hmi_field, hmi_device_popup_device_id_ta_style_enabled_cb_2, device_id_ta, NULL);
        lv_obj_add_event_cb(device_id_ta, hmi_device_popup_set_subject_cb_2, LV_EVENT_CLICKED, NULL);

        lv_obj_t * lv_label_3 = lv_label_create(lv_obj_0);
        lv_label_set_text(lv_label_3, "Machine ID (for NEW LOT)");
        lv_label_set_translation_tag(lv_label_3, "ui_machine_id");
        lv_obj_set_align(lv_label_3, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(lv_label_3, 0);
        lv_obj_set_y(lv_label_3, 190);
        lv_obj_add_style(lv_label_3, &hmi_style_caption, 0);

        lv_obj_t * machine_id_ta = text_input_create(lv_obj_0, "00000000-0000-0000-0000-000000000000", "xxxxxxxx-xxxx-xxxx-xxxx-xxxxxxxxxxxx", false);
        lv_obj_set_name(machine_id_ta, "machine_id_ta");
        lv_obj_set_width(machine_id_ta, 660);
        lv_obj_set_align(machine_id_ta, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(machine_id_ta, 0);
        lv_obj_set_y(machine_id_ta, 210);
        lv_textarea_set_max_length(machine_id_ta, 36);
        lv_obj_set_style_text_font(machine_id_ta, hmi_font_14, 0);
        lv_obj_add_style(machine_id_ta, &hmi_style_input_active, 0);
        hmi_device_popup_hmi_style_input_active_ref = &hmi_style_input_active;
        lv_subject_add_observer_obj(subject_hmi_field, hmi_device_popup_machine_id_ta_style_enabled_cb, machine_id_ta, NULL);
        lv_obj_add_style(machine_id_ta, &hmi_style_cursor_off, LV_PART_CURSOR | LV_STATE_FOCUSED);
        hmi_device_popup_hmi_style_cursor_off_ref = &hmi_style_cursor_off;
        lv_subject_add_observer_obj(subject_hmi_field, hmi_device_popup_machine_id_ta_style_enabled_cb_2, machine_id_ta, NULL);
        lv_obj_add_event_cb(machine_id_ta, hmi_device_popup_set_subject_cb_3, LV_EVENT_CLICKED, NULL);

        lv_obj_t * device_error_lbl = lv_label_create(lv_obj_0);
        lv_obj_set_name(device_error_lbl, "device_error_lbl");
        lv_label_set_text(device_error_lbl, "");
        lv_obj_set_width(device_error_lbl, 340);
        lv_obj_set_align(device_error_lbl, LV_ALIGN_BOTTOM_MID);
        lv_obj_set_style_text_align(device_error_lbl, LV_TEXT_ALIGN_CENTER, 0);
        lv_obj_set_style_text_font(device_error_lbl, hmi_font_14, 0);
        lv_obj_set_style_text_color(device_error_lbl, lv_color_hex(0xEF5350), 0);

        lv_obj_t * button_0 = button_create(lv_obj_0, "Cancel", "edit_cancel", hmi_font_14, NULL, HMI_COLOR_PANEL_ALT, COLOR_ACCENT_TEXT, RADIUS_DEFAULT);
        lv_obj_set_width(button_0, 140);
        lv_obj_set_height(button_0, 44);
        lv_obj_set_align(button_0, LV_ALIGN_BOTTOM_LEFT);
        lv_obj_add_event_cb(button_0, hmi_device_popup_set_subject_cb_4, LV_EVENT_CLICKED, NULL);
        lv_obj_add_event_cb(button_0, hmi_settings_on_device_cancel, LV_EVENT_CLICKED, NULL);

        lv_obj_t * button_1 = button_create(lv_obj_0, "Save", "edit_save", hmi_font_14, NULL, COLOR_ACCENT, COLOR_ACCENT_TEXT, RADIUS_DEFAULT);
        lv_obj_set_width(button_1, 140);
        lv_obj_set_height(button_1, 44);
        lv_obj_set_align(button_1, LV_ALIGN_BOTTOM_RIGHT);
        lv_obj_add_event_cb(button_1, hmi_device_popup_set_subject_cb_5, LV_EVENT_CLICKED, NULL);
        lv_obj_add_event_cb(button_1, hmi_settings_on_device_save, LV_EVENT_CLICKED, NULL);

        lv_obj_t * device_name_keyboard = keyboard_create(hmi_overlay_0, device_name_ta, LV_KEYBOARD_MODE_TEXT_LOWER);
        lv_obj_set_name(device_name_keyboard, "device_name_keyboard");
        lv_obj_set_height(device_name_keyboard, 330);
        lv_obj_set_align(device_name_keyboard, LV_ALIGN_BOTTOM_MID);
        lv_subject_add_observer_obj(subject_hmi_field, hmi_device_popup_device_name_keyboard_hidden_binding_cb, device_name_keyboard, NULL);
        lv_obj_set_style_text_font(device_name_keyboard, hmi_font_16, 0);
        lv_obj_add_event_cb(device_name_keyboard, hmi_device_popup_set_subject_cb_6, LV_EVENT_READY, NULL);
        lv_obj_add_event_cb(device_name_keyboard, hmi_settings_on_device_save, LV_EVENT_READY, NULL);
        lv_obj_add_event_cb(device_name_keyboard, hmi_device_popup_set_subject_cb_7, LV_EVENT_CANCEL, NULL);
        lv_obj_add_event_cb(device_name_keyboard, hmi_settings_on_device_cancel, LV_EVENT_CANCEL, NULL);

        lv_obj_t * device_id_keyboard = keyboard_create(hmi_overlay_0, device_id_ta, LV_KEYBOARD_MODE_TEXT_LOWER);
        lv_obj_set_name(device_id_keyboard, "device_id_keyboard");
        lv_obj_set_height(device_id_keyboard, 330);
        lv_obj_set_align(device_id_keyboard, LV_ALIGN_BOTTOM_MID);
        lv_subject_add_observer_obj(subject_hmi_field, hmi_device_popup_device_id_keyboard_hidden_binding_cb, device_id_keyboard, NULL);
        lv_obj_set_style_text_font(device_id_keyboard, hmi_font_16, 0);
        lv_obj_add_event_cb(device_id_keyboard, hmi_device_popup_set_subject_cb_8, LV_EVENT_READY, NULL);
        lv_obj_add_event_cb(device_id_keyboard, hmi_settings_on_device_save, LV_EVENT_READY, NULL);
        lv_obj_add_event_cb(device_id_keyboard, hmi_device_popup_set_subject_cb_9, LV_EVENT_CANCEL, NULL);
        lv_obj_add_event_cb(device_id_keyboard, hmi_settings_on_device_cancel, LV_EVENT_CANCEL, NULL);

        lv_obj_t * machine_id_keyboard = keyboard_create(hmi_overlay_0, machine_id_ta, LV_KEYBOARD_MODE_TEXT_LOWER);
        lv_obj_set_name(machine_id_keyboard, "machine_id_keyboard");
        lv_obj_set_height(machine_id_keyboard, 330);
        lv_obj_set_align(machine_id_keyboard, LV_ALIGN_BOTTOM_MID);
        lv_subject_add_observer_obj(subject_hmi_field, hmi_device_popup_machine_id_keyboard_hidden_binding_cb, machine_id_keyboard, NULL);
        lv_obj_set_style_text_font(machine_id_keyboard, hmi_font_16, 0);
        lv_obj_add_event_cb(machine_id_keyboard, hmi_device_popup_set_subject_cb_10, LV_EVENT_READY, NULL);
        lv_obj_add_event_cb(machine_id_keyboard, hmi_settings_on_device_save, LV_EVENT_READY, NULL);
        lv_obj_add_event_cb(machine_id_keyboard, hmi_device_popup_set_subject_cb_11, LV_EVENT_CANCEL, NULL);
        lv_obj_add_event_cb(machine_id_keyboard, hmi_settings_on_device_cancel, LV_EVENT_CANCEL, NULL);

        the_root = hmi_overlay_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void hmi_device_popup_device_name_ta_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, hmi_device_popup_hmi_style_input_active_ref, 0, lv_subject_get_int(subject_hmi_field) == 1);
}

static void hmi_device_popup_device_name_ta_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, hmi_device_popup_hmi_style_cursor_off_ref, LV_PART_CURSOR | LV_STATE_FOCUSED, lv_subject_get_int(subject_hmi_field) != 1);
}

static void hmi_device_popup_set_subject_cb(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_field, 1);
}

static void hmi_device_popup_device_id_ta_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, hmi_device_popup_hmi_style_input_active_ref, 0, lv_subject_get_int(subject_hmi_field) == 2);
}

static void hmi_device_popup_device_id_ta_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, hmi_device_popup_hmi_style_cursor_off_ref, LV_PART_CURSOR | LV_STATE_FOCUSED, lv_subject_get_int(subject_hmi_field) != 2);
}

static void hmi_device_popup_set_subject_cb_2(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_field, 2);
}

static void hmi_device_popup_machine_id_ta_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, hmi_device_popup_hmi_style_input_active_ref, 0, lv_subject_get_int(subject_hmi_field) == 3);
}

static void hmi_device_popup_machine_id_ta_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, hmi_device_popup_hmi_style_cursor_off_ref, LV_PART_CURSOR | LV_STATE_FOCUSED, lv_subject_get_int(subject_hmi_field) != 3);
}

static void hmi_device_popup_set_subject_cb_3(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_field, 3);
}

static void hmi_device_popup_set_subject_cb_4(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_popup, HMI_POPUP_NONE);
}

static void hmi_device_popup_set_subject_cb_5(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_popup, HMI_POPUP_NONE);
}

static void hmi_device_popup_device_name_keyboard_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_hmi_field) != 1);
}

static void hmi_device_popup_set_subject_cb_6(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_popup, HMI_POPUP_NONE);
}

static void hmi_device_popup_set_subject_cb_7(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_popup, HMI_POPUP_NONE);
}

static void hmi_device_popup_device_id_keyboard_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_hmi_field) != 2);
}

static void hmi_device_popup_set_subject_cb_8(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_popup, HMI_POPUP_NONE);
}

static void hmi_device_popup_set_subject_cb_9(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_popup, HMI_POPUP_NONE);
}

static void hmi_device_popup_machine_id_keyboard_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_hmi_field) != 3);
}

static void hmi_device_popup_set_subject_cb_10(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_popup, HMI_POPUP_NONE);
}

static void hmi_device_popup_set_subject_cb_11(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_popup, HMI_POPUP_NONE);
}

