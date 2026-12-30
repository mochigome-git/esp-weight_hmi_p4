/**
 * @file hmi_setting_card_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "hmi_setting_card_gen.h"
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

lv_obj_t * hmi_setting_card_create(lv_obj_t * parent, const char * title, const char * title_tag, const char * value, const char * value_tag, bool read_only)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if LVGL_UI_PROJECT_CHECK_COMPILE_TARGET(LVGL_UI_PROJECT_TARGET_ALL)
    if (lvgl_ui_project_check_target(LVGL_UI_PROJECT_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(parent);
        lv_obj_set_name_static(lv_obj_0, "hmi_setting_card_#");
        lv_obj_set_style_pad_hor(lv_obj_0, 16, 0);
        lv_obj_set_style_pad_ver(lv_obj_0, 10, 0);
        lv_obj_set_style_grid_cell_x_align(lv_obj_0, LV_GRID_ALIGN_STRETCH, 0);
        lv_obj_set_style_grid_cell_y_align(lv_obj_0, LV_GRID_ALIGN_STRETCH, 0);
        lv_obj_set_style_bg_color(lv_obj_0, HMI_COLOR_PANEL_ALT, LV_STATE_PRESSED);
        lv_obj_set_scrollable(lv_obj_0, false);

        lv_obj_add_style(lv_obj_0, &hmi_style_card, 0);
        lv_obj_t * monoicon_0 = monoicon_create(lv_obj_0, icon_chevron_right);
        lv_obj_set_style_image_recolor(monoicon_0, COLOR_ACCENT, 0);
        lv_obj_set_align(monoicon_0, LV_ALIGN_TOP_RIGHT);
        lv_obj_set_hidden(monoicon_0, read_only);

        lv_obj_t * lv_label_0 = lv_label_create(lv_obj_0);
        lv_label_set_text(lv_label_0, title);
        lv_label_set_translation_tag(lv_label_0, title_tag);
        lv_obj_set_align(lv_label_0, LV_ALIGN_TOP_LEFT);
        lv_obj_add_style(lv_label_0, &hmi_style_caption, 0);

        lv_obj_t * value_lbl = lv_label_create(lv_obj_0);
        lv_obj_set_name(value_lbl, "value_lbl");
        lv_label_set_text(value_lbl, value);
        lv_label_set_translation_tag(value_lbl, value_tag);
        lv_obj_set_align(value_lbl, LV_ALIGN_BOTTOM_LEFT);
        lv_obj_set_style_text_color(value_lbl, COLOR_DARK_TEXT, 0);
        lv_obj_set_style_text_font(value_lbl, hmi_font_14, 0);

        the_root = lv_obj_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

