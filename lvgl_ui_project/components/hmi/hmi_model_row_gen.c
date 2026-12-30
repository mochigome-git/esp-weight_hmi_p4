/**
 * @file hmi_model_row_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "hmi_model_row_gen.h"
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

lv_obj_t * hmi_model_row_create(lv_obj_t * parent, const char * model, const char * lower, const char * standard, const char * upper)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if LVGL_UI_PROJECT_CHECK_COMPILE_TARGET(LVGL_UI_PROJECT_TARGET_ALL)
    if (lvgl_ui_project_check_target(LVGL_UI_PROJECT_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(parent);
        lv_obj_set_name_static(lv_obj_0, "hmi_model_row_#");
        lv_obj_set_width(lv_obj_0, lv_pct(100));
        lv_obj_set_height(lv_obj_0, 56);
        lv_obj_set_style_pad_hor(lv_obj_0, 14, 0);
        lv_obj_set_style_pad_ver(lv_obj_0, 0, 0);
        lv_obj_set_style_text_color(lv_obj_0, COLOR_DARK_TEXT, 0);
        lv_obj_set_style_text_font(lv_obj_0, hmi_font_18, 0);
        lv_obj_set_scrollable(lv_obj_0, false);

        lv_obj_add_style(lv_obj_0, &hmi_style_card, 0);
        lv_obj_t * lv_label_0 = lv_label_create(lv_obj_0);
        lv_label_set_text(lv_label_0, model);
        lv_obj_set_align(lv_label_0, LV_ALIGN_LEFT_MID);
        lv_obj_set_x(lv_label_0, 0);

        lv_obj_t * lv_label_1 = lv_label_create(lv_obj_0);
        lv_label_set_text(lv_label_1, lower);
        lv_obj_set_align(lv_label_1, LV_ALIGN_LEFT_MID);
        lv_obj_set_x(lv_label_1, 500);

        lv_obj_t * lv_label_2 = lv_label_create(lv_obj_0);
        lv_label_set_text(lv_label_2, standard);
        lv_obj_set_align(lv_label_2, LV_ALIGN_LEFT_MID);
        lv_obj_set_x(lv_label_2, 700);

        lv_obj_t * lv_label_3 = lv_label_create(lv_obj_0);
        lv_label_set_text(lv_label_3, upper);
        lv_obj_set_align(lv_label_3, LV_ALIGN_LEFT_MID);
        lv_obj_set_x(lv_label_3, 900);

        the_root = lv_obj_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

