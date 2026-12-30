/**
 * @file keyboard_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "keyboard_gen.h"
#include "../../../lvgl_ui_project.h"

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

static lv_style_t * keyboard_style_panel_dark_ref; /* set in create(), read by a binding callback */
static lv_style_t * keyboard_style_kb_key_dark_ref; /* set in create(), read by a binding callback */
static lv_style_t * keyboard_style_kb_key_control_dark_ref; /* set in create(), read by a binding callback */
static void keyboard_lv_keyboard_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void keyboard_lv_keyboard_0_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject);
static void keyboard_lv_keyboard_0_style_enabled_cb_3(lv_observer_t * observer, lv_subject_t * subject);
static void keyboard_lv_obj_1_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * keyboard_create(lv_obj_t * parent, lv_obj_t * textarea, lv_keyboard_mode_t mode, bool numbers)
{
    LV_TRACE_OBJ_CREATE("begin");

    static lv_style_t style_kb_key_light;
    static lv_style_t style_kb_key_dark;
    static lv_style_t style_kb_key_accent;
    static lv_style_t style_kb_key_control_dark;
    static lv_style_t style_kb_key_pressed;
    static lv_style_t style_keyboard;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&style_kb_key_light);
        lv_style_init(&style_kb_key_dark);
        lv_style_init(&style_kb_key_accent);
        lv_style_init(&style_kb_key_control_dark);
        lv_style_init(&style_kb_key_pressed);
        lv_style_init(&style_keyboard);

        lv_style_set_bg_color(&style_kb_key_light, COLOR_LIGHT_BG);
        lv_style_set_text_color(&style_kb_key_light, COLOR_LIGHT_TEXT);
        lv_style_set_radius(&style_kb_key_light, RADIUS_DEFAULT);
        lv_style_set_border_width(&style_kb_key_light, 0);
        lv_style_set_bg_color(&style_kb_key_dark, COLOR_DARK_BG);
        lv_style_set_text_color(&style_kb_key_dark, COLOR_DARK_TEXT);
        lv_style_set_radius(&style_kb_key_dark, RADIUS_DEFAULT);
        lv_style_set_border_width(&style_kb_key_dark, 0);
        lv_style_set_bg_color(&style_kb_key_accent, COLOR_ACCENT);
        lv_style_set_text_color(&style_kb_key_accent, COLOR_ACCENT_TEXT);
        lv_style_set_bg_color(&style_kb_key_control_dark, COLOR_DARK_KEY);
        lv_style_set_recolor(&style_kb_key_pressed, COLOR_TRACK);
        lv_style_set_recolor_opa(&style_kb_key_pressed, (255 * 40 / 100));
        lv_style_set_pad_gap(&style_keyboard, SPACE_XS);
        lv_style_set_pad_all(&style_keyboard, SPACE_MD);
        lv_style_set_radius(&style_keyboard, 0);

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    #if LVGL_UI_PROJECT_CHECK_COMPILE_TARGET(LVGL_UI_PROJECT_TARGET_ALL)
    if (lvgl_ui_project_check_target(LVGL_UI_PROJECT_TARGET_ALL)) {
        lv_obj_t * lv_keyboard_0 = lv_keyboard_create(parent);
        lv_obj_set_name_static(lv_keyboard_0, "keyboard_#");
        lv_keyboard_set_mode(lv_keyboard_0, mode);
        lv_keyboard_set_textarea(lv_keyboard_0, textarea);
        lv_obj_set_width(lv_keyboard_0, lv_pct(100));
        lv_obj_set_height(lv_keyboard_0, lv_pct(50));
        lv_obj_set_align(lv_keyboard_0, LV_ALIGN_BOTTOM_MID);

        lv_obj_add_event_cb(lv_keyboard_0, hmi_keyboard_on_event, LV_EVENT_SIZE_CHANGED, NULL);
        lv_obj_add_style(lv_keyboard_0, &style_keyboard, 0);
        lv_obj_add_style(lv_keyboard_0, &style_panel_light, 0);
        lv_obj_add_style(lv_keyboard_0, &style_panel_dark, 0);
        keyboard_style_panel_dark_ref = &style_panel_dark;
        lv_subject_add_observer_obj(subject_theme_dark, keyboard_lv_keyboard_0_style_enabled_cb, lv_keyboard_0, NULL);
        lv_obj_add_style(lv_keyboard_0, &style_kb_key_light, LV_PART_ITEMS);
        lv_obj_add_style(lv_keyboard_0, &style_kb_key_dark, LV_PART_ITEMS);
        keyboard_style_kb_key_dark_ref = &style_kb_key_dark;
        lv_subject_add_observer_obj(subject_theme_dark, keyboard_lv_keyboard_0_style_enabled_cb_2, lv_keyboard_0, NULL);
        lv_obj_add_style(lv_keyboard_0, &style_kb_key_accent, LV_PART_ITEMS | LV_STATE_CHECKED);
        lv_obj_add_style(lv_keyboard_0, &style_kb_key_control_dark, LV_PART_ITEMS | LV_STATE_CHECKED);
        keyboard_style_kb_key_control_dark_ref = &style_kb_key_control_dark;
        lv_subject_add_observer_obj(subject_theme_dark, keyboard_lv_keyboard_0_style_enabled_cb_3, lv_keyboard_0, NULL);
        lv_obj_add_style(lv_keyboard_0, &style_kb_key_pressed, LV_PART_ITEMS | LV_STATE_PRESSED);
        lv_obj_t * lv_obj_0 = lv_obj_create(lv_keyboard_0);
        lv_obj_set_width(lv_obj_0, lv_pct(25));
        lv_obj_set_height(lv_obj_0, lv_pct(25));
        lv_obj_set_align(lv_obj_0, LV_ALIGN_BOTTOM_LEFT);
        lv_obj_set_clickable(lv_obj_0, false);
        lv_obj_set_scrollable(lv_obj_0, false);
        lv_obj_set_style_bg_opa(lv_obj_0, 0, 0);
        lv_obj_set_style_border_width(lv_obj_0, 0, 0);
        lv_obj_set_style_pad_all(lv_obj_0, 0, 0);
        lv_obj_set_hidden(lv_obj_0, numbers);
        lv_obj_t * lv_obj_1 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_1, lv_pct(50));
        lv_obj_set_height(lv_obj_1, lv_pct(100));
        lv_obj_set_align(lv_obj_1, LV_ALIGN_BOTTOM_RIGHT);
        lv_obj_set_scrollable(lv_obj_1, false);
        lv_obj_set_style_radius(lv_obj_1, 0, 0);
        lv_obj_set_style_border_width(lv_obj_1, 0, 0);
        lv_subject_add_observer_obj(subject_theme_dark, keyboard_lv_obj_1_style_bg_color_binding_cb, lv_obj_1, NULL);

        the_root = lv_keyboard_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void keyboard_lv_keyboard_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, keyboard_style_panel_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void keyboard_lv_keyboard_0_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, keyboard_style_kb_key_dark_ref, LV_PART_ITEMS, lv_subject_get_int(subject_theme_dark) == 1);
}

static void keyboard_lv_keyboard_0_style_enabled_cb_3(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, keyboard_style_kb_key_control_dark_ref, LV_PART_ITEMS | LV_STATE_CHECKED, lv_subject_get_int(subject_theme_dark) == 1);
}

static void keyboard_lv_obj_1_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_bg_color(obj, lv_subject_get_int(subject_theme_dark) == 1 ? COLOR_DARK_PANEL : COLOR_LIGHT_PANEL, 0);
}

