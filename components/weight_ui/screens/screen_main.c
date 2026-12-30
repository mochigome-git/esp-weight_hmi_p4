/**
 * @file screen_main.c
 * Live values and buttons of screens/hmi_main.xml
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "ui_common.h"
#include "esp_log.h"
#include "esp_timer.h"
#include "weight_config.h"
#include "weight_model_store.h"
#include "weight_mqtt.h"
#include "weight_state.h"

static const char *TAG = "scr_main";

#define REFRESH_MS 100
#define LOT_COOLDOWN_US (3 * 1000000LL)
#define LOT_ACK_TIMEOUT_US (10 * 1000000LL) /* give up waiting for lot/ack */

static struct
{
    lv_obj_t *device, *clock, *wifi, *mqtt;
    lv_obj_t *dropdown, *model, *upper, *standard, *lower;
    lv_obj_t *runstop, *runstop_lbl;
    lv_obj_t *lot_val, *lot_since;
    lv_obj_t *card, *status, *pass_count, *weight, *unit;
    lv_obj_t *alert, *alert_lbl;
} s_w;

static uint32_t s_seen_lot_seq; /* last NEW LOT result already shown */
static int64_t s_last_lot_us;

/* What the dropdown list was built from */
static uint32_t s_list_revision;
static size_t s_list_count;
static bool s_list_has_hint; /* first entry is "(none - pick one)" */
static bool s_list_built;

/* ------------------------------------------------------------ model dropdown */

/* LVGL reports a pick only when the selection changes. While no model is active
 * the list starts with a hint entry, so the first real model can be picked too. */
static void rebuild_dropdown(bool with_hint)
{
    size_t n = weight_model_store_count();
    size_t cap = (n + 1) * (WEIGHT_MAX_MODEL_NAME + 1) + 64;
    char *buf = malloc(cap);
    if (!buf)
        return;

    size_t off = 0;
    size_t shown = 0;
    if (with_hint)
        off = (size_t)snprintf(buf, cap, "%s", TR(main_model_empty));
    for (size_t i = 0; i < n; i++)
    {
        weight_model_t m;
        if (!weight_model_store_get(i, &m) || m.deleted)
            continue;
        int w = snprintf(buf + off, cap - off, "%s%s", off ? "\n" : "", m.name);
        if (w < 0 || (size_t)w >= cap - off)
            break;
        off += (size_t)w;
        shown++;
    }
    if (shown == 0)
    {
        snprintf(buf, cap, "%s", TR(main_model_none));
        with_hint = true; /* the only entry is not a model */
    }
    lv_dropdown_set_options(s_w.dropdown, buf);
    free(buf);
    s_list_has_hint = with_hint;
}

/* Position of the active model in the list */
static int32_t active_position(const char *id)
{
    int32_t pos = s_list_has_hint ? 1 : 0;
    size_t n = weight_model_store_count();
    for (size_t i = 0; i < n; i++)
    {
        weight_model_t m;
        if (!weight_model_store_get(i, &m) || m.deleted)
            continue;
        if (strcmp(m.id, id) == 0)
            return pos;
        pos++;
    }
    return -1;
}

static void refresh_dropdown(const weight_state_snapshot_t *snap)
{
    if (!s_w.dropdown || lv_dropdown_is_open(s_w.dropdown))
        return; /* do not change the list under the finger */

    static char s_shown_id[WEIGHT_MAX_MODEL_ID_LEN];
    const char *id = snap->model.valid ? snap->model.id : "";
    uint32_t rev = weight_model_store_revision();
    size_t count = weight_model_store_count();
    if (s_list_built && rev == s_list_revision && count == s_list_count && strcmp(id, s_shown_id) == 0)
        return;

    s_list_built = true;
    s_list_revision = rev;
    s_list_count = count;
    ui_utf8_copy(s_shown_id, id, sizeof(s_shown_id));

    rebuild_dropdown(!snap->model.valid);
    int32_t pos = snap->model.valid ? active_position(id) : 0;
    if (pos < 0)
    {
        /* the active model is not in the list any more: show the hint again */
        rebuild_dropdown(true);
        pos = 0;
    }
    lv_subject_set_int(subject_hmi_model, pos);
    lv_dropdown_set_selected(s_w.dropdown, (uint32_t)pos);
}

void hmi_main_on_model_picked(lv_event_t *e)
{
    int32_t pick = (int32_t)lv_dropdown_get_selected(lv_event_get_target_obj(e));
    if (s_list_has_hint)
        pick--;
    if (pick < 0)
        return;

    size_t n = weight_model_store_count();
    for (size_t i = 0; i < n; i++)
    {
        weight_model_t m;
        if (!weight_model_store_get(i, &m) || m.deleted)
            continue;
        if (pick-- > 0)
            continue;

        weight_active_model_t am = {0};
        strlcpy(am.id, m.id, sizeof(am.id));
        strlcpy(am.name, m.name, sizeof(am.name));
        strlcpy(am.unit, m.unit[0] ? m.unit : "g", sizeof(am.unit));
        am.lower_limit = m.lower_limit;
        am.standard = m.standard;
        am.upper_limit = m.upper_limit;
        am.valid = true;
        weight_state_set_active_model(&am);
        return;
    }
}

/* ------------------------------------------------------------------- refresh */

static const char *status_text(const weight_state_snapshot_t *s)
{
    if (s->mode != WEIGHT_MODE_RUN)
        return s->model.valid ? TR(main_status_idle_model) : TR(main_status_idle);
    if (!s->last_stable)
        return TR(main_status_weighing);
    switch (s->last_status)
    {
    case WEIGHT_STATUS_PASS:
        return TR(main_status_pass);
    case WEIGHT_STATUS_HIGH:
        return TR(main_status_high);
    case WEIGHT_STATUS_LOW:
        return TR(main_status_low);
    default:
        return TR(main_status_run);
    }
}

/* PASS/HIGH/LOW only once the reading is stable, neutral while an item is being placed */
static lv_color_t card_color(const weight_state_snapshot_t *s)
{
    if (s->mode == WEIGHT_MODE_RUN && s->last_stable)
    {
        switch (s->last_status)
        {
        case WEIGHT_STATUS_PASS:
            return HMI_COLOR_PASS;
        case WEIGHT_STATUS_HIGH:
            return HMI_COLOR_HIGH;
        case WEIGHT_STATUS_LOW:
            return HMI_COLOR_LOW;
        default:
            break;
        }
    }
    return COLOR_DARK_PANEL;
}

static void refresh_lot(weight_state_snapshot_t *snap)
{
    if (snap->lot_req_pending && esp_timer_get_time() - snap->lot_req_since_us > LOT_ACK_TIMEOUT_US)
    {
        weight_state_lot_request_finish(WEIGHT_LOT_RESULT_TIMEOUT);
        weight_state_get_snapshot(snap);
    }

    bool active = snap->lot_known && snap->lot_active;
    if (active)
        ui_textf(s_w.lot_val, "#%ld", (long)snap->lot_number);
    else
        ui_text(s_w.lot_val, snap->lot_known ? TR(main_lot_none) : "--");
    ui_text_color(s_w.lot_val, active ? COLOR_DARK_TEXT : HMI_COLOR_TEXT_DIM);

    char since[64] = "";
    if (snap->lot_req_pending)
        strlcpy(since, TR(main_lot_pending), sizeof(since));
    else if (active && snap->lot_started_ts > 0)
    {
        struct tm lt;
        char hhmm[8];
        localtime_r(&snap->lot_started_ts, &lt);
        strftime(hhmm, sizeof(hhmm), "%H:%M", &lt);
        snprintf(since, sizeof(since), TR(main_lot_since_fmt), hhmm);
    }
    ui_text(s_w.lot_since, since);
    ui_text_color(s_w.lot_since, snap->lot_req_pending ? COLOR_ACCENT : HMI_COLOR_TEXT_MUTED);

    /* One message for each finished NEW LOT request */
    if (snap->lot_result_seq == s_seen_lot_seq)
        return;
    s_seen_lot_seq = snap->lot_result_seq;
    char msg[96];
    switch (snap->lot_result)
    {
    case WEIGHT_LOT_RESULT_OK:
        snprintf(msg, sizeof(msg), TR(main_lot_ok_fmt), (long)snap->lot_number);
        ui_toast(msg, HMI_COLOR_PASS_DARK);
        break;
    case WEIGHT_LOT_RESULT_ERROR:
        ui_toast(TR(main_lot_failed), HMI_COLOR_HIGH_DARK);
        break;
    case WEIGHT_LOT_RESULT_TIMEOUT:
        ui_toast(TR(main_lot_timeout), HMI_COLOR_HIGH_DARK);
        break;
    default:
        break;
    }
}

static void refresh_wifi(bool connected)
{
    if (!s_w.wifi)
        return;
    /* the editor sets the color on the images inside the icon */
    lv_color_t c = connected ? HMI_COLOR_PASS : HMI_COLOR_TEXT_DIM;
    uint32_t n = lv_obj_get_child_count(s_w.wifi);
    for (uint32_t i = 0; i < n; i++)
    {
        lv_obj_t *img = lv_obj_get_child(s_w.wifi, (int32_t)i);
        if (!lv_color_eq(lv_obj_get_style_image_recolor(img, 0), c))
            lv_obj_set_style_image_recolor(img, c, 0);
    }
    ui_update_wifi_level();
}

static void refresh(void)
{
    weight_state_snapshot_t snap;
    weight_state_get_snapshot(&snap);
    const weight_config_t *cfg = weight_config_get();
    int dec = cfg->decimal_places;

    refresh_dropdown(&snap);

    ui_textf(s_w.weight, "%.*f", dec, (double)snap.last_reading);
    ui_text(s_w.unit, weight_config_unit_str(cfg->unit));
    ui_text(s_w.status, status_text(&snap));
    ui_textf(s_w.pass_count, "%s  %lu", TR(main_pass_count), (unsigned long)snap.pass_count);
    ui_bg_color(s_w.card, card_color(&snap));

    if (snap.model.valid)
    {
        ui_text(s_w.model, snap.model.name);
        ui_textf(s_w.upper, "%.*f", dec, (double)snap.model.upper_limit);
        ui_textf(s_w.standard, "%.*f", dec, (double)snap.model.standard);
        ui_textf(s_w.lower, "%.*f", dec, (double)snap.model.lower_limit);
    }
    else
    {
        ui_text(s_w.model, TR(main_model_empty));
        ui_text(s_w.upper, "");
        ui_text(s_w.standard, "");
        ui_text(s_w.lower, "");
    }

    refresh_lot(&snap);

    bool run = snap.mode == WEIGHT_MODE_RUN;
    ui_text(s_w.runstop_lbl, run ? TR(main_btn_stop) : TR(main_btn_ready));
    ui_bg_color(s_w.runstop, run ? HMI_COLOR_HIGH_DARK : HMI_COLOR_PASS_DARK);

    refresh_wifi(snap.wifi_connected);
    ui_text_color(s_w.mqtt, snap.mqtt_connected ? HMI_COLOR_PASS : HMI_COLOR_TEXT_DIM);

    /* No clock until NTP has set a real time */
    time_t now = time(NULL);
    struct tm tm_info;
    char clock[16] = "--:--:--";
    localtime_r(&now, &tm_info);
    if (tm_info.tm_year > 2020 - 1900)
        strftime(clock, sizeof(clock), "%H:%M:%S", &tm_info);
    ui_text(s_w.clock, clock);

    ui_text(s_w.device, cfg->device_name[0] ? cfg->device_name
                        : cfg->device_id[0] ? cfg->device_id
                                            : snap.device_id);

    if (snap.alert_active)
    {
        bool high = snap.alert_status == WEIGHT_STATUS_HIGH;
        ui_textf(s_w.alert_lbl, "%s (%.*f)", high ? TR(main_alert_high) : TR(main_alert_low), dec,
                 (double)(high ? snap.model.upper_limit : snap.model.lower_limit));
    }
    ui_hidden(s_w.alert, !snap.alert_active);
}

static void refresh_cb(lv_timer_t *t)
{
    if (lv_timer_get_user_data(t) == lv_screen_active())
        refresh();
}

void hmi_main_on_screen_load(lv_event_t *e)
{
    lv_obj_t *scr = lv_event_get_current_target_obj(e);

    s_w.device = ui_find(scr, "device_lbl");
    s_w.clock = ui_find(scr, "clock_lbl");
    s_w.wifi = ui_find(scr, "wifi_icon");
    s_w.mqtt = ui_find(scr, "mqtt_lbl");
    s_w.dropdown = ui_find(scr, "model_dropdown");
    s_w.model = ui_find_in(scr, "model_field", "value_lbl");
    s_w.upper = ui_find_in(scr, "upper_field", "value_lbl");
    s_w.standard = ui_find_in(scr, "standard_field", "value_lbl");
    s_w.lower = ui_find_in(scr, "lower_field", "value_lbl");
    s_w.runstop = ui_find(scr, "runstop_btn");
    s_w.runstop_lbl = ui_find(s_w.runstop, "label");
    s_w.lot_val = ui_find(scr, "lot_val_lbl");
    s_w.lot_since = ui_find(scr, "lot_since_lbl");
    s_w.card = ui_find(scr, "weight_card");
    s_w.status = ui_find(scr, "status_lbl");
    s_w.pass_count = ui_find(scr, "pass_count_lbl");
    s_w.weight = ui_find(scr, "weight_lbl");
    s_w.unit = ui_find(scr, "unit_lbl");
    s_w.alert = ui_find(scr, "alert_banner");
    s_w.alert_lbl = ui_find(scr, "alert_lbl");

    lv_subject_set_int(subject_hmi_popup, HMI_POPUP_NONE);
    s_list_built = false;
    refresh();
    ui_screen_timer(scr, refresh_cb, REFRESH_MS);
}

/* ------------------------------------------------------------------- buttons */

void hmi_main_on_runstop_btn(lv_event_t *e)
{
    LV_UNUSED(e);
    if (weight_state_get_mode() == WEIGHT_MODE_RUN)
        weight_state_set_mode(WEIGHT_MODE_IDLE);
    else if (weight_state_has_active_model())
        weight_state_set_mode(WEIGHT_MODE_RUN);
    else
        ESP_LOGW(TAG, "cannot start: no model selected");
}

void hmi_main_on_alert_dismiss(lv_event_t *e)
{
    LV_UNUSED(e);
    weight_state_dismiss_alert();
}

/* The editor opens the popup first, then calls this */
void hmi_main_on_newlot_btn(lv_event_t *e)
{
    LV_UNUSED(e);
    if (s_last_lot_us && esp_timer_get_time() - s_last_lot_us < LOT_COOLDOWN_US)
        lv_subject_set_int(subject_hmi_popup, HMI_POPUP_NONE); /* accidental double tap */
}

void hmi_main_on_lot_confirm(lv_event_t *e)
{
    LV_UNUSED(e);
    esp_err_t err = weight_mqtt_publish_new_lot();
    if (err == ESP_OK)
    {
        weight_state_reset_pass_count(); /* new lot -> count from zero */
        s_last_lot_us = esp_timer_get_time();
        ui_toast(TR(main_lot_sent), HMI_COLOR_PASS_DARK);
    }
    else if (err == ESP_ERR_NOT_FOUND)
        ui_toast(TR(main_lot_no_machine), HMI_COLOR_HIGH_DARK);
    else
        ui_toast(TR(main_lot_offline), HMI_COLOR_HIGH_DARK);
}
