/**
 * @file hmi_keyboard_gen.c
 * @brief Template source file for LVGL objects
 */

/*********************
 *      INCLUDES
 *********************/

#include "hmi_keyboard_gen.h"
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

static void hmi_keyboard_layout_abc_btn_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void hmi_keyboard_set_subject_cb(lv_event_t * e);
static void hmi_keyboard_layout_12key_btn_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void hmi_keyboard_set_subject_cb_2(lv_event_t * e);
static void hmi_keyboard_layout_qwerty_btn_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void hmi_keyboard_set_subject_cb_3(lv_event_t * e);
static void hmi_keyboard_kana_hira_btn_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void hmi_keyboard_kana_hira_btn_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void hmi_keyboard_set_subject_cb_4(lv_event_t * e);
static void hmi_keyboard_kana_kata_btn_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void hmi_keyboard_kana_kata_btn_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void hmi_keyboard_set_subject_cb_5(lv_event_t * e);
static void hmi_keyboard_abc_keyboard_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void hmi_keyboard_hira_12key_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void hmi_keyboard_kata_12key_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void hmi_keyboard_hira_qwerty_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);
static void hmi_keyboard_kata_qwerty_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject);

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * hmi_keyboard_create(lv_obj_t * parent, lv_obj_t * textarea, lv_keyboard_mode_t mode, bool numbers, bool japanese)
{
    LV_TRACE_OBJ_CREATE("begin");


    lv_obj_t * the_root = NULL;

    #if LVGL_UI_PROJECT_CHECK_COMPILE_TARGET(LVGL_UI_PROJECT_TARGET_ALL)
    if (lvgl_ui_project_check_target(LVGL_UI_PROJECT_TARGET_ALL)) {
        lv_obj_t * lv_obj_0 = lv_obj_create(parent);
        lv_obj_set_name_static(lv_obj_0, "hmi_keyboard_#");
        lv_obj_set_width(lv_obj_0, lv_pct(100));
        lv_obj_set_height(lv_obj_0, LV_SIZE_CONTENT);
        lv_obj_set_align(lv_obj_0, LV_ALIGN_BOTTOM_MID);
        lv_obj_set_scrollable(lv_obj_0, false);

        lv_obj_add_style(lv_obj_0, &hmi_style_clear, 0);
        lv_obj_t * english_keyboard = keyboard_create(lv_obj_0, textarea, mode, numbers);
        lv_obj_set_name(english_keyboard, "english_keyboard");
        lv_obj_set_height(english_keyboard, 360);
        lv_obj_set_align(english_keyboard, LV_ALIGN_TOP_MID);
        lv_obj_set_event_bubble(english_keyboard, true);
        lv_obj_set_hidden(english_keyboard, japanese);
        lv_obj_set_style_text_font(english_keyboard, hmi_font_16, 0);

        lv_obj_t * lv_obj_1 = lv_obj_create(lv_obj_0);
        lv_obj_set_width(lv_obj_1, lv_pct(100));
        lv_obj_set_height(lv_obj_1, LV_SIZE_CONTENT);
        lv_obj_set_event_bubble(lv_obj_1, true);
        lv_obj_set_flex_flow(lv_obj_1, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_style_flex_cross_place(lv_obj_1, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_flex_track_place(lv_obj_1, LV_FLEX_ALIGN_CENTER, 0);
        lv_obj_set_style_pad_row(lv_obj_1, HMI_PAD_S, 0);
        lv_obj_set_scrollable(lv_obj_1, false);
        lv_obj_set_hidden(lv_obj_1, !japanese);
        lv_obj_add_style(lv_obj_1, &hmi_style_clear, 0);
        lv_obj_t * lv_obj_2 = lv_obj_create(lv_obj_1);
        lv_obj_set_width(lv_obj_2, LV_SIZE_CONTENT);
        lv_obj_set_height(lv_obj_2, LV_SIZE_CONTENT);
        lv_obj_set_flex_flow(lv_obj_2, LV_FLEX_FLOW_ROW);
        lv_obj_set_style_pad_column(lv_obj_2, HMI_PAD_S, 0);
        lv_obj_set_scrollable(lv_obj_2, false);
        lv_obj_add_style(lv_obj_2, &hmi_style_clear, 0);
        lv_obj_t * layout_abc_btn = button_create(lv_obj_2, "ABC", "", hmi_font_18, NULL, COLOR_ACCENT, COLOR_ACCENT_TEXT, RADIUS_DEFAULT);
        lv_obj_set_name(layout_abc_btn, "layout_abc_btn");
        lv_obj_set_width(layout_abc_btn, 120);
        lv_obj_set_height(layout_abc_btn, 44);
        lv_subject_add_observer_obj(subject_hmi_layout, hmi_keyboard_layout_abc_btn_style_bg_color_binding_cb, layout_abc_btn, NULL);
        lv_obj_add_event_cb(layout_abc_btn, hmi_keyboard_set_subject_cb, LV_EVENT_CLICKED, NULL);

        lv_obj_t * layout_12key_btn = button_create(lv_obj_2, "12キー", "", hmi_font_18, NULL, COLOR_ACCENT, COLOR_ACCENT_TEXT, RADIUS_DEFAULT);
        lv_obj_set_name(layout_12key_btn, "layout_12key_btn");
        lv_obj_set_width(layout_12key_btn, 120);
        lv_obj_set_height(layout_12key_btn, 44);
        lv_subject_add_observer_obj(subject_hmi_layout, hmi_keyboard_layout_12key_btn_style_bg_color_binding_cb, layout_12key_btn, NULL);
        lv_obj_add_event_cb(layout_12key_btn, hmi_keyboard_set_subject_cb_2, LV_EVENT_CLICKED, NULL);

        lv_obj_t * layout_qwerty_btn = button_create(lv_obj_2, "QWERTY", "", hmi_font_18, NULL, COLOR_ACCENT, COLOR_ACCENT_TEXT, RADIUS_DEFAULT);
        lv_obj_set_name(layout_qwerty_btn, "layout_qwerty_btn");
        lv_obj_set_width(layout_qwerty_btn, 120);
        lv_obj_set_height(layout_qwerty_btn, 44);
        lv_subject_add_observer_obj(subject_hmi_layout, hmi_keyboard_layout_qwerty_btn_style_bg_color_binding_cb, layout_qwerty_btn, NULL);
        lv_obj_add_event_cb(layout_qwerty_btn, hmi_keyboard_set_subject_cb_3, LV_EVENT_CLICKED, NULL);

        lv_obj_t * kana_hira_btn = button_create(lv_obj_2, "かな", "", hmi_font_18, NULL, COLOR_ACCENT, COLOR_ACCENT_TEXT, RADIUS_DEFAULT);
        lv_obj_set_name(kana_hira_btn, "kana_hira_btn");
        lv_obj_set_width(kana_hira_btn, 90);
        lv_obj_set_height(kana_hira_btn, 44);
        lv_subject_add_observer_obj(subject_hmi_katakana, hmi_keyboard_kana_hira_btn_style_bg_color_binding_cb, kana_hira_btn, NULL);
        lv_subject_add_observer_obj(subject_hmi_layout, hmi_keyboard_kana_hira_btn_hidden_binding_cb, kana_hira_btn, NULL);
        lv_obj_add_event_cb(kana_hira_btn, hmi_keyboard_set_subject_cb_4, LV_EVENT_CLICKED, NULL);

        lv_obj_t * kana_kata_btn = button_create(lv_obj_2, "カナ", "", hmi_font_18, NULL, COLOR_ACCENT, COLOR_ACCENT_TEXT, RADIUS_DEFAULT);
        lv_obj_set_name(kana_kata_btn, "kana_kata_btn");
        lv_obj_set_width(kana_kata_btn, 90);
        lv_obj_set_height(kana_kata_btn, 44);
        lv_subject_add_observer_obj(subject_hmi_katakana, hmi_keyboard_kana_kata_btn_style_bg_color_binding_cb, kana_kata_btn, NULL);
        lv_subject_add_observer_obj(subject_hmi_layout, hmi_keyboard_kana_kata_btn_hidden_binding_cb, kana_kata_btn, NULL);
        lv_obj_add_event_cb(kana_kata_btn, hmi_keyboard_set_subject_cb_5, LV_EVENT_CLICKED, NULL);

        lv_obj_t * abc_keyboard = keyboard_create(lv_obj_1, textarea, mode, numbers);
        lv_obj_set_name(abc_keyboard, "abc_keyboard");
        lv_obj_set_height(abc_keyboard, 360);
        lv_obj_set_event_bubble(abc_keyboard, true);
        lv_subject_add_observer_obj(subject_hmi_layout, hmi_keyboard_abc_keyboard_hidden_binding_cb, abc_keyboard, NULL);
        lv_obj_set_style_text_font(abc_keyboard, hmi_font_16, 0);

        lv_obj_t * hira_12key = lv_buttonmatrix_create(lv_obj_1);
        lv_obj_set_name(hira_12key, "hira_12key");
        lv_obj_set_width(hira_12key, 760);
        lv_obj_set_height(hira_12key, 360);
        lv_obj_set_event_bubble(hira_12key, true);
        lv_subject_add_observer_obj(subject_hmi_layout, hmi_keyboard_hira_12key_hidden_binding_cb, hira_12key, NULL);
        lv_subject_add_observer_obj(subject_hmi_katakana, hmi_keyboard_hira_12key_hidden_binding_cb, hira_12key, NULL);
        static const char *hira_12key_map_0[] = {"", "あ", "か", "さ", "", "\n", "", "た", "な", "は", "", "\n", "123", "ま", "や", "ら", "空白", "\n", "ー", "小゛゜", "わ", "、。？！", "", NULL};
        lv_buttonmatrix_set_map(hira_12key, hira_12key_map_0);
        static const lv_buttonmatrix_ctrl_t hira_12key_ctrl_map_0[] = {LV_BUTTONMATRIX_CTRL_WIDTH_1 | LV_BUTTONMATRIX_CTRL_CHECKED, LV_BUTTONMATRIX_CTRL_WIDTH_1, LV_BUTTONMATRIX_CTRL_WIDTH_1, LV_BUTTONMATRIX_CTRL_WIDTH_1, LV_BUTTONMATRIX_CTRL_WIDTH_1 | LV_BUTTONMATRIX_CTRL_CHECKED, LV_BUTTONMATRIX_CTRL_WIDTH_1 | LV_BUTTONMATRIX_CTRL_CHECKED, LV_BUTTONMATRIX_CTRL_WIDTH_1, LV_BUTTONMATRIX_CTRL_WIDTH_1, LV_BUTTONMATRIX_CTRL_WIDTH_1, LV_BUTTONMATRIX_CTRL_WIDTH_1 | LV_BUTTONMATRIX_CTRL_CHECKED, LV_BUTTONMATRIX_CTRL_WIDTH_1 | LV_BUTTONMATRIX_CTRL_CHECKED, LV_BUTTONMATRIX_CTRL_WIDTH_1, LV_BUTTONMATRIX_CTRL_WIDTH_1, LV_BUTTONMATRIX_CTRL_WIDTH_1, LV_BUTTONMATRIX_CTRL_WIDTH_1 | LV_BUTTONMATRIX_CTRL_CHECKED, LV_BUTTONMATRIX_CTRL_WIDTH_1 | LV_BUTTONMATRIX_CTRL_CHECKED, LV_BUTTONMATRIX_CTRL_WIDTH_1, LV_BUTTONMATRIX_CTRL_WIDTH_1, LV_BUTTONMATRIX_CTRL_WIDTH_1, LV_BUTTONMATRIX_CTRL_WIDTH_1 | LV_BUTTONMATRIX_CTRL_CHECKED};
        lv_buttonmatrix_set_ctrl_map(hira_12key, hira_12key_ctrl_map_0);
        lv_obj_set_style_text_font(hira_12key, hmi_font_28, 0);
        lv_obj_set_style_pad_gap(hira_12key, SPACE_SM, 0);
        lv_obj_add_style(hira_12key, &style_panel_dark, 0);
        lv_obj_add_style(hira_12key, &hmi_style_key, LV_PART_ITEMS);
        lv_obj_add_style(hira_12key, &hmi_style_key_control, LV_PART_ITEMS | LV_STATE_CHECKED);
        lv_obj_add_style(hira_12key, &hmi_style_key_pressed, LV_PART_ITEMS | LV_STATE_PRESSED);
        lv_obj_add_event_cb(hira_12key, hmi_kana_on_key, LV_EVENT_ALL, NULL);

        lv_obj_t * kata_12key = lv_buttonmatrix_create(lv_obj_1);
        lv_obj_set_name(kata_12key, "kata_12key");
        lv_obj_set_width(kata_12key, 760);
        lv_obj_set_height(kata_12key, 360);
        lv_obj_set_event_bubble(kata_12key, true);
        lv_subject_add_observer_obj(subject_hmi_layout, hmi_keyboard_kata_12key_hidden_binding_cb, kata_12key, NULL);
        lv_subject_add_observer_obj(subject_hmi_katakana, hmi_keyboard_kata_12key_hidden_binding_cb, kata_12key, NULL);
        static const char *kata_12key_map_0[] = {"", "ア", "カ", "サ", "", "\n", "", "タ", "ナ", "ハ", "", "\n", "123", "マ", "ヤ", "ラ", "空白", "\n", "ー", "小゛゜", "ワ", "、。？！", "", NULL};
        lv_buttonmatrix_set_map(kata_12key, kata_12key_map_0);
        static const lv_buttonmatrix_ctrl_t kata_12key_ctrl_map_0[] = {LV_BUTTONMATRIX_CTRL_WIDTH_1 | LV_BUTTONMATRIX_CTRL_CHECKED, LV_BUTTONMATRIX_CTRL_WIDTH_1, LV_BUTTONMATRIX_CTRL_WIDTH_1, LV_BUTTONMATRIX_CTRL_WIDTH_1, LV_BUTTONMATRIX_CTRL_WIDTH_1 | LV_BUTTONMATRIX_CTRL_CHECKED, LV_BUTTONMATRIX_CTRL_WIDTH_1 | LV_BUTTONMATRIX_CTRL_CHECKED, LV_BUTTONMATRIX_CTRL_WIDTH_1, LV_BUTTONMATRIX_CTRL_WIDTH_1, LV_BUTTONMATRIX_CTRL_WIDTH_1, LV_BUTTONMATRIX_CTRL_WIDTH_1 | LV_BUTTONMATRIX_CTRL_CHECKED, LV_BUTTONMATRIX_CTRL_WIDTH_1 | LV_BUTTONMATRIX_CTRL_CHECKED, LV_BUTTONMATRIX_CTRL_WIDTH_1, LV_BUTTONMATRIX_CTRL_WIDTH_1, LV_BUTTONMATRIX_CTRL_WIDTH_1, LV_BUTTONMATRIX_CTRL_WIDTH_1 | LV_BUTTONMATRIX_CTRL_CHECKED, LV_BUTTONMATRIX_CTRL_WIDTH_1 | LV_BUTTONMATRIX_CTRL_CHECKED, LV_BUTTONMATRIX_CTRL_WIDTH_1, LV_BUTTONMATRIX_CTRL_WIDTH_1, LV_BUTTONMATRIX_CTRL_WIDTH_1, LV_BUTTONMATRIX_CTRL_WIDTH_1 | LV_BUTTONMATRIX_CTRL_CHECKED};
        lv_buttonmatrix_set_ctrl_map(kata_12key, kata_12key_ctrl_map_0);
        lv_obj_set_style_text_font(kata_12key, hmi_font_28, 0);
        lv_obj_set_style_pad_gap(kata_12key, SPACE_SM, 0);
        lv_obj_add_style(kata_12key, &style_panel_dark, 0);
        lv_obj_add_style(kata_12key, &hmi_style_key, LV_PART_ITEMS);
        lv_obj_add_style(kata_12key, &hmi_style_key_control, LV_PART_ITEMS | LV_STATE_CHECKED);
        lv_obj_add_style(kata_12key, &hmi_style_key_pressed, LV_PART_ITEMS | LV_STATE_PRESSED);
        lv_obj_add_event_cb(kata_12key, hmi_kana_on_key, LV_EVENT_ALL, NULL);

        lv_obj_t * hira_qwerty = lv_buttonmatrix_create(lv_obj_1);
        lv_obj_set_name(hira_qwerty, "hira_qwerty");
        lv_obj_set_width(hira_qwerty, lv_pct(100));
        lv_obj_set_height(hira_qwerty, 360);
        lv_obj_set_event_bubble(hira_qwerty, true);
        lv_subject_add_observer_obj(subject_hmi_layout, hmi_keyboard_hira_qwerty_hidden_binding_cb, hira_qwerty, NULL);
        lv_subject_add_observer_obj(subject_hmi_katakana, hmi_keyboard_hira_qwerty_hidden_binding_cb, hira_qwerty, NULL);
        static const char *hira_qwerty_map_0[] = {"q", "w", "e", "r", "t", "y", "u", "i", "o", "p", "\n", "a", "s", "d", "f", "g", "h", "j", "k", "l", "ー", "\n", "", "z", "x", "c", "v", "b", "n", "m", "", "\n", "123", "", "、", "空白", "。", "", "", NULL};
        lv_buttonmatrix_set_map(hira_qwerty, hira_qwerty_map_0);
        static const lv_buttonmatrix_ctrl_t hira_qwerty_ctrl_map_0[] = {LV_BUTTONMATRIX_CTRL_WIDTH_2, LV_BUTTONMATRIX_CTRL_WIDTH_2, LV_BUTTONMATRIX_CTRL_WIDTH_2, LV_BUTTONMATRIX_CTRL_WIDTH_2, LV_BUTTONMATRIX_CTRL_WIDTH_2, LV_BUTTONMATRIX_CTRL_WIDTH_2, LV_BUTTONMATRIX_CTRL_WIDTH_2, LV_BUTTONMATRIX_CTRL_WIDTH_2, LV_BUTTONMATRIX_CTRL_WIDTH_2, LV_BUTTONMATRIX_CTRL_WIDTH_2, LV_BUTTONMATRIX_CTRL_WIDTH_2, LV_BUTTONMATRIX_CTRL_WIDTH_2, LV_BUTTONMATRIX_CTRL_WIDTH_2, LV_BUTTONMATRIX_CTRL_WIDTH_2, LV_BUTTONMATRIX_CTRL_WIDTH_2, LV_BUTTONMATRIX_CTRL_WIDTH_2, LV_BUTTONMATRIX_CTRL_WIDTH_2, LV_BUTTONMATRIX_CTRL_WIDTH_2, LV_BUTTONMATRIX_CTRL_WIDTH_2, LV_BUTTONMATRIX_CTRL_WIDTH_2, LV_BUTTONMATRIX_CTRL_WIDTH_3 | LV_BUTTONMATRIX_CTRL_CHECKED, LV_BUTTONMATRIX_CTRL_WIDTH_2, LV_BUTTONMATRIX_CTRL_WIDTH_2, LV_BUTTONMATRIX_CTRL_WIDTH_2, LV_BUTTONMATRIX_CTRL_WIDTH_2, LV_BUTTONMATRIX_CTRL_WIDTH_2, LV_BUTTONMATRIX_CTRL_WIDTH_2, LV_BUTTONMATRIX_CTRL_WIDTH_2, LV_BUTTONMATRIX_CTRL_WIDTH_3 | LV_BUTTONMATRIX_CTRL_CHECKED, LV_BUTTONMATRIX_CTRL_WIDTH_3 | LV_BUTTONMATRIX_CTRL_CHECKED, LV_BUTTONMATRIX_CTRL_WIDTH_2 | LV_BUTTONMATRIX_CTRL_CHECKED, LV_BUTTONMATRIX_CTRL_WIDTH_2, LV_BUTTONMATRIX_CTRL_WIDTH_6, LV_BUTTONMATRIX_CTRL_WIDTH_2, LV_BUTTONMATRIX_CTRL_WIDTH_2 | LV_BUTTONMATRIX_CTRL_CHECKED, LV_BUTTONMATRIX_CTRL_WIDTH_3 | LV_BUTTONMATRIX_CTRL_CHECKED};
        lv_buttonmatrix_set_ctrl_map(hira_qwerty, hira_qwerty_ctrl_map_0);
        lv_obj_set_style_text_font(hira_qwerty, hmi_font_28, 0);
        lv_obj_set_style_pad_gap(hira_qwerty, SPACE_SM, 0);
        lv_obj_add_style(hira_qwerty, &style_panel_dark, 0);
        lv_obj_add_style(hira_qwerty, &hmi_style_key, LV_PART_ITEMS);
        lv_obj_add_style(hira_qwerty, &hmi_style_key_control, LV_PART_ITEMS | LV_STATE_CHECKED);
        lv_obj_add_style(hira_qwerty, &hmi_style_key_pressed, LV_PART_ITEMS | LV_STATE_PRESSED);
        lv_obj_add_event_cb(hira_qwerty, hmi_romaji_on_key, LV_EVENT_ALL, "hiragana");

        lv_obj_t * kata_qwerty = lv_buttonmatrix_create(lv_obj_1);
        lv_obj_set_name(kata_qwerty, "kata_qwerty");
        lv_obj_set_width(kata_qwerty, lv_pct(100));
        lv_obj_set_height(kata_qwerty, 360);
        lv_obj_set_event_bubble(kata_qwerty, true);
        lv_subject_add_observer_obj(subject_hmi_layout, hmi_keyboard_kata_qwerty_hidden_binding_cb, kata_qwerty, NULL);
        lv_subject_add_observer_obj(subject_hmi_katakana, hmi_keyboard_kata_qwerty_hidden_binding_cb, kata_qwerty, NULL);
        static const char *kata_qwerty_map_0[] = {"q", "w", "e", "r", "t", "y", "u", "i", "o", "p", "\n", "a", "s", "d", "f", "g", "h", "j", "k", "l", "ー", "\n", "", "z", "x", "c", "v", "b", "n", "m", "", "\n", "123", "", "、", "空白", "。", "", "", NULL};
        lv_buttonmatrix_set_map(kata_qwerty, kata_qwerty_map_0);
        static const lv_buttonmatrix_ctrl_t kata_qwerty_ctrl_map_0[] = {LV_BUTTONMATRIX_CTRL_WIDTH_2, LV_BUTTONMATRIX_CTRL_WIDTH_2, LV_BUTTONMATRIX_CTRL_WIDTH_2, LV_BUTTONMATRIX_CTRL_WIDTH_2, LV_BUTTONMATRIX_CTRL_WIDTH_2, LV_BUTTONMATRIX_CTRL_WIDTH_2, LV_BUTTONMATRIX_CTRL_WIDTH_2, LV_BUTTONMATRIX_CTRL_WIDTH_2, LV_BUTTONMATRIX_CTRL_WIDTH_2, LV_BUTTONMATRIX_CTRL_WIDTH_2, LV_BUTTONMATRIX_CTRL_WIDTH_2, LV_BUTTONMATRIX_CTRL_WIDTH_2, LV_BUTTONMATRIX_CTRL_WIDTH_2, LV_BUTTONMATRIX_CTRL_WIDTH_2, LV_BUTTONMATRIX_CTRL_WIDTH_2, LV_BUTTONMATRIX_CTRL_WIDTH_2, LV_BUTTONMATRIX_CTRL_WIDTH_2, LV_BUTTONMATRIX_CTRL_WIDTH_2, LV_BUTTONMATRIX_CTRL_WIDTH_2, LV_BUTTONMATRIX_CTRL_WIDTH_2, LV_BUTTONMATRIX_CTRL_WIDTH_3 | LV_BUTTONMATRIX_CTRL_CHECKED, LV_BUTTONMATRIX_CTRL_WIDTH_2, LV_BUTTONMATRIX_CTRL_WIDTH_2, LV_BUTTONMATRIX_CTRL_WIDTH_2, LV_BUTTONMATRIX_CTRL_WIDTH_2, LV_BUTTONMATRIX_CTRL_WIDTH_2, LV_BUTTONMATRIX_CTRL_WIDTH_2, LV_BUTTONMATRIX_CTRL_WIDTH_2, LV_BUTTONMATRIX_CTRL_WIDTH_3 | LV_BUTTONMATRIX_CTRL_CHECKED, LV_BUTTONMATRIX_CTRL_WIDTH_3 | LV_BUTTONMATRIX_CTRL_CHECKED, LV_BUTTONMATRIX_CTRL_WIDTH_2 | LV_BUTTONMATRIX_CTRL_CHECKED, LV_BUTTONMATRIX_CTRL_WIDTH_2, LV_BUTTONMATRIX_CTRL_WIDTH_6, LV_BUTTONMATRIX_CTRL_WIDTH_2, LV_BUTTONMATRIX_CTRL_WIDTH_2 | LV_BUTTONMATRIX_CTRL_CHECKED, LV_BUTTONMATRIX_CTRL_WIDTH_3 | LV_BUTTONMATRIX_CTRL_CHECKED};
        lv_buttonmatrix_set_ctrl_map(kata_qwerty, kata_qwerty_ctrl_map_0);
        lv_obj_set_style_text_font(kata_qwerty, hmi_font_28, 0);
        lv_obj_set_style_pad_gap(kata_qwerty, SPACE_SM, 0);
        lv_obj_add_style(kata_qwerty, &style_panel_dark, 0);
        lv_obj_add_style(kata_qwerty, &hmi_style_key, LV_PART_ITEMS);
        lv_obj_add_style(kata_qwerty, &hmi_style_key_control, LV_PART_ITEMS | LV_STATE_CHECKED);
        lv_obj_add_style(kata_qwerty, &hmi_style_key_pressed, LV_PART_ITEMS | LV_STATE_PRESSED);
        lv_obj_add_event_cb(kata_qwerty, hmi_romaji_on_key, LV_EVENT_ALL, "katakana");

        the_root = lv_obj_0;
    }
    #endif

    LV_TRACE_OBJ_CREATE("finished");

    return the_root;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void hmi_keyboard_layout_abc_btn_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_bg_color(obj, lv_subject_get_int(subject_hmi_layout) == 0 ? COLOR_ACCENT : HMI_COLOR_PANEL_ALT, 0);
}

static void hmi_keyboard_set_subject_cb(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_layout, 0);
}

static void hmi_keyboard_layout_12key_btn_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_bg_color(obj, lv_subject_get_int(subject_hmi_layout) == 1 ? COLOR_ACCENT : HMI_COLOR_PANEL_ALT, 0);
}

static void hmi_keyboard_set_subject_cb_2(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_layout, 1);
}

static void hmi_keyboard_layout_qwerty_btn_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_bg_color(obj, lv_subject_get_int(subject_hmi_layout) == 2 ? COLOR_ACCENT : HMI_COLOR_PANEL_ALT, 0);
}

static void hmi_keyboard_set_subject_cb_3(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_layout, 2);
}

static void hmi_keyboard_kana_hira_btn_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_bg_color(obj, lv_subject_get_int(subject_hmi_katakana) == 0 ? COLOR_ACCENT : HMI_COLOR_PANEL_ALT, 0);
}

static void hmi_keyboard_kana_hira_btn_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_hmi_layout) == 0);
}

static void hmi_keyboard_set_subject_cb_4(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_katakana, 0);
}

static void hmi_keyboard_kana_kata_btn_style_bg_color_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_style_bg_color(obj, lv_subject_get_int(subject_hmi_katakana) == 1 ? COLOR_ACCENT : HMI_COLOR_PANEL_ALT, 0);
}

static void hmi_keyboard_kana_kata_btn_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_hmi_layout) == 0);
}

static void hmi_keyboard_set_subject_cb_5(lv_event_t * e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_katakana, 1);
}

static void hmi_keyboard_abc_keyboard_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_hmi_layout) != 0);
}

static void hmi_keyboard_hira_12key_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_hmi_layout) != 1 || lv_subject_get_int(subject_hmi_katakana) != 0);
}

static void hmi_keyboard_kata_12key_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_hmi_layout) != 1 || lv_subject_get_int(subject_hmi_katakana) != 1);
}

static void hmi_keyboard_hira_qwerty_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_hmi_layout) != 2 || lv_subject_get_int(subject_hmi_katakana) != 0);
}

static void hmi_keyboard_kata_qwerty_hidden_binding_cb(lv_observer_t * observer, lv_subject_t * subject)
{
    LV_UNUSED(subject);
    lv_obj_t * obj = lv_observer_get_target_obj(observer);
    lv_obj_set_hidden(obj, lv_subject_get_int(subject_hmi_layout) != 2 || lv_subject_get_int(subject_hmi_katakana) != 1);
}

