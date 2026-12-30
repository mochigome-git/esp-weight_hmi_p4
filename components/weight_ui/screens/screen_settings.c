/**
 * @file screen_settings.c
 * Cards and popups of screens/hmi_settings.xml
 *
 * The editor opens and closes the popups (subject_hmi_popup) before it calls the
 * functions below. A popup that must stay open is opened again from here.
 */
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ui_common.h"
#include "esp_app_desc.h"
#include "esp_heap_caps.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "weight_audio.h"
#include "weight_config.h"
#include "weight_mqtt.h"
#include "weight_state.h"

static const uint8_t STABILITY_WINDOWS[] = {3, 5, 7, 10}; /* same order as the popup */
#define STABILITY_COUNT (sizeof(STABILITY_WINDOWS) / sizeof(STABILITY_WINDOWS[0]))

static struct
{
    lv_obj_t *wifi, *mqtt, *unit, *decimal, *scale, *stability, *audio, *device, *tenant, *about;
    lv_obj_t *lang_en, *lang_ja;
    lv_obj_t *device_name, *device_id, *machine_id, *device_error;
    lv_obj_t *tenant_short, *tenant_id;
} s_w;

/* -------------------------------------------------------------------- values */

static const char *decimal_text(int places)
{
    switch (places)
    {
    case 0:
        return TR(settings_dec_0);
    case 1:
        return TR(settings_dec_1);
    case 2:
        return TR(settings_dec_2);
    default:
        return TR(settings_dec_3);
    }
}

static void refresh(void)
{
    const weight_config_t *cfg = weight_config_get();
    weight_state_snapshot_t snap;
    weight_state_get_snapshot(&snap);
    int dec = cfg->decimal_places;

    if (cfg->wifi_ssid[0])
        ui_textf(s_w.wifi, "%s | %s", cfg->wifi_ssid,
                 snap.wifi_connected ? TR(status_connected) : TR(status_disconnected));
    else
        ui_text(s_w.wifi, TR(status_not_configured));

    if (cfg->mqtt_host[0])
        ui_textf(s_w.mqtt, "%s:%u | %s", cfg->mqtt_host, (unsigned)cfg->mqtt_port,
                 snap.mqtt_connected ? TR(status_connected) : TR(status_disconnected));
    else
        ui_text(s_w.mqtt, TR(status_not_configured));

    ui_text(s_w.unit, weight_config_unit_str(cfg->unit));
    ui_text(s_w.decimal, decimal_text(dec));
    ui_textf(s_w.scale, "baud %lu | zero %.*f", (unsigned long)cfg->uart_baud, dec, (double)cfg->zero_threshold);
    ui_textf(s_w.stability, "%u samples | +-%.*f%s", (unsigned)cfg->stability_window, dec,
             (double)cfg->stability_tolerance, weight_config_unit_str(cfg->unit));
    ui_textf(s_w.audio, "vol %u | %s", (unsigned)cfg->audio_volume,
             cfg->audio_muted ? TR(status_muted) : TR(status_unmuted));
    ui_textf(s_w.device, "%s | D:%.8s | M:%.8s", cfg->device_name[0] ? cfg->device_name : "-",
             cfg->device_id[0] ? cfg->device_id : "--------",
             cfg->machine_id[0] ? cfg->machine_id : "--------");
    ui_textf(s_w.tenant, "%s | %s", cfg->tenant_short, cfg->tenant_id);

    unsigned up_min = (unsigned)(esp_timer_get_time() / 60000000LL);
    ui_textf(s_w.about, "heap %ukB | up %02u:%02u",
             (unsigned)(heap_caps_get_free_size(MALLOC_CAP_DEFAULT) / 1024), up_min / 60, up_min % 60);

    int lang = weight_config_get_lang();
    ui_bg_color(s_w.lang_en, lang == 1 ? HMI_COLOR_PANEL_ALT : COLOR_ACCENT);
    ui_bg_color(s_w.lang_ja, lang == 1 ? COLOR_ACCENT : HMI_COLOR_PANEL_ALT);
}

/* The popups highlight the option in these subjects */
static void sync_popups(void)
{
    const weight_config_t *cfg = weight_config_get();
    int32_t stability = 0;
    for (size_t i = 0; i < STABILITY_COUNT; i++)
        if (STABILITY_WINDOWS[i] == cfg->stability_window)
            stability = (int32_t)i;

    ui_subject(subject_hmi_unit, cfg->unit);
    ui_subject(subject_hmi_decimal, cfg->decimal_places);
    ui_subject(subject_hmi_stability, stability);
    ui_subject(subject_hmi_volume, cfg->audio_volume);
    ui_subject(subject_hmi_muted, cfg->audio_muted ? 1 : 0);
}

static void refresh_cb(lv_timer_t *t)
{
    if (lv_timer_get_user_data(t) == lv_screen_active())
        refresh();
}

void hmi_settings_on_screen_load(lv_event_t *e)
{
    lv_obj_t *scr = lv_event_get_current_target_obj(e);

    s_w.wifi = ui_find_in(scr, "wifi_card", "value_lbl");
    s_w.mqtt = ui_find_in(scr, "mqtt_card", "value_lbl");
    s_w.unit = ui_find_in(scr, "unit_card", "value_lbl");
    s_w.decimal = ui_find_in(scr, "decimal_card", "value_lbl");
    s_w.scale = ui_find_in(scr, "scale_card", "value_lbl");
    s_w.stability = ui_find_in(scr, "stability_card", "value_lbl");
    s_w.audio = ui_find_in(scr, "audio_card", "value_lbl");
    s_w.device = ui_find_in(scr, "device_card", "value_lbl");
    s_w.tenant = ui_find_in(scr, "tenant_card", "value_lbl");
    s_w.about = ui_find_in(scr, "about_card", "value_lbl");
    s_w.lang_en = ui_find(scr, "lang_en_btn");
    s_w.lang_ja = ui_find(scr, "lang_ja_btn");
    s_w.device_name = ui_find(scr, "device_name_ta");
    s_w.device_id = ui_find(scr, "device_id_ta");
    s_w.machine_id = ui_find(scr, "machine_id_ta");
    s_w.device_error = ui_find(scr, "device_error_lbl");
    s_w.tenant_short = ui_find(scr, "tenant_short_ta");
    s_w.tenant_id = ui_find(scr, "tenant_id_ta");

    /* Set at build time from the git tag, see read_project_version() in CMakeLists.txt */
    ui_textf(ui_find(scr, "version_lbl"), "v%s", esp_app_get_description()->version);

    lv_subject_set_int(subject_hmi_popup, HMI_POPUP_NONE);
    sync_popups();
    refresh();
    ui_screen_timer(scr, refresh_cb, 1000);
}

/* ------------------------------------------------- unit, decimals, stability */

static int option_index(lv_event_t *e)
{
    const char *txt = lv_event_get_user_data(e);
    return txt ? atoi(txt) : 0;
}

void hmi_settings_on_unit_option(lv_event_t *e)
{
    weight_config_set_unit((wcfg_unit_t)option_index(e));
    weight_config_save();
    refresh();
}

void hmi_settings_on_decimal_option(lv_event_t *e)
{
    weight_config_set_decimal((uint8_t)option_index(e));
    weight_config_save();
    refresh();
}

void hmi_settings_on_stability_option(lv_event_t *e)
{
    size_t i = (size_t)option_index(e);
    weight_config_set_stability(STABILITY_WINDOWS[i < STABILITY_COUNT ? i : 0],
                                weight_config_get()->stability_tolerance);
    weight_config_save();
    refresh();
}

/* --------------------------------------------------------------------- audio */

/* The slider moves subject_hmi_volume by itself. Save when the finger is lifted,
 * not on every step, to spare the flash. */
void hmi_settings_on_volume_released(lv_event_t *e)
{
    LV_UNUSED(e);
    weight_audio_set_volume((uint8_t)lv_subject_get_int(subject_hmi_volume));
    weight_audio_play(WEIGHT_AUDIO_CLICK);
    refresh();
}

void hmi_settings_on_mute(lv_event_t *e)
{
    LV_UNUSED(e);
    weight_audio_set_muted(true);
    refresh();
}

void hmi_settings_on_unmute(lv_event_t *e)
{
    LV_UNUSED(e);
    weight_audio_set_muted(false);
    refresh();
}

/* -------------------------------------------------------------------- device */

static bool is_uuid(const char *s)
{
    if (strlen(s) != 36)
        return false;
    for (int i = 0; i < 36; i++)
    {
        bool dash = i == 8 || i == 13 || i == 18 || i == 23;
        if (dash ? s[i] != '-' : !isxdigit((unsigned char)s[i]))
            return false;
    }
    return true;
}

static void lower_copy(char *dst, const char *src, size_t size)
{
    strlcpy(dst, src, size);
    for (char *p = dst; *p; p++)
        *p = (char)tolower((unsigned char)*p);
}

static void mark_field(lv_obj_t *ta, bool ok)
{
    if (!ta)
        return;
    lv_obj_remove_local_style_prop(ta, LV_STYLE_BORDER_COLOR, 0);
    lv_obj_remove_local_style_prop(ta, LV_STYLE_BORDER_WIDTH, 0);
    if (!ok)
    {
        lv_obj_set_style_border_color(ta, COLOR_DANGER, 0);
        lv_obj_set_style_border_width(ta, 2, 0);
    }
}

void hmi_settings_on_device_card(lv_event_t *e)
{
    LV_UNUSED(e);
    const weight_config_t *cfg = weight_config_get();
    ui_ta_set(s_w.device_name, cfg->device_name);
    ui_ta_set(s_w.device_id, cfg->device_id);
    ui_ta_set(s_w.machine_id, cfg->machine_id);
    mark_field(s_w.device_id, true);
    mark_field(s_w.machine_id, true);
    ui_text(s_w.device_error, "");
}

static void mqtt_restart_task(void *arg)
{
    LV_UNUSED(arg);
    weight_mqtt_restart(); /* new client ID + topics */
    vTaskDelete(NULL);
}

void hmi_settings_on_device_save(lv_event_t *e)
{
    LV_UNUSED(e);
    const weight_config_t *cfg = weight_config_get();
    char name[WCFG_MAX_DEVICE_NAME_LEN];
    char id[WCFG_MAX_DEVICE_ID_LEN];
    char machine[WCFG_MAX_MACHINE_ID_LEN];
    ui_utf8_copy(name, ui_ta_get(s_w.device_name), sizeof(name));
    lower_copy(id, ui_ta_get(s_w.device_id), sizeof(id));
    lower_copy(machine, ui_ta_get(s_w.machine_id), sizeof(machine));

    bool id_ok = is_uuid(id);                                   /* required */
    bool machine_ok = machine[0] == '\0' || is_uuid(machine);   /* empty = NEW LOT disabled */
    mark_field(s_w.device_id, id_ok);
    mark_field(s_w.machine_id, machine_ok);
    if (!id_ok || !machine_ok)
    {
        ui_textf(s_w.device_error, "%s\nxxxxxxxx-xxxx-xxxx-xxxx-xxxxxxxxxxxx", TR(ui_uuid_error));
        lv_subject_set_int(subject_hmi_popup, HMI_POPUP_DEVICE); /* keep it open */
        return;
    }

    bool id_changed = strcmp(cfg->device_id, id) != 0;
    bool machine_changed = strcmp(cfg->machine_id, machine) != 0;
    bool name_changed = strcmp(cfg->device_name, name) != 0; /* part of the MQTT client id */

    weight_config_set_device_name(name);
    weight_config_set_device_id(id);
    weight_config_set_machine_id(machine);
    weight_config_save();

    if (id_changed || machine_changed)
        weight_state_clear_lot(); /* the lot belongs to the old machine */
    if (id_changed || name_changed)
        xTaskCreate(mqtt_restart_task, "mqtt_rst", 4096, NULL, 5, NULL); /* asks for the lot again */
    else if (machine_changed)
        weight_mqtt_request_lot();
    refresh();
}

/* -------------------------------------------------------------------- tenant */

void hmi_settings_on_tenant_card(lv_event_t *e)
{
    LV_UNUSED(e);
    const weight_config_t *cfg = weight_config_get();
    ui_ta_set(s_w.tenant_short, cfg->tenant_short);
    ui_ta_set(s_w.tenant_id, cfg->tenant_id);
}

void hmi_settings_on_tenant_save(lv_event_t *e)
{
    LV_UNUSED(e);
    const char *id = ui_ta_get(s_w.tenant_id);
    const char *slug = ui_ta_get(s_w.tenant_short);
    if (id[0] && slug[0])
    {
        weight_config_set_tenant(id, slug);
        weight_config_save();
        weight_state_set_tenant(id, slug);
    }
    refresh();
}

/* ------------------------------------------------------------------ language */

static void set_language(int lang)
{
    weight_config_set_lang(lang);
    weight_config_save();
    ui_set_language(lang); /* updates every label that has a translation tag */
    refresh();
}

void hmi_settings_on_lang_en(lv_event_t *e)
{
    LV_UNUSED(e);
    set_language(0);
}

void hmi_settings_on_lang_ja(lv_event_t *e)
{
    LV_UNUSED(e);
    set_language(1);
}
