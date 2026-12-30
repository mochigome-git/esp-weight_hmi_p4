/**
 * @file screen_models.c
 * Fills the list of screens/hmi_models.xml
 */
#include <stdio.h>
#include "ui_common.h"
#include "weight_config.h"
#include "weight_model_store.h"

/* The list can change while it is shown, so each row keeps the id, not the position */
static void on_row_click(lv_event_t *e)
{
    screen_model_edit_set_id(lv_event_get_user_data(e));
    ui_go(hmi_model_edit_create);
}

static void on_row_delete(lv_event_t *e)
{
    lv_free(lv_event_get_user_data(e));
}

void hmi_models_on_new(lv_event_t *e)
{
    LV_UNUSED(e);
    screen_model_edit_set_id(NULL);
}

void hmi_models_on_screen_load(lv_event_t *e)
{
    lv_obj_t *scr = lv_event_get_current_target_obj(e);
    lv_obj_t *list = ui_find(scr, "list");
    if (!list)
        return;

    /* Child 0 is the column header, the rest are the editor's example rows */
    while (lv_obj_get_child_count(list) > 1)
        lv_obj_delete(lv_obj_get_child(list, -1));

    int dec = weight_config_get()->decimal_places;
    size_t n = weight_model_store_count();
    unsigned shown = 0;
    for (size_t i = 0; i < n; i++)
    {
        weight_model_t m;
        if (!weight_model_store_get(i, &m) || m.deleted)
            continue;
        char lower[24], standard[24], upper[24];
        snprintf(lower, sizeof(lower), "%.*f", dec, (double)m.lower_limit);
        snprintf(standard, sizeof(standard), "%.*f", dec, (double)m.standard);
        snprintf(upper, sizeof(upper), "%.*f", dec, (double)m.upper_limit);
        lv_obj_t *row = hmi_model_row_create(list, m.name, lower, standard, upper);
        if (!row)
            break;
        char *id = lv_strdup(m.id);
        lv_obj_add_event_cb(row, on_row_click, LV_EVENT_CLICKED, id);
        lv_obj_add_event_cb(row, on_row_delete, LV_EVENT_DELETE, id);
        shown++;
    }

    ui_textf(ui_find(scr, "title_lbl"), TR(models_title_fmt), shown);

    if (shown == 0)
    {
        lv_obj_t *empty = lv_label_create(list);
        lv_obj_set_style_text_font(empty, hmi_font_18, 0);
        lv_obj_set_style_text_color(empty, HMI_COLOR_TEXT_MUTED, 0);
        lv_obj_set_style_pad_all(empty, 20, 0);
        lv_label_set_text(empty, TR(models_empty));
    }
}
