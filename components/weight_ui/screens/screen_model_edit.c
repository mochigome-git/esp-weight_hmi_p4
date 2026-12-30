/**
 * @file screen_model_edit.c
 * Edits one model with the number pad of screens/hmi_model_edit.xml
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ui_common.h"
#include "esp_log.h"
#include "weight_config.h"
#include "weight_model_store.h"
#include "weight_mqtt.h"

static const char *TAG = "scr_edit";

enum
{
    FIELD_NAME = 0, /* the numbers are the user_data set in the editor */
    FIELD_LOWER,
    FIELD_STANDARD,
    FIELD_UPPER,
    FIELD_COUNT
};

static const char *const FIELD_WIDGETS[FIELD_COUNT] = {
    "name_field", "lower_field", "standard_field", "upper_field"};

static char s_edit_id[WEIGHT_MAX_MODEL_ID_LEN]; /* "" = new model */
static weight_model_t s_model;
static char s_num[FIELD_COUNT][16]; /* limits as typed, FIELD_NAME is unused */
static int s_active;

static struct
{
    lv_obj_t *field[FIELD_COUNT];
    lv_obj_t *value[FIELD_COUNT];
    lv_obj_t *status_icon, *status_lbl, *name_ta;
} s_w;

void screen_model_edit_set_id(const char *id)
{
    strlcpy(s_edit_id, id ? id : "", sizeof(s_edit_id));
}

/* NULL when the model can be saved, else what is wrong */
static const char *problem(void)
{
    float lo = strtof(s_num[FIELD_LOWER], NULL);
    float std = strtof(s_num[FIELD_STANDARD], NULL);
    float up = strtof(s_num[FIELD_UPPER], NULL);

    if (s_model.name[0] == '\0')
        return TR(edit_status_name_empty);
    if (lo > std)
        return TR(edit_status_lower);
    if (std > up)
        return TR(edit_status_upper);
    if (lo == 0 && std == 0 && up == 0)
        return TR(edit_status_all_zero);
    return NULL;
}

static void refresh(void)
{
    ui_text(s_w.value[FIELD_NAME], s_model.name[0] ? s_model.name : "-");
    for (int i = FIELD_LOWER; i < FIELD_COUNT; i++)
        ui_text(s_w.value[i], s_num[i][0] ? s_num[i] : "0");
    for (int i = 0; i < FIELD_COUNT; i++)
        ui_bg_color(s_w.field[i], i == s_active ? HMI_COLOR_PASS_DARK : COLOR_DARK_PANEL);

    const char *bad = problem();
    ui_text(s_w.status_lbl, bad ? bad : TR(edit_status_ready));
    ui_text_color(s_w.status_lbl, bad ? HMI_COLOR_HIGH : HMI_COLOR_PASS);
    ui_hidden(s_w.status_icon, bad != NULL);
}

static void number_to_text(int field, float v)
{
    if (v == 0.0f)
        s_num[field][0] = '\0'; /* empty, so typing starts a new number */
    else
        snprintf(s_num[field], sizeof(s_num[field]), "%.*f",
                 weight_config_get()->decimal_places, (double)v);
}

void hmi_model_edit_on_screen_load(lv_event_t *e)
{
    lv_obj_t *scr = lv_event_get_current_target_obj(e);
    for (int i = 0; i < FIELD_COUNT; i++)
    {
        s_w.field[i] = ui_find(scr, FIELD_WIDGETS[i]);
        s_w.value[i] = ui_find(s_w.field[i], "value_lbl");
    }
    s_w.status_icon = ui_find(scr, "status_icon");
    s_w.status_lbl = ui_find(scr, "status_lbl");
    s_w.name_ta = ui_find(scr, "model_name_ta");
    lv_subject_set_int(subject_hmi_popup, HMI_POPUP_NONE);

    bool exists = s_edit_id[0] && weight_model_store_find_by_id(s_edit_id, &s_model);
    if (!exists)
    {
        memset(&s_model, 0, sizeof(s_model));
        strlcpy(s_model.unit, "g", sizeof(s_model.unit));
    }
    number_to_text(FIELD_LOWER, s_model.lower_limit);
    number_to_text(FIELD_STANDARD, s_model.standard);
    number_to_text(FIELD_UPPER, s_model.upper_limit);
    s_active = FIELD_NAME;

    ui_text(ui_find(scr, "title_lbl"), exists ? TR(edit_title_edit) : TR(edit_title_new));
    ui_hidden(ui_find(scr, "delete_btn"), !exists);
    ui_ta_placeholder(s_w.name_ta, TR(edit_name_placeholder));
    refresh();
}

/* The editor opens the name popup itself when the name field is tapped */
void hmi_model_edit_on_field_click(lv_event_t *e)
{
    s_active = atoi(lv_event_get_user_data(e));
    if (s_active < 0 || s_active >= FIELD_COUNT)
        s_active = FIELD_NAME;
    if (s_active == FIELD_NAME)
        ui_ta_set(s_w.name_ta, s_model.name);
    refresh();
}

void hmi_model_edit_on_name_save(lv_event_t *e)
{
    LV_UNUSED(e);
    ui_utf8_copy(s_model.name, ui_ta_get(s_w.name_ta), sizeof(s_model.name));
    s_active = FIELD_LOWER;
    refresh();
}

static void save(void)
{
    if (problem())
        return; /* the status line already says why */

    s_model.lower_limit = strtof(s_num[FIELD_LOWER], NULL);
    s_model.standard = strtof(s_num[FIELD_STANDARD], NULL);
    s_model.upper_limit = strtof(s_num[FIELD_UPPER], NULL);

    esp_err_t err = weight_model_store_save_from_ui(&s_model);
    if (err != ESP_OK)
        ESP_LOGE(TAG, "save failed: %s", esp_err_to_name(err));
    weight_mqtt_publish_model_push(&s_model);
    ui_go(hmi_models_create);
}

void hmi_model_edit_on_numpad_btn(lv_event_t *e)
{
    char c = *(const char *)lv_event_get_user_data(e);
    if (c == 'S')
    {
        save();
        return;
    }

    bool name = s_active == FIELD_NAME;
    char *text = name ? s_model.name : s_num[s_active];
    size_t len = strlen(text);
    if (c == 'C')
        text[0] = '\0';
    else if (c == 'B')
        ui_utf8_backspace(text);
    else if (name)
        return; /* the name has its own keyboard */
    else if (c == '.' && strchr(text, '.'))
        return;
    else if (c == '.' && len == 0)
        strlcpy(text, "0.", sizeof(s_num[0]));
    else if (len < sizeof(s_num[0]) - 1)
    {
        text[len] = c;
        text[len + 1] = '\0';
    }
    refresh();
}

void hmi_model_edit_on_delete(lv_event_t *e)
{
    LV_UNUSED(e);
    if (s_model.id[0] == '\0')
        return;
    ESP_LOGI(TAG, "delete model %s", s_model.id);
    weight_mqtt_publish_model_delete(s_model.id);
    weight_model_store_delete_local(s_model.id);
    ui_go(hmi_models_create);
}
