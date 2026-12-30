/**
 * @file hmi_models_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "hmi_models_gen.h"
#include "../lvgl_ui_project.h"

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

lv_obj_t * hmi_models_create(void)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if LVGL_UI_PROJECT_CHECK_COMPILE_TARGET(LVGL_UI_PROJECT_TARGET_ALL)
    if (lvgl_ui_project_check_target(LVGL_UI_PROJECT_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(NULL);
        lv_obj_set_name_static(lv_obj_0, "hmi_models_#");
        lv_obj_set_scrollable(lv_obj_0, false);

        lv_obj_add_style(lv_obj_0, &hmi_style_screen, 0);
        lv_obj_t * hmi_topbar_0 = hmi_topbar_create(lv_obj_0, "Models (3)", "sample_models_title");
        lv_obj_t * button_0 = button_create(hmi_topbar_0, "back", "settings_back", hmi_font_14, icon_chevron_left, HMI_COLOR_PANEL_ALT, COLOR_ACCENT_TEXT, RADIUS_DEFAULT);
        lv_obj_set_width(button_0, 120);
        lv_obj_set_align(button_0, LV_ALIGN_LEFT_MID);
        lv_obj_set_height(button_0, 40);
        lv_obj_add_screen_create_event(button_0, LV_EVENT_CLICKED, hmi_main_create, LV_SCREEN_LOAD_ANIM_NONE, 0, 0);

        lv_obj_t * button_1 = button_create(hmi_topbar_0, "New Model", "models_new", hmi_font_14, icon_plus, HMI_COLOR_PASS_DARK, COLOR_ACCENT_TEXT, RADIUS_DEFAULT);
        lv_obj_set_width(button_1, 180);
        lv_obj_set_height(button_1, 40);
        lv_obj_set_align(button_1, LV_ALIGN_RIGHT_MID);
        lv_obj_add_event_cb(button_1, hmi_models_on_new, LV_EVENT_CLICKED, NULL);
        lv_obj_add_screen_create_event(button_1, LV_EVENT_CLICKED, hmi_model_edit_create, LV_SCREEN_LOAD_ANIM_NONE, 0, 0);

        lv_obj_t * list = lv_obj_create(lv_obj_0);
        lv_obj_set_name(list, "list");
        lv_obj_set_width(list, 1280);
        lv_obj_set_height(list, 740);
        lv_obj_set_y(list, 60);
        lv_obj_set_flex_flow(list, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_pad_row(list, HMI_PAD_S, 0);
        lv_obj_add_style(list, &hmi_style_area, 0);
        lv_obj_t * lv_obj_1 = lv_obj_create(list);
        lv_obj_set_width(lv_obj_1, lv_pct(100));
        lv_obj_set_height(lv_obj_1, 28);
        lv_obj_set_style_pad_hor(lv_obj_1, 14, 0);
        lv_obj_set_style_pad_ver(lv_obj_1, 4, 0);
        lv_obj_set_style_text_font(lv_obj_1, hmi_font_14, 0);
        lv_obj_set_style_text_color(lv_obj_1, HMI_COLOR_TEXT_DIM, 0);
        lv_obj_set_scrollable(lv_obj_1, false);
        lv_obj_add_style(lv_obj_1, &hmi_style_clear, 0);
        lv_obj_t * lv_label_0 = lv_label_create(lv_obj_1);
        lv_label_set_text(lv_label_0, "name");
        lv_label_set_translation_tag(lv_label_0, "models_col_name");
        lv_obj_set_align(lv_label_0, LV_ALIGN_LEFT_MID);
        lv_obj_set_x(lv_label_0, 0);

        lv_obj_t * lv_label_1 = lv_label_create(lv_obj_1);
        lv_label_set_text(lv_label_1, "lower");
        lv_label_set_translation_tag(lv_label_1, "models_col_lower");
        lv_obj_set_align(lv_label_1, LV_ALIGN_LEFT_MID);
        lv_obj_set_x(lv_label_1, 500);

        lv_obj_t * lv_label_2 = lv_label_create(lv_obj_1);
        lv_label_set_text(lv_label_2, "standard");
        lv_label_set_translation_tag(lv_label_2, "models_col_standard");
        lv_obj_set_align(lv_label_2, LV_ALIGN_LEFT_MID);
        lv_obj_set_x(lv_label_2, 700);

        lv_obj_t * lv_label_3 = lv_label_create(lv_obj_1);
        lv_label_set_text(lv_label_3, "upper");
        lv_label_set_translation_tag(lv_label_3, "models_col_upper");
        lv_obj_set_align(lv_label_3, LV_ALIGN_LEFT_MID);
        lv_obj_set_x(lv_label_3, 900);

        lv_obj_t * hmi_model_row_0 = hmi_model_row_create(list, "200g sachet", "195.0", "200.0", "205.0");
        lv_obj_add_event_cb(hmi_model_row_0, hmi_models_on_row_click, LV_EVENT_CLICKED, "0");
        lv_obj_add_screen_create_event(hmi_model_row_0, LV_EVENT_CLICKED, hmi_model_edit_create, LV_SCREEN_LOAD_ANIM_NONE, 0, 0);

        lv_obj_t * hmi_model_row_1 = hmi_model_row_create(list, "500g pouch", "490.0", "500.0", "510.0");
        lv_obj_add_event_cb(hmi_model_row_1, hmi_models_on_row_click, LV_EVENT_CLICKED, "1");
        lv_obj_add_screen_create_event(hmi_model_row_1, LV_EVENT_CLICKED, hmi_model_edit_create, LV_SCREEN_LOAD_ANIM_NONE, 0, 0);

        lv_obj_t * hmi_model_row_2 = hmi_model_row_create(list, "1kg bag", "985.0", "1000.0", "1015.0");
        lv_obj_add_event_cb(hmi_model_row_2, hmi_models_on_row_click, LV_EVENT_CLICKED, "2");
        lv_obj_add_screen_create_event(hmi_model_row_2, LV_EVENT_CLICKED, hmi_model_edit_create, LV_SCREEN_LOAD_ANIM_NONE, 0, 0);

        lv_obj_add_event_cb(lv_obj_0, hmi_models_on_screen_load, LV_EVENT_SCREEN_LOADED, NULL);

        the_root = lv_obj_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

