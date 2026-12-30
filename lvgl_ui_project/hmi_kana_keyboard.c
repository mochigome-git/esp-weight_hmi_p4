/**
 * @file hmi_kana_keyboard.c
 *
 * 12-key Japanese input, like the standard Android keyboard, for
 * components/hmi/hmi_hiragana_keyboard.xml and hmi_katakana_keyboard.xml.
 *
 * - Tap a key again to step through its row: あ い う え お ぁ ...
 * - Or flick: left = い, up = う, right = え, down = お. A guide shows them.
 * - 小゛゜ changes the last character: か/が, は/ば/ぱ, つ/っ/づ
 * - 123 switches to numbers and back.
 *
 * It types into the text field next to the keyboard. Like lv_keyboard, it sends
 * LV_EVENT_READY (OK key) and LV_EVENT_CANCEL (keyboard key).
 *
 * The preview uses this file after a build (Ctrl+B). The firmware uses it unchanged.
 */

#ifdef LV_LVGL_H_INCLUDE_SIMPLE
    #include "lvgl.h"
#else
    #include "lvgl/lvgl.h"
#endif

#include <string.h>

#define TOGGLE_MS   1000    /* A later tap on the same key starts a new character */
#define FLICK_PX    30      /* Shorter moves are taps */
#define KANA_LEN    3       /* Every character in the tables is 3 bytes in UTF-8 */
#define GUIDE_CELL  64

void hmi_kana_on_key(lv_event_t * e);

typedef struct {
    const char * flick;     /* tap, left, up, right, down */
    const char * toggle;    /* repeated taps */
} kana_key_t;

/* Hiragana only. The katakana keyboard converts them. */
static const kana_key_t KEYS[] = {
    {"あいうえお", "あいうえおぁぃぅぇぉ"},
    {"かきくけこ", "かきくけこ"},
    {"さしすせそ", "さしすせそ"},
    {"たちつてと", "たちつてとっ"},
    {"なにぬねの", "なにぬねの"},
    {"はひふへほ", "はひふへほ"},
    {"まみむめも", "まみむめも"},
    {"や「ゆ」よ", "やゆよゃゅょ"},
    {"らりるれろ", "らりるれろ"},
    {"わをんー・", "わをんー"},
    {"、。？！・", "、。？！・"},
};

/* The 小゛゜ key steps through one of these */
static const char * const VARIANTS[] = {
    "あぁ", "いぃ", "うぅゔ", "えぇ", "おぉ",
    "かが", "きぎ", "くぐ", "けげ", "こご",
    "さざ", "しじ", "すず", "せぜ", "そぞ",
    "ただ", "ちぢ", "つっづ", "てで", "とど",
    "はばぱ", "ひびぴ", "ふぶぷ", "へべぺ", "ほぼぽ",
    "やゃ", "ゆゅ", "よょ", "わゎ",
};

static const char * const NUMBER_MAP[] = {
    LV_SYMBOL_KEYBOARD, "1", "2", "3", LV_SYMBOL_BACKSPACE, "\n",
    LV_SYMBOL_LEFT, "4", "5", "6", LV_SYMBOL_RIGHT, "\n",
    "かな", "7", "8", "9", "空白", "\n",
    "/", "-", "0", ".", LV_SYMBOL_OK, ""
};

/* Only one finger types at a time, so one state is enough for all keyboards */
static struct {
    lv_obj_t * kb;                  /* Pressed keyboard, NULL if none */
    const char * text;              /* Pressed key */
    const kana_key_t * key;         /* Its table entry, NULL for other keys */
    bool katakana;
    lv_point_t start;
    lv_obj_t * guide;

    lv_obj_t * last_ta;             /* For repeated taps */
    const kana_key_t * last_key;
    uint32_t last_index;
    uint32_t last_tick;
    uint32_t last_cursor;
} s;

/* The kana map to go back to from the numbers. Both keyboards can be in number mode. */
static struct {
    lv_obj_t * kb;
    const char * const * map;
} s_saved[2];

static uint32_t kana_get(const char * c)
{
    const uint8_t * b = (const uint8_t *)c;
    return ((uint32_t)(b[0] & 0x0F) << 12) | ((uint32_t)(b[1] & 0x3F) << 6) | (b[2] & 0x3F);
}

static void kana_put(char * out, uint32_t cp)
{
    out[0] = (char)(0xE0 | (cp >> 12));
    out[1] = (char)(0x80 | ((cp >> 6) & 0x3F));
    out[2] = (char)(0x80 | (cp & 0x3F));
    out[3] = '\0';
}

static bool is_hiragana(uint32_t cp)
{
    return cp >= 0x3041 && cp <= 0x3096;
}

static bool is_katakana(uint32_t cp)
{
    return cp >= 0x30A1 && cp <= 0x30F6;
}

/* Copy one character of a table, as katakana if asked */
static void table_char(char * out, const char * table, uint32_t index, bool katakana)
{
    uint32_t cp = kana_get(table + index * KANA_LEN);
    if(katakana && is_hiragana(cp)) cp += 0x60;
    kana_put(out, cp);
}

/* First text field in obj or below it, so no object names are needed */
static lv_obj_t * find_textarea(lv_obj_t * obj)
{
    if(lv_obj_check_type(obj, &lv_textarea_class)) return obj;

    uint32_t count = lv_obj_get_child_count(obj);
    for(uint32_t i = 0; i < count; i++) {
        lv_obj_t * found = find_textarea(lv_obj_get_child(obj, (int32_t)i));
        if(found) return found;
    }
    return NULL;
}

static const kana_key_t * find_key(const char * text, bool * katakana)
{
    /* One kana, or the punctuation key. Not labels such as かな and 空白 */
    bool punctuation = strcmp(text, "、。？！") == 0;
    if((strlen(text) != KANA_LEN && !punctuation) || ((uint8_t)text[0] & 0xF0) != 0xE0) return NULL;

    uint32_t cp = kana_get(text);
    *katakana = is_katakana(cp);
    if(*katakana) cp -= 0x60;
    for(uint32_t i = 0; i < sizeof(KEYS) / sizeof(KEYS[0]); i++) {
        if(kana_get(KEYS[i].flick) == cp) return &KEYS[i];
    }
    return NULL;
}

/* Start of the character before the cursor, NULL at the start of the text */
static const char * char_before_cursor(lv_obj_t * ta)
{
    uint32_t cursor = lv_textarea_get_cursor_pos(ta);
    const char * p = lv_textarea_get_text(ta);
    if(cursor == 0) return NULL;

    while(--cursor > 0) {
        p++;
        while(((uint8_t)*p & 0xC0) == 0x80) p++;
    }
    return p;
}

static void replace_char(lv_obj_t * ta, const char * text)
{
    lv_textarea_delete_char(ta);
    lv_textarea_add_text(ta, text);
}

static void change_variant(lv_obj_t * ta)
{
    const char * p = char_before_cursor(ta);
    if(p == NULL || ((uint8_t)p[0] & 0xF0) != 0xE0) return;

    uint32_t cp = kana_get(p);
    bool katakana = is_katakana(cp);
    if(katakana) cp -= 0x60;
    for(uint32_t i = 0; i < sizeof(VARIANTS) / sizeof(VARIANTS[0]); i++) {
        uint32_t count = strlen(VARIANTS[i]) / KANA_LEN;
        for(uint32_t k = 0; k < count; k++) {
            if(kana_get(VARIANTS[i] + k * KANA_LEN) != cp) continue;
            char out[KANA_LEN + 1];
            table_char(out, VARIANTS[i], (k + 1) % count, katakana);
            replace_char(ta, out);
            return;
        }
    }
}

/* 0 = tap, 1 = left, 2 = up, 3 = right, 4 = down */
static uint32_t flick_direction(void)
{
    lv_point_t p;
    lv_indev_get_point(lv_indev_active(), &p);
    int32_t dx = p.x - s.start.x;
    int32_t dy = p.y - s.start.y;
    if(LV_ABS(dx) < FLICK_PX && LV_ABS(dy) < FLICK_PX) return 0;
    if(LV_ABS(dx) > LV_ABS(dy)) return dx < 0 ? 1 : 3;
    return dy < 0 ? 2 : 4;
}

static void guide_select(uint32_t dir)
{
    if(s.guide == NULL) return;
    for(uint32_t i = 0; i < 5; i++) {
        lv_obj_set_style_bg_opa(lv_obj_get_child(s.guide, (int32_t)i), i == dir ? LV_OPA_COVER : LV_OPA_TRANSP, 0);
    }
}

static void guide_hide(void)
{
    if(s.guide) lv_obj_delete(s.guide);
    s.guide = NULL;
}

/* Five characters in a cross, centered on the finger */
static void guide_show(void)
{
    static const int8_t col[] = {1, 0, 1, 2, 1};
    static const int8_t row[] = {1, 1, 0, 1, 2};
    const int32_t size = 3 * GUIDE_CELL;

    guide_hide();
    s.guide = lv_obj_create(lv_layer_top());
    lv_obj_remove_style_all(s.guide);
    lv_obj_remove_flag(s.guide, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_size(s.guide, size, size);
    lv_obj_set_style_radius(s.guide, 16, 0);
    lv_obj_set_style_bg_color(s.guide, lv_color_hex(0x454545), 0);
    lv_obj_set_style_bg_opa(s.guide, LV_OPA_COVER, 0);
    lv_obj_set_style_text_color(s.guide, lv_color_white(), 0);
    lv_obj_set_style_text_font(s.guide, lv_obj_get_style_text_font(s.kb, LV_PART_ITEMS), 0);

    /* Keep it on the screen */
    lv_display_t * disp = lv_obj_get_display(s.kb);
    int32_t x = LV_CLAMP(0, s.start.x - size / 2, lv_display_get_horizontal_resolution(disp) - size);
    int32_t y = LV_CLAMP(0, s.start.y - size / 2, lv_display_get_vertical_resolution(disp) - size);
    lv_obj_set_pos(s.guide, x, y);

    for(uint32_t i = 0; i < 5; i++) {
        char out[KANA_LEN + 1];
        table_char(out, s.key->flick, i, s.katakana);
        lv_obj_t * cell = lv_obj_create(s.guide);
        lv_obj_remove_style_all(cell);
        lv_obj_remove_flag(cell, LV_OBJ_FLAG_CLICKABLE);
        lv_obj_set_size(cell, GUIDE_CELL, GUIDE_CELL);
        lv_obj_set_pos(cell, col[i] * GUIDE_CELL, row[i] * GUIDE_CELL);
        lv_obj_set_style_radius(cell, 12, 0);
        lv_obj_set_style_bg_color(cell, lv_color_hex(0x4A90E2), 0);
        lv_obj_t * label = lv_label_create(cell);
        lv_label_set_text(label, out);
        lv_obj_center(label);
    }
    guide_select(0);
}

static void type_kana(lv_obj_t * ta, uint32_t dir)
{
    char out[KANA_LEN + 1];
    if(dir > 0) {
        table_char(out, s.key->flick, dir, s.katakana);
        lv_textarea_add_text(ta, out);
        s.last_key = NULL;
        return;
    }

    bool again = s.last_key == s.key && s.last_ta == ta && lv_tick_elaps(s.last_tick) < TOGGLE_MS &&
                 s.last_cursor == lv_textarea_get_cursor_pos(ta);
    uint32_t count = strlen(s.key->toggle) / KANA_LEN;
    s.last_index = again ? (s.last_index + 1) % count : 0;
    table_char(out, s.key->toggle, s.last_index, s.katakana);
    if(again) replace_char(ta, out);
    else lv_textarea_add_text(ta, out);

    s.last_ta = ta;
    s.last_key = s.key;
    s.last_tick = lv_tick_get();
    s.last_cursor = lv_textarea_get_cursor_pos(ta);
}

static void toggle_numbers(lv_obj_t * kb)
{
    const char * const * map = lv_buttonmatrix_get_map(kb);
    bool numbers = map == NUMBER_MAP;
    for(uint32_t i = 0; i < 2; i++) {
        if(s_saved[i].kb != (numbers ? kb : NULL)) continue;
        s_saved[i].kb = numbers ? NULL : kb;
        lv_buttonmatrix_set_map(kb, numbers ? s_saved[i].map : NUMBER_MAP);
        if(!numbers) s_saved[i].map = map;
        return;
    }
}

static void type_other(lv_obj_t * kb, lv_obj_t * ta, const char * text)
{
    s.last_key = NULL;
    if(strcmp(text, LV_SYMBOL_OK) == 0) lv_obj_send_event(kb, LV_EVENT_READY, NULL);
    else if(strcmp(text, LV_SYMBOL_KEYBOARD) == 0) lv_obj_send_event(kb, LV_EVENT_CANCEL, NULL);
    else if(strcmp(text, LV_SYMBOL_LEFT) == 0) lv_textarea_cursor_left(ta);
    else if(strcmp(text, LV_SYMBOL_RIGHT) == 0) lv_textarea_cursor_right(ta);
    else if(strcmp(text, "空白") == 0) lv_textarea_add_text(ta, " ");
    else if(strcmp(text, "小゛゜") == 0) change_variant(ta);
    else if(strcmp(text, "123") == 0 || strcmp(text, "かな") == 0) toggle_numbers(kb);
    else if(strcmp(text, LV_SYMBOL_BACKSPACE) != 0) lv_textarea_add_text(ta, text);
}

void hmi_kana_on_key(lv_event_t * e)
{
    lv_event_code_t code = lv_event_get_code(e);
    lv_obj_t * kb = lv_event_get_current_target(e);

    if(code == LV_EVENT_PRESSED) {
        uint32_t id = lv_buttonmatrix_get_selected_button(kb);
        s.text = id == LV_BUTTONMATRIX_BUTTON_NONE ? NULL : lv_buttonmatrix_get_button_text(kb, id);
        s.kb = s.text ? kb : NULL;
        if(s.text == NULL) return;

        lv_indev_get_point(lv_indev_active(), &s.start);
        s.key = find_key(s.text, &s.katakana);
        if(s.key) guide_show();
    }
    else if(code == LV_EVENT_DELETE) {
        if(s.kb == kb) s.kb = NULL;
        for(uint32_t i = 0; i < 2; i++) {
            if(s_saved[i].kb == kb) s_saved[i].kb = NULL;
        }
        guide_hide();
    }
    if(s.kb != kb) return;

    lv_obj_t * ta = find_textarea(lv_obj_get_parent(kb));
    if(ta == NULL) return;

    /* Backspace works at once and repeats while it is held */
    if(code == LV_EVENT_PRESSED || code == LV_EVENT_LONG_PRESSED_REPEAT) {
        if(strcmp(s.text, LV_SYMBOL_BACKSPACE) == 0) {
            lv_textarea_delete_char(ta);
            s.last_key = NULL;
        }
    }
    else if(code == LV_EVENT_PRESSING) {
        if(s.key) guide_select(flick_direction());
    }
    else if(code == LV_EVENT_PRESS_LOST) {
        guide_hide();
        s.kb = NULL;
    }
    else if(code == LV_EVENT_RELEASED) {
        uint32_t dir = flick_direction();
        guide_hide();
        s.kb = NULL;
        if(s.key) type_kana(ta, dir);
        else type_other(kb, ta, s.text);
    }
}
