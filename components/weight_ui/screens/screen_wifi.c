/**
 * @file screen_wifi.c
 * Network list, connection and IP settings of screens/hmi_wifi.xml
 */
#include <stdio.h>
#include <string.h>
#include "ui_common.h"
#include "bsp/esp32_p4_wifi6_touch_lcd_x.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "weight_config.h"
#include "weight_wifi.h"

static const char *TAG = "scr_wifi";

#define MAX_AP 12

static lv_obj_t *s_scr; /* NULL while this screen is not shown */
static struct
{
    lv_obj_t *list;
    lv_obj_t *cur_ssid, *cur_detail, *cur_btn, *cur_btn_lbl;
    lv_obj_t *conn_icon, *conn, *net;
    lv_obj_t *pwd_lbl, *pwd;
    lv_obj_t *ip, *gateway, *netmask, *dns;
} s_w;

static char s_ssid[33];   /* picked network, "" = none */
static char s_marked[33]; /* connected network, marked in the list */

/* Written by the scan task, read on the LVGL task after the scan has finished */
static wifi_scan_entry_t s_ap[MAX_AP];
static size_t s_ap_count;
static volatile bool s_scanning;

static void show_networks(void);

/* ---------------------------------------------------------------- connection */

static void refresh(void)
{
    weight_wifi_info_t wi;
    weight_wifi_get_info(&wi);
    const char *mode = wi.static_ip ? TR(ui_static) : "DHCP";
    const char *ssid = wi.ssid[0] ? wi.ssid : TR(wifi_not_connected);
    bool connected = wi.state == WEIGHT_WIFI_CONNECTED;

    switch (wi.state)
    {
    case WEIGHT_WIFI_CONNECTED:
        ui_textf(s_w.cur_detail, "%d dBm    %s    %s", wi.rssi, wi.ip, mode);
        ui_text(s_w.conn, TR(status_connected));
        break;
    case WEIGHT_WIFI_CONNECTING:
        ui_textf(s_w.cur_detail, "%s    %s", TR(wifi_connecting), mode);
        ui_text(s_w.conn, TR(wifi_connecting));
        break;
    case WEIGHT_WIFI_DISCONNECTED:
        ui_textf(s_w.cur_detail, "%s    %s", TR(wifi_disconnected_manual), mode);
        ui_text(s_w.conn, TR(status_disconnected));
        break;
    default:
        ssid = TR(wifi_not_connected);
        ui_text(s_w.cur_detail, TR(wifi_select_network));
        ui_text(s_w.conn, TR(status_disconnected));
        break;
    }
    ui_text(s_w.cur_ssid, ssid);
    ui_text_color(s_w.cur_detail, connected ? COLOR_ACCENT : HMI_COLOR_TEXT_MUTED);
    ui_text_color(s_w.conn, connected ? COLOR_ACCENT : HMI_COLOR_TEXT_MUTED);
    ui_hidden(s_w.conn_icon, !connected);
    ui_update_wifi_level();

    /* Move the mark in the list when the connection changes */
    const char *marked = connected ? wi.ssid : "";
    if (strcmp(s_marked, marked) != 0)
    {
        strlcpy(s_marked, marked, sizeof(s_marked));
        if (!s_scanning)
            show_networks();
    }

    bool reconnect = wi.state == WEIGHT_WIFI_DISCONNECTED;
    ui_text(s_w.cur_btn_lbl, reconnect ? TR(wifi_reconnect) : TR(wifi_disconnect));
    ui_bg_color(s_w.cur_btn, reconnect ? HMI_COLOR_PASS_DARK : HMI_COLOR_HIGH_DARK);
    ui_hidden(s_w.cur_btn, wi.state == WEIGHT_WIFI_NO_CREDS);

    const weight_config_t *cfg = weight_config_get();
    if (cfg->wifi_use_static && cfg->wifi_ip[0])
        ui_textf(s_w.net, "%s: %s", TR(ui_static), cfg->wifi_ip);
    else
        ui_text(s_w.net, "DHCP");

    /* Say why joining failed, unless a password for another network is being typed */
    if (wi.new_creds_failed && s_ssid[0] == '\0')
    {
        const char *why = wi.fail == WEIGHT_WIFI_FAIL_AUTH        ? TR(wifi_wrong_password)
                          : wi.fail == WEIGHT_WIFI_FAIL_NOT_FOUND ? TR(wifi_ap_not_found)
                                                                  : TR(wifi_join_error);
        ui_textf(s_w.pwd_lbl, "%s \"%s\": %s", TR(wifi_join_failed), wi.failed_ssid, why);
    }
}

static void refresh_cb(lv_timer_t *t)
{
    if (lv_timer_get_user_data(t) == lv_screen_active())
        refresh();
}

static void clear_pick(void)
{
    s_ssid[0] = '\0';
    ui_ta_set(s_w.pwd, "");
    ui_text(s_w.pwd_lbl, TR(wifi_select_network));
}

/* From the Connect button and from the OK key of the keyboard */
void hmi_wifi_on_connect(lv_event_t *e)
{
    LV_UNUSED(e);
    if (s_ssid[0] == '\0')
        return;
    weight_wifi_connect(s_ssid, ui_ta_get(s_w.pwd));
    lv_subject_set_int(subject_hmi_field, 0);
    clear_pick();
    refresh();
}

/* The editor opens the "disconnect?" popup first, then calls this */
void hmi_wifi_on_cur_btn(lv_event_t *e)
{
    LV_UNUSED(e);
    weight_wifi_info_t wi;
    weight_wifi_get_info(&wi);
    if (wi.state == WEIGHT_WIFI_DISCONNECTED)
    {
        lv_subject_set_int(subject_hmi_popup, HMI_POPUP_NONE);
        weight_wifi_reconnect();
        refresh();
    }
}

void hmi_wifi_on_disconnect_confirm(lv_event_t *e)
{
    LV_UNUSED(e);
    weight_wifi_disconnect();
    refresh();
}

/* ---------------------------------------------------------------------- scan */

static void on_row_click(lv_event_t *e)
{
    strlcpy(s_ssid, lv_event_get_user_data(e), sizeof(s_ssid));
    ui_textf(s_w.pwd_lbl, "%s \"%s\":", TR(wifi_password_for), s_ssid);
    ui_ta_set(s_w.pwd, "");
    lv_subject_set_int(subject_hmi_field, 1); /* opens the keyboard */
}

static void on_row_delete(lv_event_t *e)
{
    lv_free(lv_event_get_user_data(e));
}

static void list_message(const char *text)
{
    lv_obj_clean(s_w.list);
    lv_obj_t *l = lv_label_create(s_w.list);
    lv_obj_set_style_text_font(l, hmi_font_16, 0);
    lv_obj_set_style_text_color(l, HMI_COLOR_TEXT_MUTED, 0);
    lv_obj_set_style_pad_all(l, 12, 0);
    lv_label_set_text(l, text);
}

static void show_networks(void)
{
    if (!s_w.list)
        return;
    if (s_ap_count == 0)
    {
        list_message(TR(wifi_no_networks));
        return;
    }

    lv_obj_clean(s_w.list);
    for (size_t i = 0; i < s_ap_count; i++)
    {
        const wifi_scan_entry_t *ap = &s_ap[i];
        bool current = s_marked[0] && strcmp(ap->ssid, s_marked) == 0;
        char signal[16];
        snprintf(signal, sizeof(signal), "%ddBm", ap->rssi);
        lv_obj_t *row = hmi_wifi_row_create(s_w.list, ap->ssid, signal, ui_wifi_level(ap->rssi),
                                            ap->secure, current,
                                            current ? COLOR_ACCENT : COLOR_DARK_PANEL);
        if (!row)
            break;
        char *ssid = lv_strdup(ap->ssid);
        lv_obj_add_event_cb(row, on_row_click, LV_EVENT_CLICKED, ssid);
        lv_obj_add_event_cb(row, on_row_delete, LV_EVENT_DELETE, ssid);
    }
}

static void on_scan_done(void *arg)
{
    LV_UNUSED(arg);
    s_scanning = false;
    if (s_scr) /* else the user left the screen during the scan */
        show_networks();
}

/* Scanning blocks for seconds, so it can not run on the LVGL task */
static void scan_task(void *arg)
{
    LV_UNUSED(arg);
    s_ap_count = weight_wifi_scan(s_ap, MAX_AP);
    ESP_LOGI(TAG, "scan found %u networks", (unsigned)s_ap_count);
    bsp_display_lock(portMAX_DELAY);
    lv_async_call(on_scan_done, NULL);
    bsp_display_unlock();
    vTaskDelete(NULL);
}

static void start_scan(void)
{
    if (s_w.list)
        list_message(TR(wifi_scanning));
    if (s_scanning)
        return; /* the running scan will fill the list */
    s_scanning = true;
    if (xTaskCreate(scan_task, "wifi_scan", 4096, NULL, 5, NULL) != pdPASS)
        s_scanning = false;
}

void hmi_wifi_on_rescan(lv_event_t *e)
{
    LV_UNUSED(e);
    start_scan();
}

/* --------------------------------------------------------------- IP settings */

void hmi_wifi_on_ip_settings_open(lv_event_t *e)
{
    LV_UNUSED(e);
    const weight_config_t *cfg = weight_config_get();
    ui_ta_set(s_w.ip, cfg->wifi_ip);
    ui_ta_set(s_w.gateway, cfg->wifi_gw);
    ui_ta_set(s_w.netmask, cfg->wifi_netmask);
    ui_ta_set(s_w.dns, cfg->wifi_dns);
    lv_subject_set_int(subject_hmi_ip_static, cfg->wifi_use_static ? 1 : 0);
}

void hmi_wifi_on_ip_save(lv_event_t *e)
{
    LV_UNUSED(e);
    if (lv_subject_get_int(subject_hmi_ip_static))
    {
        const char *ip = ui_ta_get(s_w.ip);
        const char *gateway = ui_ta_get(s_w.gateway);
        const char *netmask = ui_ta_get(s_w.netmask);
        if (!ip[0] || !gateway[0] || !netmask[0])
        {
            /* all but DNS are needed: keep the popup open at the first empty field */
            lv_subject_set_int(subject_hmi_popup, HMI_POPUP_IP);
            lv_subject_set_int(subject_hmi_field, !ip[0] ? 1 : !gateway[0] ? 2 : 3);
            return;
        }
        weight_wifi_set_static_ip(ip, gateway, netmask, ui_ta_get(s_w.dns));
    }
    else
    {
        weight_wifi_set_static_ip(NULL, NULL, NULL, NULL); /* back to DHCP */
    }
    lv_subject_set_int(subject_hmi_field, 0);
    refresh();
}

void hmi_wifi_on_ip_cancel(lv_event_t *e)
{
    LV_UNUSED(e);
    lv_subject_set_int(subject_hmi_field, 0); /* else the password keyboard stays open */
}

/* ---------------------------------------------------------------------- load */

static void on_screen_delete(lv_event_t *e)
{
    if (s_scr == lv_event_get_target_obj(e))
        s_scr = NULL;
}

void hmi_wifi_on_screen_load(lv_event_t *e)
{
    lv_obj_t *scr = lv_event_get_current_target_obj(e);
    s_scr = scr;
    s_w.list = ui_find(scr, "ssid_list");
    s_w.cur_ssid = ui_find(scr, "cur_ssid_lbl");
    s_w.cur_detail = ui_find(scr, "cur_detail_lbl");
    s_w.cur_btn = ui_find(scr, "cur_btn");
    s_w.cur_btn_lbl = ui_find(s_w.cur_btn, "label");
    s_w.conn_icon = ui_find(scr, "conn_status_icon");
    s_w.conn = ui_find(scr, "conn_status_lbl");
    s_w.net = ui_find(scr, "net_status_lbl");
    s_w.pwd_lbl = ui_find(scr, "pwd_lbl");
    s_w.pwd = ui_find(scr, "pwd_ta");
    s_w.ip = ui_find(scr, "ip_ta");
    s_w.gateway = ui_find(scr, "gateway_ta");
    s_w.netmask = ui_find(scr, "netmask_ta");
    s_w.dns = ui_find(scr, "dns_ta");
    lv_obj_add_event_cb(scr, on_screen_delete, LV_EVENT_DELETE, NULL);

    lv_subject_set_int(subject_hmi_popup, HMI_POPUP_NONE);
    ui_ta_placeholder(s_w.pwd, TR(wifi_no_password));
    clear_pick();
    start_scan();
    refresh();
    ui_screen_timer(scr, refresh_cb, 1000);
}
