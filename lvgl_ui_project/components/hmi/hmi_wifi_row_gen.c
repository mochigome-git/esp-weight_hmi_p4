/**
 * @file hmi_wifi_row_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "hmi_wifi_row_gen.h"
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

lv_obj_t * hmi_wifi_row_create(lv_obj_t * parent, const char * ssid, const char * signal, int32_t level, bool secure, bool current, lv_color_t color)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if LVGL_UI_PROJECT_CHECK_COMPILE_TARGET(LVGL_UI_PROJECT_TARGET_ALL)
    if (lvgl_ui_project_check_target(LVGL_UI_PROJECT_TARGET_ALL)) {
        lv_obj_t * lv_button_0 = lv_button_create(parent);
        lv_obj_set_name_static(lv_button_0, "hmi_wifi_row_#");
        lv_obj_set_width(lv_button_0, lv_pct(100));
        lv_obj_set_height(lv_button_0, 56);
        lv_obj_set_style_bg_color(lv_button_0, color, 0);
        lv_obj_set_style_shadow_width(lv_button_0, 0, 0);
        lv_obj_set_style_radius(lv_button_0, RADIUS_DEFAULT, 0);
        lv_obj_set_style_pad_hor(lv_button_0, 14, 0);

        lv_obj_t * lv_label_0 = lv_label_create(lv_button_0);
        lv_label_set_text(lv_label_0, ssid);
        lv_obj_set_align(lv_label_0, LV_ALIGN_LEFT_MID);
        lv_obj_set_style_text_color(lv_label_0, COLOR_DARK_TEXT, 0);
        lv_obj_set_style_text_font(lv_label_0, hmi_font_18, 0);

        lv_obj_t * lv_obj_0 = lv_obj_create(lv_button_0);
        lv_obj_set_width(lv_obj_0, LV_SIZE_CONTENT);
        lv_obj_set_height(lv_obj_0, LV_SIZE_CONTENT);
        lv_obj_set_align(lv_obj_0, LV_ALIGN_RIGHT_MID);
        lv_obj_set_flex_flow(lv_obj_0, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_cross_place(lv_obj_0, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_flex_track_place(lv_obj_0, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_pad_column(lv_obj_0, HMI_PAD_S, 0);
        lv_obj_set_clickable(lv_obj_0, false);
        lv_obj_set_scrollable(lv_obj_0, false);
        lv_obj_add_style(lv_obj_0, &hmi_style_clear, 0);
        lv_obj_t * monoicon_0 = monoicon_create(lv_obj_0, icon_lock);
        lv_obj_set_style_image_recolor(monoicon_0, current ? COLOR_DARK_TEXT : HMI_COLOR_TEXT_MUTED, 0);
        lv_obj_set_hidden(monoicon_0, !secure);

        hmi_wifi_icon_create(lv_obj_0, level, COLOR_DARK_TEXT);

        lv_obj_t * lv_label_1 = lv_label_create(lv_obj_0);
        lv_label_set_text(lv_label_1, signal);
        lv_obj_set_style_text_color(lv_label_1, current ? COLOR_DARK_TEXT : HMI_COLOR_TEXT_MUTED, 0);
        lv_obj_set_style_text_font(lv_label_1, hmi_font_14, 0);

        lv_obj_t * monoicon_1 = monoicon_create(lv_obj_0, icon_check);
        lv_obj_set_style_image_recolor(monoicon_1, COLOR_DARK_TEXT, 0);
        lv_obj_set_hidden(monoicon_1, !current);

        the_root = lv_button_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

