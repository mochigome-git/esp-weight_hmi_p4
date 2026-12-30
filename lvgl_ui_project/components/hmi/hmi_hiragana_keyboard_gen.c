/**
 * @file hmi_hiragana_keyboard_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "hmi_hiragana_keyboard_gen.h"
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

lv_obj_t * hmi_hiragana_keyboard_create(lv_obj_t * parent)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if LVGL_UI_PROJECT_CHECK_COMPILE_TARGET(LVGL_UI_PROJECT_TARGET_ALL)
    if (lvgl_ui_project_check_target(LVGL_UI_PROJECT_TARGET_ALL)) {
        lv_obj_t * lv_buttonmatrix_0 = lv_buttonmatrix_create(parent);
        lv_obj_set_name_static(lv_buttonmatrix_0, "hmi_hiragana_keyboard_#");
        lv_obj_set_width(lv_buttonmatrix_0, 760);
        lv_obj_set_height(lv_buttonmatrix_0, 440);
        lv_obj_set_align(lv_buttonmatrix_0, LV_ALIGN_BOTTOM_MID);
        static const char *lv_buttonmatrix_0_map_0[] = {"", "あ", "か", "さ", "", "\n", "", "た", "な", "は", "", "\n", "123", "ま", "や", "ら", "空白", "\n", "ー", "小゛゜", "わ", "、。？！", "", NULL};
        lv_buttonmatrix_set_map(lv_buttonmatrix_0, lv_buttonmatrix_0_map_0);
        static const lv_buttonmatrix_ctrl_t lv_buttonmatrix_0_ctrl_map_0[] = {LV_BUTTONMATRIX_CTRL_WIDTH_1 | LV_BUTTONMATRIX_CTRL_CHECKED, LV_BUTTONMATRIX_CTRL_WIDTH_1, LV_BUTTONMATRIX_CTRL_WIDTH_1, LV_BUTTONMATRIX_CTRL_WIDTH_1, LV_BUTTONMATRIX_CTRL_WIDTH_1 | LV_BUTTONMATRIX_CTRL_CHECKED, LV_BUTTONMATRIX_CTRL_WIDTH_1 | LV_BUTTONMATRIX_CTRL_CHECKED, LV_BUTTONMATRIX_CTRL_WIDTH_1, LV_BUTTONMATRIX_CTRL_WIDTH_1, LV_BUTTONMATRIX_CTRL_WIDTH_1, LV_BUTTONMATRIX_CTRL_WIDTH_1 | LV_BUTTONMATRIX_CTRL_CHECKED, LV_BUTTONMATRIX_CTRL_WIDTH_1 | LV_BUTTONMATRIX_CTRL_CHECKED, LV_BUTTONMATRIX_CTRL_WIDTH_1, LV_BUTTONMATRIX_CTRL_WIDTH_1, LV_BUTTONMATRIX_CTRL_WIDTH_1, LV_BUTTONMATRIX_CTRL_WIDTH_1 | LV_BUTTONMATRIX_CTRL_CHECKED, LV_BUTTONMATRIX_CTRL_WIDTH_1 | LV_BUTTONMATRIX_CTRL_CHECKED, LV_BUTTONMATRIX_CTRL_WIDTH_1, LV_BUTTONMATRIX_CTRL_WIDTH_1, LV_BUTTONMATRIX_CTRL_WIDTH_1, LV_BUTTONMATRIX_CTRL_WIDTH_1 | LV_BUTTONMATRIX_CTRL_CHECKED};
        lv_buttonmatrix_set_ctrl_map(lv_buttonmatrix_0, lv_buttonmatrix_0_ctrl_map_0);
        lv_obj_set_style_text_font(lv_buttonmatrix_0, hmi_font_28, 0);
        lv_obj_set_style_pad_gap(lv_buttonmatrix_0, SPACE_SM, 0);

        lv_obj_add_style(lv_buttonmatrix_0, &style_panel_dark, 0);
        lv_obj_add_style(lv_buttonmatrix_0, &hmi_style_key, LV_PART_ITEMS);
        lv_obj_add_style(lv_buttonmatrix_0, &hmi_style_key_control, LV_PART_ITEMS | LV_STATE_CHECKED);
        lv_obj_add_style(lv_buttonmatrix_0, &hmi_style_key_pressed, LV_PART_ITEMS | LV_STATE_PRESSED);
        lv_obj_add_event_cb(lv_buttonmatrix_0, hmi_kana_on_key, LV_EVENT_ALL, NULL);

        the_root = lv_buttonmatrix_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

