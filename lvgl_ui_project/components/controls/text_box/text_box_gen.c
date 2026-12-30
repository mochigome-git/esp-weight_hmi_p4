/**
 * @file text_box_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "text_box_gen.h"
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

static lv_style_t * text_box_style_panel_dark_ref; /* set in create(), read by a binding callback */
static lv_style_t * text_box_style_cursor_dark_ref; /* set in create(), read by a binding callback */
static void text_box_lv_textarea_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject);
static void text_box_lv_textarea_0_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * text_box_create(lv_obj_t * parent, const char * text, const char * placeholder)
{
    LV_TRACE_OBJ_CREATE("begin");

    static lv_style_t style_cursor_dark;

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&style_cursor_dark);

        lv_style_set_border_color(&style_cursor_dark, COLOR_DARK_TEXT);

        style_inited = true;
    }


    lv_obj_t * the_root = NULL;

    #if LVGL_UI_PROJECT_CHECK_COMPILE_TARGET(LVGL_UI_PROJECT_TARGET_ALL)
    if (lvgl_ui_project_check_target(LVGL_UI_PROJECT_TARGET_ALL)) {
        lv_obj_t * lv_textarea_0 = lv_textarea_create(parent);
        lv_obj_set_name_static(lv_textarea_0, "text_box_#");
        lv_obj_set_width(lv_textarea_0, 260);
        lv_obj_set_height(lv_textarea_0, 120);
        lv_textarea_set_text(lv_textarea_0, text);
        lv_textarea_set_placeholder_text(lv_textarea_0, placeholder);

        lv_obj_add_style(lv_textarea_0, &style_panel_light, 0);
        lv_obj_add_style(lv_textarea_0, &style_panel_dark, 0);
        text_box_style_panel_dark_ref = &style_panel_dark;
        lv_subject_add_observer_obj(subject_theme_dark, text_box_lv_textarea_0_style_enabled_cb, lv_textarea_0, NULL);
        lv_obj_add_style(lv_textarea_0, &style_text_muted, LV_PART_TEXTAREA_PLACEHOLDER);
        lv_obj_add_style(lv_textarea_0, &style_cursor_dark, LV_PART_CURSOR | LV_STATE_FOCUSED);
        text_box_style_cursor_dark_ref = &style_cursor_dark;
        lv_subject_add_observer_obj(subject_theme_dark, text_box_lv_textarea_0_style_enabled_cb_2, lv_textarea_0, NULL);

        the_root = lv_textarea_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void text_box_lv_textarea_0_style_enabled_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, text_box_style_panel_dark_ref, 0, lv_subject_get_int(subject_theme_dark) == 1);
}

static void text_box_lv_textarea_0_style_enabled_cb_2(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_enabled(obj, text_box_style_cursor_dark_ref, LV_PART_CURSOR | LV_STATE_FOCUSED, lv_subject_get_int(subject_theme_dark) == 1);
}

