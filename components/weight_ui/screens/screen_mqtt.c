/**
 * @file screen_mqtt.c
 * Broker settings of screens/hmi_mqtt.xml
 */
#include <stdio.h>
#include <stdlib.h>
#include "ui_common.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "weight_config.h"
#include "weight_mqtt.h"

static const char *TAG = "scr_mqtt";

static struct
{
    lv_obj_t *host, *port, *user, *pass;
} s_w;

static bool s_port_edited;   /* the user typed a port, so TLS must not change it */
static bool s_setting_port;  /* we are writing the port, not the user */

static void set_port(unsigned port)
{
    char buf[8];
    snprintf(buf, sizeof(buf), "%u", port);
    s_setting_port = true;
    ui_ta_set(s_w.port, buf);
    s_setting_port = false;
}

void hmi_mqtt_on_screen_load(lv_event_t *e)
{
    lv_obj_t *scr = lv_event_get_current_target_obj(e);
    const weight_config_t *cfg = weight_config_get();

    s_w.host = ui_find(scr, "host_ta");
    s_w.port = ui_find(scr, "port_ta");
    s_w.user = ui_find(scr, "user_ta");
    s_w.pass = ui_find(scr, "pass_ta");

    ui_ta_set(s_w.host, cfg->mqtt_host);
    set_port(cfg->mqtt_port ? cfg->mqtt_port : 8883);
    ui_ta_set(s_w.user, cfg->mqtt_user);
    ui_ta_set(s_w.pass, cfg->mqtt_pass);
    ui_ta_placeholder(s_w.host, TR(mqtt_host_placeholder));
    ui_ta_placeholder(s_w.user, TR(mqtt_user_placeholder));
    ui_ta_placeholder(s_w.pass, TR(mqtt_pass_placeholder));
    lv_subject_set_int(subject_hmi_tls, cfg->mqtt_tls ? 1 : 0);
    s_port_edited = false;
}

void hmi_mqtt_on_port_value_changed(lv_event_t *e)
{
    LV_UNUSED(e);
    if (!s_setting_port)
        s_port_edited = true;
}

void hmi_mqtt_on_tls_changed(lv_event_t *e)
{
    if (!s_port_edited)
        set_port(lv_obj_has_state(lv_event_get_target_obj(e), LV_STATE_CHECKED) ? 8883 : 1883);
}

/* Reconnecting blocks, so it can not run on the LVGL task */
static void connect_task(void *arg)
{
    LV_UNUSED(arg);
    esp_err_t err = weight_mqtt_restart();
    if (err == ESP_OK)
    {
        for (int i = 0; i < 80 && !weight_mqtt_is_connected(); i++)
            vTaskDelay(pdMS_TO_TICKS(100));
    }
    else
    {
        ESP_LOGW(TAG, "restart failed: %s", esp_err_to_name(err));
    }
    if (!weight_mqtt_is_connected())
    {
        ui_loading_set_text(TR(mqtt_connect_failed));
        vTaskDelay(pdMS_TO_TICKS(1500));
    }
    ui_loading_hide();
    vTaskDelete(NULL);
}

void hmi_mqtt_on_connect(lv_event_t *e)
{
    LV_UNUSED(e);
    const char *host = ui_ta_get(s_w.host);
    long port = strtol(ui_ta_get(s_w.port), NULL, 10);
    bool tls = lv_subject_get_int(subject_hmi_tls) != 0;

    if (host[0] == '\0')
    {
        ui_toast(TR(mqtt_host_required), HMI_COLOR_HIGH_DARK);
        return;
    }
    if (port < 1 || port > 65535)
    {
        char msg[64];
        snprintf(msg, sizeof(msg), "%s: %s", TR(mqtt_port), TR(mqtt_port_invalid));
        ui_toast(msg, HMI_COLOR_HIGH_DARK);
        return;
    }

    ESP_LOGI(TAG, "saving %s:%ld tls=%d", host, port, tls);
    weight_config_set_mqtt(host, (uint16_t)port, ui_ta_get(s_w.user), ui_ta_get(s_w.pass), tls);
    weight_config_save();

    ui_loading_show(TR(mqtt_connecting));
    if (xTaskCreate(connect_task, "mqtt_connect", 4096, NULL, 5, NULL) != pdPASS)
        ui_loading_hide();
    ui_go(hmi_settings_create);
}
