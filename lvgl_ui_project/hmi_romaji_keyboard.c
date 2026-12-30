/**
 * @file hmi_romaji_keyboard.c
 *
 * Japanese input with the QWERTY keys of a standard Android keyboard, for
 * components/hmi/hmi_keyboard.xml.
 *
 * - Type romaji: ka = か, sha = しゃ, kka = っか
 * - nn = ん. A single n also becomes ん before another consonant, or when
 *   anything else is tapped.
 * - x or l makes small kana: xa = ぁ, xtu = っ
 * - 123 switches to numbers and symbols, and back.
 *
 * It types into the text field of the keyboard. Like lv_keyboard, it sends
 * LV_EVENT_READY (OK key) and LV_EVENT_CANCEL (keyboard key).
 * The event's user data is "katakana" for katakana, anything else gives hiragana.
 *
 * The preview uses this file after a build (Ctrl+B). The firmware uses it unchanged.
 */

#include "hmi_keyboard.h"

#include <string.h>

#define PENDING_MAX 3   /* Longest romaji before the vowel, such as "xts" */
#define KEYBOARDS   8   /* Most QWERTY kana keyboards on one screen */

typedef struct {
    const char * romaji;    /* Without the vowel */
    const char * kana[5];   /* With a, i, u, e, o. Empty if there is none. */
} romaji_t;

static const char VOWELS[] = "aiueo";

/* Hiragana only. The katakana keyboard converts them. */
static const romaji_t TABLE[] = {
    {"", {"あ", "い", "う", "え", "お"}},
    {"k", {"か", "き", "く", "け", "こ"}},
    {"s", {"さ", "し", "す", "せ", "そ"}},
    {"t", {"た", "ち", "つ", "て", "と"}},
    {"n", {"な", "に", "ぬ", "ね", "の"}},
    {"h", {"は", "ひ", "ふ", "へ", "ほ"}},
    {"m", {"ま", "み", "む", "め", "も"}},
    {"y", {"や", "い", "ゆ", "いぇ", "よ"}},
    {"r", {"ら", "り", "る", "れ", "ろ"}},
    {"w", {"わ", "うぃ", "う", "うぇ", "を"}},
    {"g", {"が", "ぎ", "ぐ", "げ", "ご"}},
    {"z", {"ざ", "じ", "ず", "ぜ", "ぞ"}},
    {"d", {"だ", "ぢ", "づ", "で", "ど"}},
    {"b", {"ば", "び", "ぶ", "べ", "ぼ"}},
    {"p", {"ぱ", "ぴ", "ぷ", "ぺ", "ぽ"}},
    {"f", {"ふぁ", "ふぃ", "ふ", "ふぇ", "ふぉ"}},
    {"v", {"ゔぁ", "ゔぃ", "ゔ", "ゔぇ", "ゔぉ"}},
    {"j", {"じゃ", "じ", "じゅ", "じぇ", "じょ"}},
    {"c", {"か", "し", "く", "せ", "こ"}},
    {"q", {"くぁ", "くぃ", "く", "くぇ", "くぉ"}},
    {"sh", {"しゃ", "し", "しゅ", "しぇ", "しょ"}},
    {"ch", {"ちゃ", "ち", "ちゅ", "ちぇ", "ちょ"}},
    {"ts", {"つぁ", "つぃ", "つ", "つぇ", "つぉ"}},
    {"th", {"てゃ", "てぃ", "てゅ", "てぇ", "てょ"}},
    {"dh", {"でゃ", "でぃ", "でゅ", "でぇ", "でょ"}},
    {"kw", {"くぁ", "くぃ", "くぅ", "くぇ", "くぉ"}},
    {"gw", {"ぐぁ", "ぐぃ", "ぐぅ", "ぐぇ", "ぐぉ"}},
    {"l", {"ぁ", "ぃ", "ぅ", "ぇ", "ぉ"}},
    {"x", {"ぁ", "ぃ", "ぅ", "ぇ", "ぉ"}},
    {"ly", {"ゃ", "ぃ", "ゅ", "ぇ", "ょ"}},
    {"xy", {"ゃ", "ぃ", "ゅ", "ぇ", "ょ"}},
    {"lt", {"", "", "っ", "", ""}},
    {"xt", {"", "", "っ", "", ""}},
    {"lts", {"", "", "っ", "", ""}},
    {"xts", {"", "", "っ", "", ""}},
    {"lw", {"ゎ", "", "", "", ""}},
    {"xw", {"ゎ", "", "", "", ""}},
    {"ky", {"きゃ", "きぃ", "きゅ", "きぇ", "きょ"}},
    {"sy", {"しゃ", "しぃ", "しゅ", "しぇ", "しょ"}},
    {"ty", {"ちゃ", "ちぃ", "ちゅ", "ちぇ", "ちょ"}},
    {"cy", {"ちゃ", "ちぃ", "ちゅ", "ちぇ", "ちょ"}},
    {"ny", {"にゃ", "にぃ", "にゅ", "にぇ", "にょ"}},
    {"hy", {"ひゃ", "ひぃ", "ひゅ", "ひぇ", "ひょ"}},
    {"my", {"みゃ", "みぃ", "みゅ", "みぇ", "みょ"}},
    {"ry", {"りゃ", "りぃ", "りゅ", "りぇ", "りょ"}},
    {"gy", {"ぎゃ", "ぎぃ", "ぎゅ", "ぎぇ", "ぎょ"}},
    {"zy", {"じゃ", "じぃ", "じゅ", "じぇ", "じょ"}},
    {"jy", {"じゃ", "じぃ", "じゅ", "じぇ", "じょ"}},
    {"dy", {"ぢゃ", "ぢぃ", "ぢゅ", "ぢぇ", "ぢょ"}},
    {"by", {"びゃ", "びぃ", "びゅ", "びぇ", "びょ"}},
    {"py", {"ぴゃ", "ぴぃ", "ぴゅ", "ぴぇ", "ぴょ"}},
};

/* Same number of keys in each row as the kana map, so the key widths stay */
static const char * const NUMBER_MAP[] = {
    "1", "2", "3", "4", "5", "6", "7", "8", "9", "0", "\n",
    "@", "#", "%", "&", "-", "+", "(", ")", "/", "_", "\n",
    LV_SYMBOL_KEYBOARD, "*", "\"", "'", ":", ";", "!", "?", LV_SYMBOL_BACKSPACE, "\n",
    "かな", LV_SYMBOL_LEFT, ",", "空白", ".", LV_SYMBOL_RIGHT, LV_SYMBOL_OK, ""
};

/* Romaji letters that are in the text field but are not kana yet.
 * There is one finger, so one state is enough for all keyboards. */
static struct {
    lv_obj_t * kb;
    lv_obj_t * ta;
    uint32_t cursor;                /* The letters end here */
    char text[PENDING_MAX + 1];
    bool katakana;
} s;

/* The kana map to go back to from the numbers. Every keyboard can show numbers. */
static struct {
    lv_obj_t * kb;
    const char * const * map;
} s_saved[KEYBOARDS];

/* All kana are 3 bytes in UTF-8. Katakana are 0x60 after hiragana. */
static void add_kana(const char * kana)
{
    for(; *kana; kana += 3) {
        const uint8_t * b = (const uint8_t *)kana;
        uint32_t cp = ((uint32_t)(b[0] & 0x0F) << 12) | ((uint32_t)(b[1] & 0x3F) << 6) | (b[2] & 0x3F);
        if(s.katakana && cp >= 0x3041 && cp <= 0x3096) cp += 0x60;

        char out[4] = {(char)(0xE0 | (cp >> 12)), (char)(0x80 | ((cp >> 6) & 0x3F)), (char)(0x80 | (cp & 0x3F)), '\0'};
        lv_textarea_add_text(s.ta, out);
    }
}

static void replace_pending(const char * kana)
{
    for(size_t i = strlen(s.text); i > 0; i--) lv_textarea_delete_char(s.ta);
    s.text[0] = '\0';
    add_kana(kana);
}

/* Show the letter in the text field until the vowel comes */
static void add_pending(char letter)
{
    char out[2] = {letter, '\0'};
    uint32_t before = lv_textarea_get_cursor_pos(s.ta);
    lv_textarea_add_text(s.ta, out);

    size_t len = strlen(s.text);
    if(lv_textarea_get_cursor_pos(s.ta) != before + 1 || len >= PENDING_MAX) {
        s.text[0] = '\0';   /* The text field is full */
        return;
    }
    s.text[len] = letter;
    s.text[len + 1] = '\0';
}

/* Leave the letters as they are, but turn a last n into ん */
static void finish_pending(void)
{
    if(s.ta && strcmp(s.text, "n") == 0 && lv_textarea_get_cursor_pos(s.ta) == s.cursor) replace_pending("ん");
    s.text[0] = '\0';
}

static const char * find_kana(const char * romaji, size_t vowel)
{
    for(size_t i = 0; i < sizeof(TABLE) / sizeof(TABLE[0]); i++) {
        if(strcmp(TABLE[i].romaji, romaji) == 0) return TABLE[i].kana[vowel];
    }
    return "";
}

static bool can_continue(const char * romaji, char letter)
{
    size_t len = strlen(romaji);
    for(size_t i = 0; i < sizeof(TABLE) / sizeof(TABLE[0]); i++) {
        if(strncmp(TABLE[i].romaji, romaji, len) == 0 && TABLE[i].romaji[len] == letter) return true;
    }
    return false;
}

static void type_letter(char letter)
{
    const char * vowel = strchr(VOWELS, letter);
    if(vowel) {
        const char * kana = find_kana(s.text, (size_t)(vowel - VOWELS));
        if(kana[0] == '\0') {
            s.text[0] = '\0';
            kana = find_kana("", (size_t)(vowel - VOWELS));
        }
        replace_pending(kana);
        return;
    }

    if(strcmp(s.text, "n") == 0 && letter != 'y') {
        replace_pending("ん");
        if(letter == 'n') return;
    }
    else if(s.text[0] && s.text[1] == '\0' && (s.text[0] == letter || (s.text[0] == 't' && letter == 'c'))) {
        replace_pending("っ");
    }
    else if(!can_continue(s.text, letter)) {
        s.text[0] = '\0';
    }
    add_pending(letter);
}

static void toggle_numbers(lv_obj_t * kb)
{
    const char * const * map = lv_buttonmatrix_get_map(kb);
    bool numbers = map == NUMBER_MAP;
    for(uint32_t i = 0; i < KEYBOARDS; i++) {
        if(s_saved[i].kb != (numbers ? kb : NULL)) continue;
        s_saved[i].kb = numbers ? NULL : kb;
        lv_buttonmatrix_set_map(kb, numbers ? s_saved[i].map : NUMBER_MAP);
        if(!numbers) s_saved[i].map = map;
        return;
    }
}

static void type_other(lv_obj_t * kb, const char * text)
{
    if(strcmp(text, LV_SYMBOL_BACKSPACE) == 0) {
        lv_textarea_delete_char(s.ta);
        size_t len = strlen(s.text);
        if(len > 0) s.text[len - 1] = '\0';
        return;
    }

    finish_pending();
    if(strcmp(text, LV_SYMBOL_OK) == 0) lv_obj_send_event(kb, LV_EVENT_READY, NULL);
    else if(strcmp(text, LV_SYMBOL_KEYBOARD) == 0) lv_obj_send_event(kb, LV_EVENT_CANCEL, NULL);
    else if(strcmp(text, LV_SYMBOL_LEFT) == 0) lv_textarea_cursor_left(s.ta);
    else if(strcmp(text, LV_SYMBOL_RIGHT) == 0) lv_textarea_cursor_right(s.ta);
    else if(strcmp(text, "空白") == 0) lv_textarea_add_text(s.ta, " ");
    else if(strcmp(text, "123") == 0 || strcmp(text, "かな") == 0) toggle_numbers(kb);
    else lv_textarea_add_text(s.ta, text);
}

/* A tap outside the keyboard, such as on Save, also finishes the last n */
static void on_press_anywhere(lv_event_t * e)
{
    if(s.ta && lv_event_get_param(e) != s.kb) finish_pending();
}

static void on_textarea_delete(lv_event_t * e)
{
    if(lv_event_get_target(e) != s.ta) return;
    s.ta = NULL;
    s.text[0] = '\0';
}

static void use_textarea(lv_obj_t * ta)
{
    if(ta == s.ta) return;
    if(s.ta) lv_obj_remove_event_cb(s.ta, on_textarea_delete);
    s.ta = ta;
    s.text[0] = '\0';
    if(ta) lv_obj_add_event_cb(ta, on_textarea_delete, LV_EVENT_DELETE, NULL);
}

void hmi_romaji_on_key(lv_event_t * e)
{
    static lv_indev_t * watched;
    lv_event_code_t code = lv_event_get_code(e);
    lv_obj_t * kb = lv_event_get_current_target(e);

    if(code == LV_EVENT_DELETE) {
        for(uint32_t i = 0; i < KEYBOARDS; i++) {
            if(s_saved[i].kb == kb) s_saved[i].kb = NULL;
        }
        if(s.kb == kb) s.kb = NULL;
        return;
    }
    if(code != LV_EVENT_VALUE_CHANGED) return;

    uint32_t id = lv_buttonmatrix_get_selected_button(kb);
    const char * text = id == LV_BUTTONMATRIX_BUTTON_NONE ? NULL : lv_buttonmatrix_get_button_text(kb, id);
    if(text == NULL) return;

    use_textarea(hmi_keyboard_find_textarea(kb));
    if(s.ta == NULL) return;

    lv_indev_t * indev = lv_indev_active();
    if(indev && indev != watched) {
        lv_indev_add_event_cb(indev, on_press_anywhere, LV_EVENT_PRESSED, NULL);
        watched = indev;
    }

    const char * kana_type = lv_event_get_user_data(e);
    s.kb = kb;
    s.katakana = kana_type && strcmp(kana_type, "katakana") == 0;

    /* The cursor was moved, or the text was changed by something else */
    if(lv_textarea_get_cursor_pos(s.ta) != s.cursor) s.text[0] = '\0';

    if(text[0] >= 'a' && text[0] <= 'z' && text[1] == '\0') type_letter(text[0]);
    else type_other(kb, text);

    if(s.ta) s.cursor = lv_textarea_get_cursor_pos(s.ta);
}
