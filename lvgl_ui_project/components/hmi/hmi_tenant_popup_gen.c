/**
 * @file hmi_tenant_popup_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "hmi_tenant_popup_gen.h"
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

static lv_style_t * hmi_tenant_popup_hmi_style_input_active_ref; /* set in create(), read by a binding callback */
static lv_style_t * hmi_tenant_popup_hmi_style_cursor_off_ref; /* set in create(), read by a binding callback */
static void hmi_tenant_popup_tenant_short_ta_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void hmi_tenant_popup_tenant_short_ta_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject);
static void hmi_tenant_popup_set_subject_cb(lv_event_t * e);
static void hmi_tenant_popup_tenant_id_ta_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void hmi_tenant_popup_tenant_id_ta_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject);
static void hmi_tenant_popup_set_subject_cb_2(lv_event_t * e);
static void hmi_tenant_popup_set_subject_cb_3(lv_event_t * e);
static void hmi_tenant_popup_set_subject_cb_4(lv_event_t * e);
static void hmi_tenant_popup_tenant_short_keyboard_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void hmi_tenant_popup_set_subject_cb_5(lv_event_t * e);
static void hmi_tenant_popup_set_subject_cb_6(lv_event_t * e);
static void hmi_tenant_popup_tenant_id_keyboard_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void hmi_tenant_popup_set_subject_cb_7(lv_event_t * e);
static void hmi_tenant_popup_set_subject_cb_8(lv_event_t * e);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * hmi_tenant_popup_create(lv_obj_t * parent)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if LVGL_UI_PROJECT_CHECK_COMPILE_TARGET(LVGL_UI_PROJECT_TARGET_ALL)
    if (lvgl_ui_project_check_target(LVGL_UI_PROJECT_TARGET_ALL)) {
        lv_obj_t * hmi_overlay_0 = hmi_overlay_create(parent);
        lv_obj_set_name_static(hmi_overlay_0, "hmi_tenant_popup_#");

        lv_obj_t * lv_obj_0 = lv_obj_create(hmi_overlay_0);
        lv_obj_set_width(lv_obj_0, 700);
        lv_obj_set_height(lv_obj_0, 220);
        lv_obj_set_align(lv_obj_0, LV_ALIGN_TOP_MID);
        lv_obj_set_y(lv_obj_0, 28);
        lv_obj_set_style_pad_all(lv_obj_0, HMI_PAD, 0);
        lv_obj_set_scrollable(lv_obj_0, false);
        lv_obj_add_style(lv_obj_0, &hmi_style_card, 0);
        lv_obj_t * lv_label_0 = lv_label_create(lv_obj_0);
        lv_label_set_text(lv_label_0, "Tenant");
        lv_label_set_translation_tag(lv_label_0, "settings_tenant");
        lv_obj_set_align(lv_label_0, LV_ALIGN_TOP_LEFT);
        lv_obj_set_style_text_font(lv_label_0, hmi_font_18, 0);
        lv_obj_set_style_text_color(lv_label_0, COLOR_DARK_TEXT, 0);

        lv_obj_t * lv_label_1 = lv_label_create(lv_obj_0);
        lv_label_set_text(lv_label_1, "Short slug (e.g. gim)");
        lv_label_set_translation_tag(lv_label_1, "settings_tenant_short");
        lv_obj_set_align(lv_label_1, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(lv_label_1, 0);
        lv_obj_set_y(lv_label_1, 34);
        lv_obj_add_style(lv_label_1, &hmi_style_caption, 0);

        lv_obj_t * tenant_short_ta = text_input_create(lv_obj_0, "gim", "", false);
        lv_obj_set_name(tenant_short_ta, "tenant_short_ta");
        lv_obj_set_width(tenant_short_ta, 300);
        lv_obj_set_align(tenant_short_ta, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(tenant_short_ta, 0);
        lv_obj_set_y(tenant_short_ta, 54);
        lv_textarea_set_max_length(tenant_short_ta, 15);
        lv_obj_set_style_text_font(tenant_short_ta, hmi_font_18, 0);
        lv_obj_add_style(tenant_short_ta, &hmi_style_input_active, 0);
        hmi_tenant_popup_hmi_style_input_active_ref = &hmi_style_input_active;
        lv_subject_add_observer_obj(subject_hmi_field, hmi_tenant_popup_tenant_short_ta_style_enabled_cb, tenant_short_ta, NULL);
        lv_obj_add_style(tenant_short_ta, &hmi_style_cursor_off, LV_PART_CURSOR | LV_STATE_FOCUSED);
        hmi_tenant_popup_hmi_style_cursor_off_ref = &hmi_style_cursor_off;
        lv_subject_add_observer_obj(subject_hmi_field, hmi_tenant_popup_tenant_short_ta_style_enabled_cb_2, tenant_short_ta, NULL);
        lv_obj_add_event_cb(tenant_short_ta, hmi_tenant_popup_set_subject_cb, LV_EVENT_CLICKED, NULL);

        lv_obj_t * lv_label_2 = lv_label_create(lv_obj_0);
        lv_label_set_text(lv_label_2, "Tenant UUID");
        lv_label_set_translation_tag(lv_label_2, "settings_tenant_uuid");
        lv_obj_set_align(lv_label_2, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(lv_label_2, 320);
        lv_obj_set_y(lv_label_2, 34);
        lv_obj_add_style(lv_label_2, &hmi_style_caption, 0);

        lv_obj_t * tenant_id_ta = text_input_create(lv_obj_0, "tenant-uuid", "", false);
        lv_obj_set_name(tenant_id_ta, "tenant_id_ta");
        lv_obj_set_width(tenant_id_ta, 340);
        lv_obj_set_align(tenant_id_ta, LV_ALIGN_TOP_LEFT);
        lv_obj_set_x(tenant_id_ta, 320);
        lv_obj_set_y(tenant_id_ta, 54);
        lv_textarea_set_max_length(tenant_id_ta, 63);
        lv_obj_set_style_text_font(tenant_id_ta, hmi_font_18, 0);
        lv_obj_add_style(tenant_id_ta, &hmi_style_input_active, 0);
        hmi_tenant_popup_hmi_style_input_active_ref = &hmi_style_input_active;
        lv_subject_add_observer_obj(subject_hmi_field, hmi_tenant_popup_tenant_id_ta_style_enabled_cb, tenant_id_ta, NULL);
        lv_obj_add_style(tenant_id_ta, &hmi_style_cursor_off, LV_PART_CURSOR | LV_STATE_FOCUSED);
        hmi_tenant_popup_hmi_style_cursor_off_ref = &hmi_style_cursor_off;
        lv_subject_add_observer_obj(subject_hmi_field, hmi_tenant_popup_tenant_id_ta_style_enabled_cb_2, tenant_id_ta, NULL);
        lv_obj_add_event_cb(tenant_id_ta, hmi_tenant_popup_set_subject_cb_2, LV_EVENT_CLICKED, NULL);

        lv_obj_t * button_0 = button_create(lv_obj_0, "Cancel", "edit_cancel", hmi_font_14, NULL, HMI_COLOR_PANEL_ALT, COLOR_ACCENT_TEXT, RADIUS_DEFAULT);
        lv_obj_set_width(button_0, 140);
        lv_obj_set_height(button_0, 44);
        lv_obj_set_align(button_0, LV_ALIGN_BOTTOM_LEFT);
        lv_obj_add_event_cb(button_0, hmi_tenant_popup_set_subject_cb_3, LV_EVENT_CLICKED, NULL);
        lv_obj_add_event_cb(button_0, hmi_settings_on_tenant_cancel, LV_EVENT_CLICKED, NULL);

        lv_obj_t * button_1 = button_create(lv_obj_0, "Save", "edit_save", hmi_font_14, NULL, COLOR_ACCENT, COLOR_ACCENT_TEXT, RADIUS_DEFAULT);
        lv_obj_set_width(button_1, 140);
        lv_obj_set_height(button_1, 44);
        lv_obj_set_align(button_1, LV_ALIGN_BOTTOM_RIGHT);
        lv_obj_add_event_cb(button_1, hmi_tenant_popup_set_subject_cb_4, LV_EVENT_CLICKED, NULL);
        lv_obj_add_event_cb(button_1, hmi_settings_on_tenant_save, LV_EVENT_CLICKED, NULL);

        lv_obj_t * tenant_short_keyboard = keyboard_create(hmi_overlay_0, tenant_short_ta, LV_KEYBOARD_MODE_TEXT_LOWER);
        lv_obj_set_name(tenant_short_keyboard, "tenant_short_keyboard");
        lv_obj_set_height(tenant_short_keyboard, 330);
        lv_obj_set_align(tenant_short_keyboard, LV_ALIGN_BOTTOM_MID);
        lv_subject_add_observer_obj(subject_hmi_field, hmi_tenant_popup_tenant_short_keyboard_hidden_binding_cb, tenant_short_keyboard, NULL);
        lv_obj_set_style_text_font(tenant_short_keyboard, hmi_font_16, 0);
        lv_obj_add_event_cb(tenant_short_keyboard, hmi_tenant_popup_set_subject_cb_5, LV_EVENT_READY, NULL);
        lv_obj_add_event_cb(tenant_short_keyboard, hmi_settings_on_tenant_save, LV_EVENT_READY, NULL);
        lv_obj_add_event_cb(tenant_short_keyboard, hmi_tenant_popup_set_subject_cb_6, LV_EVENT_CANCEL, NULL);
        lv_obj_add_event_cb(tenant_short_keyboard, hmi_settings_on_tenant_cancel, LV_EVENT_CANCEL, NULL);

        lv_obj_t * tenant_id_keyboard = keyboard_create(hmi_overlay_0, tenant_id_ta, LV_KEYBOARD_MODE_TEXT_LOWER);
        lv_obj_set_name(tenant_id_keyboard, "tenant_id_keyboard");
        lv_obj_set_height(tenant_id_keyboard, 330);
        lv_obj_set_align(tenant_id_keyboard, LV_ALIGN_BOTTOM_MID);
        lv_subject_add_observer_obj(subject_hmi_field, hmi_tenant_popup_tenant_id_keyboard_hidden_binding_cb, tenant_id_keyboard, NULL);
        lv_obj_set_style_text_font(tenant_id_keyboard, hmi_font_16, 0);
        lv_obj_add_event_cb(tenant_id_keyboard, hmi_tenant_popup_set_subject_cb_7, LV_EVENT_READY, NULL);
        lv_obj_add_event_cb(tenant_id_keyboard, hmi_settings_on_tenant_save, LV_EVENT_READY, NULL);
        lv_obj_add_event_cb(tenant_id_keyboard, hmi_tenant_popup_set_subject_cb_8, LV_EVENT_CANCEL, NULL);
        lv_obj_add_event_cb(tenant_id_keyboard, hmi_settings_on_tenant_cancel, LV_EVENT_CANCEL, NULL);

        the_root = hmi_overlay_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void hmi_tenant_popup_tenant_short_ta_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, hmi_tenant_popup_hmi_style_input_active_ref, 0, lv_subject_get_int(subject_hmi_field) == 1);
}

static void hmi_tenant_popup_tenant_short_ta_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, hmi_tenant_popup_hmi_style_cursor_off_ref, LV_PART_CURSOR | LV_STATE_FOCUSED, lv_subject_get_int(subject_hmi_field) != 1);
}

static void hmi_tenant_popup_set_subject_cb(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_field, 1);
}

static void hmi_tenant_popup_tenant_id_ta_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, hmi_tenant_popup_hmi_style_input_active_ref, 0, lv_subject_get_int(subject_hmi_field) == 2);
}

static void hmi_tenant_popup_tenant_id_ta_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, hmi_tenant_popup_hmi_style_cursor_off_ref, LV_PART_CURSOR | LV_STATE_FOCUSED, lv_subject_get_int(subject_hmi_field) != 2);
}

static void hmi_tenant_popup_set_subject_cb_2(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_field, 2);
}

static void hmi_tenant_popup_set_subject_cb_3(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_popup, HMI_POPUP_NONE);
}

static void hmi_tenant_popup_set_subject_cb_4(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_popup, HMI_POPUP_NONE);
}

static void hmi_tenant_popup_tenant_short_keyboard_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_hmi_field) != 1);
}

static void hmi_tenant_popup_set_subject_cb_5(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_popup, HMI_POPUP_NONE);
}

static void hmi_tenant_popup_set_subject_cb_6(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_popup, HMI_POPUP_NONE);
}

static void hmi_tenant_popup_tenant_id_keyboard_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_hmi_field) != 2);
}

static void hmi_tenant_popup_set_subject_cb_7(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_popup, HMI_POPUP_NONE);
}

static void hmi_tenant_popup_set_subject_cb_8(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_popup, HMI_POPUP_NONE);
}

