/**
 * @file hmi_model_edit_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "hmi_model_edit_gen.h"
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

static void hmi_model_edit_set_subject_cb(lv_event_t * e);
static void hmi_model_edit_set_subject_cb_2(lv_event_t * e);
static void hmi_model_edit_hmi_name_popup_0_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * hmi_model_edit_create(void)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if LVGL_UI_PROJECT_CHECK_COMPILE_TARGET(LVGL_UI_PROJECT_TARGET_ALL)
    if (lvgl_ui_project_check_target(LVGL_UI_PROJECT_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(NULL);
        lv_obj_set_name_static(lv_obj_0, "hmi_model_edit_#");
        lv_obj_set_scrollable(lv_obj_0, false);

        lv_obj_add_style(lv_obj_0, &hmi_style_screen, 0);
        lv_obj_t * topbar = hmi_topbar_create(lv_obj_0, "New Model", "edit_title_new");
        lv_obj_set_name(topbar, "topbar");

        lv_obj_t * lv_obj_1 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_1, 560);
        lv_obj_set_height(lv_obj_1, 740);
        lv_obj_set_y(lv_obj_1, 60);
        lv_obj_set_flex_flow(lv_obj_1, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_pad_row(lv_obj_1, HMI_PAD_S, 0);
        lv_obj_set_scrollable(lv_obj_1, false);
        lv_obj_add_style(lv_obj_1, &hmi_style_area, 0);
        lv_obj_t * name_field = hmi_edit_field_create(lv_obj_1, "model name", "edit_field_name", "-");
        lv_obj_set_name(name_field, "name_field");
        lv_obj_set_style_bg_color(name_field, HMI_COLOR_HIGH_DARK, 0);
        lv_obj_add_event_cb(name_field, hmi_model_edit_set_subject_cb, LV_EVENT_CLICKED, NULL);
        lv_obj_add_event_cb(name_field, hmi_model_edit_set_subject_cb_2, LV_EVENT_CLICKED, NULL);
        lv_obj_add_event_cb(name_field, hmi_model_edit_on_field_click, LV_EVENT_CLICKED, "0");

        lv_obj_t * lower_field = hmi_edit_field_create(lv_obj_1, "lower limit", "edit_field_lower", "0");
        lv_obj_set_name(lower_field, "lower_field");
        lv_obj_add_event_cb(lower_field, hmi_model_edit_on_field_click, LV_EVENT_CLICKED, "1");

        lv_obj_t * standard_field = hmi_edit_field_create(lv_obj_1, "standard", "edit_field_std", "0");
        lv_obj_set_name(standard_field, "standard_field");
        lv_obj_add_event_cb(standard_field, hmi_model_edit_on_field_click, LV_EVENT_CLICKED, "2");

        lv_obj_t * upper_field = hmi_edit_field_create(lv_obj_1, "upper limit", "edit_field_upper", "0");
        lv_obj_set_name(upper_field, "upper_field");
        lv_obj_add_event_cb(upper_field, hmi_model_edit_on_field_click, LV_EVENT_CLICKED, "3");

        lv_obj_t * lv_obj_2 = lv_obj_create(lv_obj_1);
        lv_obj_set_width(lv_obj_2, lv_pct(100));
        lv_obj_set_height(lv_obj_2, 28);
        lv_obj_set_flex_flow(lv_obj_2, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_flex_main_place(lv_obj_2, LV_FLEX_ALIGN_START, 0);
        lv_obj_set_style_flex_cross_place(lv_obj_2, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_flex_track_place(lv_obj_2, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_pad_column(lv_obj_2, 4, 0);
        lv_obj_set_clickable(lv_obj_2, false);
        lv_obj_set_scrollable(lv_obj_2, false);
        lv_obj_add_style(lv_obj_2, &hmi_style_clear, 0);
        lv_obj_t * status_icon = monoicon_create(lv_obj_2, icon_check);
        lv_obj_set_name(status_icon, "status_icon");
        lv_obj_set_style_image_recolor(status_icon, HMI_COLOR_PASS, 0);
        lv_obj_set_hidden(status_icon, true);

        lv_obj_t * status_lbl = lv_label_create(lv_obj_2);
        lv_obj_set_name(status_lbl, "status_lbl");
        lv_label_set_text(status_lbl, "name is empty");
        lv_label_set_translation_tag(status_lbl, "edit_status_name_empty");
        lv_obj_set_style_text_font(status_lbl, hmi_font_14, 0);
        lv_obj_set_style_text_color(status_lbl, HMI_COLOR_HIGH, 0);

        lv_obj_t * delete_btn = button_create(lv_obj_0, "delete model", "edit_delete_btn", hmi_font_18, icon_trash, HMI_COLOR_HIGH_DARK, COLOR_ACCENT_TEXT, RADIUS_DEFAULT);
        lv_obj_set_name(delete_btn, "delete_btn");
        lv_obj_set_width(delete_btn, 520);
        lv_obj_set_height(delete_btn, 60);
        lv_obj_set_x(delete_btn, 12);
        lv_obj_set_y(delete_btn, 728);
        lv_obj_set_hidden(delete_btn, true);
        lv_obj_add_event_cb(delete_btn, hmi_model_edit_on_delete, LV_EVENT_CLICKED, NULL);

        lv_obj_t * lv_obj_3 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_3, 720);
        lv_obj_set_height(lv_obj_3, 740);
        lv_obj_set_align(lv_obj_3, LV_ALIGN_TOP_RIGHT);
        lv_obj_set_y(lv_obj_3, 60);
        lv_obj_set_style_layout(lv_obj_3, LV_LAYOUT_GRID, 0);
        static const int32_t lv_obj_3_style_grid_column_dsc_array_0[] = {LV_GRID_FR(1), LV_GRID_FR(1), LV_GRID_FR(1), LV_GRID_TEMPLATE_LAST};
        lv_obj_set_style_grid_column_dsc_array(lv_obj_3, lv_obj_3_style_grid_column_dsc_array_0, 0);
        static const int32_t lv_obj_3_style_grid_row_dsc_array_0[] = {LV_GRID_FR(1), LV_GRID_FR(1), LV_GRID_FR(1), LV_GRID_FR(1), LV_GRID_FR(1), LV_GRID_TEMPLATE_LAST};
        lv_obj_set_style_grid_row_dsc_array(lv_obj_3, lv_obj_3_style_grid_row_dsc_array_0, 0);
        lv_obj_set_style_pad_gap(lv_obj_3, HMI_PAD_S, 0);
        lv_obj_set_scrollable(lv_obj_3, false);
        lv_obj_add_style(lv_obj_3, &hmi_style_area, 0);
        lv_obj_t * button_0 = button_create(lv_obj_3, "7", "", hmi_font_32, NULL, HMI_COLOR_PANEL_ALT, COLOR_ACCENT_TEXT, RADIUS_DEFAULT);
        lv_obj_set_style_grid_cell_x_align(button_0, LV_GRID_ALIGN_STRETCH, 0);
        lv_obj_set_style_grid_cell_column_pos(button_0, 0, 0);
        lv_obj_set_style_grid_cell_y_align(button_0, LV_GRID_ALIGN_STRETCH, 0);
        lv_obj_set_style_grid_cell_row_pos(button_0, 0, 0);
        lv_obj_add_event_cb(button_0, hmi_model_edit_on_numpad_btn, LV_EVENT_CLICKED, "7");

        lv_obj_t * button_1 = button_create(lv_obj_3, "8", "", hmi_font_32, NULL, HMI_COLOR_PANEL_ALT, COLOR_ACCENT_TEXT, RADIUS_DEFAULT);
        lv_obj_set_style_grid_cell_x_align(button_1, LV_GRID_ALIGN_STRETCH, 0);
        lv_obj_set_style_grid_cell_column_pos(button_1, 1, 0);
        lv_obj_set_style_grid_cell_y_align(button_1, LV_GRID_ALIGN_STRETCH, 0);
        lv_obj_set_style_grid_cell_row_pos(button_1, 0, 0);
        lv_obj_add_event_cb(button_1, hmi_model_edit_on_numpad_btn, LV_EVENT_CLICKED, "8");

        lv_obj_t * button_2 = button_create(lv_obj_3, "9", "", hmi_font_32, NULL, HMI_COLOR_PANEL_ALT, COLOR_ACCENT_TEXT, RADIUS_DEFAULT);
        lv_obj_set_style_grid_cell_x_align(button_2, LV_GRID_ALIGN_STRETCH, 0);
        lv_obj_set_style_grid_cell_column_pos(button_2, 2, 0);
        lv_obj_set_style_grid_cell_y_align(button_2, LV_GRID_ALIGN_STRETCH, 0);
        lv_obj_set_style_grid_cell_row_pos(button_2, 0, 0);
        lv_obj_add_event_cb(button_2, hmi_model_edit_on_numpad_btn, LV_EVENT_CLICKED, "9");

        lv_obj_t * button_3 = button_create(lv_obj_3, "4", "", hmi_font_32, NULL, HMI_COLOR_PANEL_ALT, COLOR_ACCENT_TEXT, RADIUS_DEFAULT);
        lv_obj_set_style_grid_cell_x_align(button_3, LV_GRID_ALIGN_STRETCH, 0);
        lv_obj_set_style_grid_cell_column_pos(button_3, 0, 0);
        lv_obj_set_style_grid_cell_y_align(button_3, LV_GRID_ALIGN_STRETCH, 0);
        lv_obj_set_style_grid_cell_row_pos(button_3, 1, 0);
        lv_obj_add_event_cb(button_3, hmi_model_edit_on_numpad_btn, LV_EVENT_CLICKED, "4");

        lv_obj_t * button_4 = button_create(lv_obj_3, "5", "", hmi_font_32, NULL, HMI_COLOR_PANEL_ALT, COLOR_ACCENT_TEXT, RADIUS_DEFAULT);
        lv_obj_set_style_grid_cell_x_align(button_4, LV_GRID_ALIGN_STRETCH, 0);
        lv_obj_set_style_grid_cell_column_pos(button_4, 1, 0);
        lv_obj_set_style_grid_cell_y_align(button_4, LV_GRID_ALIGN_STRETCH, 0);
        lv_obj_set_style_grid_cell_row_pos(button_4, 1, 0);
        lv_obj_add_event_cb(button_4, hmi_model_edit_on_numpad_btn, LV_EVENT_CLICKED, "5");

        lv_obj_t * button_5 = button_create(lv_obj_3, "6", "", hmi_font_32, NULL, HMI_COLOR_PANEL_ALT, COLOR_ACCENT_TEXT, RADIUS_DEFAULT);
        lv_obj_set_style_grid_cell_x_align(button_5, LV_GRID_ALIGN_STRETCH, 0);
        lv_obj_set_style_grid_cell_column_pos(button_5, 2, 0);
        lv_obj_set_style_grid_cell_y_align(button_5, LV_GRID_ALIGN_STRETCH, 0);
        lv_obj_set_style_grid_cell_row_pos(button_5, 1, 0);
        lv_obj_add_event_cb(button_5, hmi_model_edit_on_numpad_btn, LV_EVENT_CLICKED, "6");

        lv_obj_t * button_6 = button_create(lv_obj_3, "1", "", hmi_font_32, NULL, HMI_COLOR_PANEL_ALT, COLOR_ACCENT_TEXT, RADIUS_DEFAULT);
        lv_obj_set_style_grid_cell_x_align(button_6, LV_GRID_ALIGN_STRETCH, 0);
        lv_obj_set_style_grid_cell_column_pos(button_6, 0, 0);
        lv_obj_set_style_grid_cell_y_align(button_6, LV_GRID_ALIGN_STRETCH, 0);
        lv_obj_set_style_grid_cell_row_pos(button_6, 2, 0);
        lv_obj_add_event_cb(button_6, hmi_model_edit_on_numpad_btn, LV_EVENT_CLICKED, "1");

        lv_obj_t * button_7 = button_create(lv_obj_3, "2", "", hmi_font_32, NULL, HMI_COLOR_PANEL_ALT, COLOR_ACCENT_TEXT, RADIUS_DEFAULT);
        lv_obj_set_style_grid_cell_x_align(button_7, LV_GRID_ALIGN_STRETCH, 0);
        lv_obj_set_style_grid_cell_column_pos(button_7, 1, 0);
        lv_obj_set_style_grid_cell_y_align(button_7, LV_GRID_ALIGN_STRETCH, 0);
        lv_obj_set_style_grid_cell_row_pos(button_7, 2, 0);
        lv_obj_add_event_cb(button_7, hmi_model_edit_on_numpad_btn, LV_EVENT_CLICKED, "2");

        lv_obj_t * button_8 = button_create(lv_obj_3, "3", "", hmi_font_32, NULL, HMI_COLOR_PANEL_ALT, COLOR_ACCENT_TEXT, RADIUS_DEFAULT);
        lv_obj_set_style_grid_cell_x_align(button_8, LV_GRID_ALIGN_STRETCH, 0);
        lv_obj_set_style_grid_cell_column_pos(button_8, 2, 0);
        lv_obj_set_style_grid_cell_y_align(button_8, LV_GRID_ALIGN_STRETCH, 0);
        lv_obj_set_style_grid_cell_row_pos(button_8, 2, 0);
        lv_obj_add_event_cb(button_8, hmi_model_edit_on_numpad_btn, LV_EVENT_CLICKED, "3");

        lv_obj_t * button_9 = button_create(lv_obj_3, ".", "", hmi_font_32, NULL, HMI_COLOR_PANEL_ALT, COLOR_ACCENT_TEXT, RADIUS_DEFAULT);
        lv_obj_set_style_grid_cell_x_align(button_9, LV_GRID_ALIGN_STRETCH, 0);
        lv_obj_set_style_grid_cell_column_pos(button_9, 0, 0);
        lv_obj_set_style_grid_cell_y_align(button_9, LV_GRID_ALIGN_STRETCH, 0);
        lv_obj_set_style_grid_cell_row_pos(button_9, 3, 0);
        lv_obj_add_event_cb(button_9, hmi_model_edit_on_numpad_btn, LV_EVENT_CLICKED, ".");

        lv_obj_t * button_10 = button_create(lv_obj_3, "0", "", hmi_font_32, NULL, HMI_COLOR_PANEL_ALT, COLOR_ACCENT_TEXT, RADIUS_DEFAULT);
        lv_obj_set_style_grid_cell_x_align(button_10, LV_GRID_ALIGN_STRETCH, 0);
        lv_obj_set_style_grid_cell_column_pos(button_10, 1, 0);
        lv_obj_set_style_grid_cell_y_align(button_10, LV_GRID_ALIGN_STRETCH, 0);
        lv_obj_set_style_grid_cell_row_pos(button_10, 3, 0);
        lv_obj_add_event_cb(button_10, hmi_model_edit_on_numpad_btn, LV_EVENT_CLICKED, "0");

        lv_obj_t * button_11 = button_create(lv_obj_3, "", "", hmi_font_14, icon_backspace, HMI_COLOR_PANEL_ALT, COLOR_ACCENT_TEXT, RADIUS_DEFAULT);
        lv_obj_set_style_grid_cell_x_align(button_11, LV_GRID_ALIGN_STRETCH, 0);
        lv_obj_set_style_grid_cell_column_pos(button_11, 2, 0);
        lv_obj_set_style_grid_cell_y_align(button_11, LV_GRID_ALIGN_STRETCH, 0);
        lv_obj_set_style_grid_cell_row_pos(button_11, 3, 0);
        lv_obj_add_event_cb(button_11, hmi_model_edit_on_numpad_btn, LV_EVENT_CLICKED, "B");

        lv_obj_t * button_12 = button_create(lv_obj_3, "cancel", "edit_action_cancel", hmi_font_18, NULL, HMI_COLOR_HIGH_DARK, COLOR_ACCENT_TEXT, RADIUS_DEFAULT);
        lv_obj_set_style_grid_cell_x_align(button_12, LV_GRID_ALIGN_STRETCH, 0);
        lv_obj_set_style_grid_cell_column_pos(button_12, 0, 0);
        lv_obj_set_style_grid_cell_y_align(button_12, LV_GRID_ALIGN_STRETCH, 0);
        lv_obj_set_style_grid_cell_row_pos(button_12, 4, 0);
        lv_obj_add_screen_create_event(button_12, LV_EVENT_CLICKED, hmi_models_create, LV_SCREEN_LOAD_ANIM_NONE, 0, 0);

        lv_obj_t * button_13 = button_create(lv_obj_3, "clr", "edit_action_clr", hmi_font_18, NULL, HMI_COLOR_PANEL_ALT, COLOR_ACCENT_TEXT, RADIUS_DEFAULT);
        lv_obj_set_style_grid_cell_x_align(button_13, LV_GRID_ALIGN_STRETCH, 0);
        lv_obj_set_style_grid_cell_column_pos(button_13, 1, 0);
        lv_obj_set_style_grid_cell_y_align(button_13, LV_GRID_ALIGN_STRETCH, 0);
        lv_obj_set_style_grid_cell_row_pos(button_13, 4, 0);
        lv_obj_add_event_cb(button_13, hmi_model_edit_on_numpad_btn, LV_EVENT_CLICKED, "C");

        lv_obj_t * button_14 = button_create(lv_obj_3, "save", "edit_action_save", hmi_font_18, NULL, HMI_COLOR_PASS_DARK, COLOR_ACCENT_TEXT, RADIUS_DEFAULT);
        lv_obj_set_style_grid_cell_x_align(button_14, LV_GRID_ALIGN_STRETCH, 0);
        lv_obj_set_style_grid_cell_column_pos(button_14, 2, 0);
        lv_obj_set_style_grid_cell_y_align(button_14, LV_GRID_ALIGN_STRETCH, 0);
        lv_obj_set_style_grid_cell_row_pos(button_14, 4, 0);
        lv_obj_add_event_cb(button_14, hmi_model_edit_on_numpad_btn, LV_EVENT_CLICKED, "S");

        lv_obj_t * hmi_name_popup_0 = hmi_name_popup_create(lv_obj_0);
        lv_subject_add_observer_obj(subject_hmi_popup, hmi_model_edit_hmi_name_popup_0_hidden_binding_cb, hmi_name_popup_0, NULL);

        lv_obj_add_event_cb(lv_obj_0, hmi_model_edit_on_screen_load, LV_EVENT_SCREEN_LOADED, NULL);

        the_root = lv_obj_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void hmi_model_edit_set_subject_cb(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_popup, HMI_POPUP_NAME);
}

static void hmi_model_edit_set_subject_cb_2(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_field, 1);
}

static void hmi_model_edit_hmi_name_popup_0_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_hmi_popup) != HMI_POPUP_NAME);
}

