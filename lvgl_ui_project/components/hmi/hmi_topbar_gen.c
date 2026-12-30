/**
 * @file hmi_topbar_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "hmi_topbar_gen.h"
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

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * hmi_topbar_create(lv_obj_t * parent, const char * title, const char * title_tag)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if LVGL_UI_PROJECT_CHECK_COMPILE_TARGET(LVGL_UI_PROJECT_TARGET_ALL)
    if (lvgl_ui_project_check_target(LVGL_UI_PROJECT_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(parent);
        lv_obj_set_name_static(lv_obj_0, "hmi_topbar_#");
        lv_obj_set_width(lv_obj_0, lv_pct(100));
        lv_obj_set_height(lv_obj_0, 60);
        lv_obj_set_align(lv_obj_0, LV_ALIGN_TOP_LEFT);
        lv_obj_set_style_bg_color(lv_obj_0, COLOR_DARK_PANEL, 0);
        lv_obj_set_style_bg_opa(lv_obj_0, (255 * 100 / 100), 0);
        lv_obj_set_style_border_width(lv_obj_0, 0, 0);
        lv_obj_set_style_radius(lv_obj_0, 0, 0);
        lv_obj_set_style_pad_hor(lv_obj_0, HMI_PAD, 0);
        lv_obj_set_style_pad_ver(lv_obj_0, 0, 0);
        lv_obj_set_scrollable(lv_obj_0, false);

        lv_obj_t * title_lbl = lv_label_create(lv_obj_0);
        lv_obj_set_name(title_lbl, "title_lbl");
        lv_label_set_text(title_lbl, title);
        lv_label_set_translation_tag(title_lbl, title_tag);
        lv_obj_set_align(title_lbl, LV_ALIGN_CENTER);
        lv_obj_set_style_text_color(title_lbl, COLOR_DARK_TEXT, 0);
        lv_obj_set_style_text_font(title_lbl, hmi_font_28, 0);

        the_root = lv_obj_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

