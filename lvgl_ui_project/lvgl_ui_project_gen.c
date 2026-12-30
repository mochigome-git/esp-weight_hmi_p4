/**
 * @file lvgl_ui_project_gen.c
 */

/*********************
 *      INCLUDES
 *********************/

#include "lvgl_ui_project.h"

#if defined(LV_USE_XML) && LV_USE_XML
#endif /* LV_USE_XML */

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 *  STATIC PROTOTYPES
 **********************/

static void check_font(lv_font_t ** font, const char * name);

/**********************
 *  STATIC VARIABLES
 **********************/

static uint32_t lvgl_ui_project_target = LVGL_UI_PROJECT_COMPILE_TARGET;

/*----------------
 * Translations
 *----------------*/

#ifndef LV_EDITOR_PREVIEW
    static const char * translation_languages[] = {"en", "de", "es", "jp", NULL};
    static const char * translation_tags[] = {"dark_theme", "buttons", "controls", "text_inputs", "selection", "main_status_idle", "main_status_idle_model", "main_status_run", "main_status_weighing", "main_status_pass", "main_status_high", "main_status_low", "main_btn_ready", "main_btn_stop", "main_btn_models", "main_btn_setup", "main_btn_dismiss", "main_select_model", "main_model_none", "main_model_empty", "main_field_model", "main_field_upper", "main_field_std", "main_field_lower", "main_alert_high", "main_alert_low", "main_pass_count", "main_btn_new_lot", "main_lot_confirm", "main_lot_confirm_btn", "main_lot_sent", "main_lot_offline", "main_lot_no_machine", "main_lot_current", "main_lot_none", "main_lot_since_fmt", "main_lot_pending", "main_lot_ok_fmt", "main_lot_failed", "main_lot_timeout", "models_title_fmt", "models_col_name", "models_col_lower", "models_col_standard", "models_col_upper", "models_empty", "models_new", "edit_title_new", "edit_title_edit", "edit_field_name", "edit_field_lower", "edit_field_std", "edit_field_upper", "edit_delete_btn", "edit_status_name_empty", "edit_status_lower", "edit_status_upper", "edit_status_all_zero", "edit_status_ready", "edit_name_title", "edit_name_placeholder", "edit_action_cancel", "edit_action_clr", "edit_action_save", "edit_cancel", "edit_save", "settings_title", "settings_back", "settings_wifi", "settings_mqtt", "settings_unit", "settings_decimal", "settings_scale", "settings_stability", "settings_audio", "settings_device", "settings_tenant", "settings_about", "settings_language", "settings_lang_en", "settings_lang_ja", "settings_dec_0", "settings_dec_1", "settings_dec_2", "settings_dec_3", "settings_stab_3", "settings_stab_5", "settings_stab_7", "settings_stab_10", "settings_mute", "settings_unmute", "settings_tenant_short", "settings_tenant_uuid", "status_connected", "status_disconnected", "status_not_configured", "status_not_set", "status_muted", "status_unmuted", "wifi_title", "wifi_scan", "wifi_scanning", "wifi_no_networks", "wifi_select_network", "wifi_password_for", "wifi_connect", "wifi_no_password", "wifi_current", "wifi_not_connected", "wifi_connecting", "wifi_disconnect", "wifi_reconnect", "wifi_disconnect_confirm", "wifi_disconnected_manual", "wifi_join_failed", "wifi_wrong_password", "wifi_ap_not_found", "wifi_join_error", "mqtt_title", "mqtt_host", "mqtt_port", "mqtt_port_tls", "mqtt_user", "mqtt_pass", "mqtt_connect", "mqtt_host_placeholder", "mqtt_user_placeholder", "mqtt_pass_placeholder", "mqtt_host_required", "mqtt_port_invalid", "mqtt_connecting", "mqtt_connect_failed", "ui_done", "ui_device_name", "ui_machine_id", "ui_static_ip", "ui_static", "ui_ip_settings", "ui_ip_address", "ui_gateway", "ui_netmask", "ui_dns", "ui_uuid_error", "sample_pass_count", "sample_lot_since", "sample_models_title", "sample_wifi_value", "sample_mqtt_value", "sample_stability_value", "sample_audio_value", "sample_alert", NULL};
    static const char * translation_texts[] = {
        "Dark theme", "Dunkles Design", "Tema oscuro", "Dark theme", /* dark_theme */
        "Buttons", "Tasten", "Botones", "Buttons", /* buttons */
        "Controls", "Steuerelemente", "Controles", "Controls", /* controls */
        "Text inputs", "Texteingaben", "Campos de texto", "Text inputs", /* text_inputs */
        "Selection", "Auswahl", "Seleccion", "Selection", /* selection */
        "IDLE", NULL, NULL, "待機", /* main_status_idle */
        "IDLE | model loaded", NULL, NULL, "待機 | モデル読込済", /* main_status_idle_model */
        "RUN", NULL, NULL, "計測中", /* main_status_run */
        "RUN | weighing...", NULL, NULL, "計測中 | 安定待ち...", /* main_status_weighing */
        "PASS | STABLE", NULL, NULL, "合格 | 安定", /* main_status_pass */
        "HIGH | OVER LIMIT", NULL, NULL, "重量超過 | 上限オーバー", /* main_status_high */
        "LOW | UNDER LIMIT", NULL, NULL, "軽量 | 下限未満", /* main_status_low */
        "READY", NULL, NULL, "開始", /* main_btn_ready */
        "STOP", NULL, NULL, "停止", /* main_btn_stop */
        "models", NULL, NULL, "モデル", /* main_btn_models */
        "setup", NULL, NULL, "設定", /* main_btn_setup */
        "dismiss", NULL, NULL, "閉じる", /* main_btn_dismiss */
        "select model", NULL, NULL, "モデルを選択", /* main_select_model */
        "(no models)", NULL, NULL, "(モデルなし)", /* main_model_none */
        "(none - pick one)", NULL, NULL, "(未選択)", /* main_model_empty */
        "model", NULL, NULL, "モデル", /* main_field_model */
        "upper", NULL, NULL, "上限", /* main_field_upper */
        "standard", NULL, NULL, "標準", /* main_field_std */
        "lower", NULL, NULL, "下限", /* main_field_lower */
        "Reading exceeds upper limit", NULL, NULL, "上限を超えています", /* main_alert_high */
        "Reading below lower limit", NULL, NULL, "下限を下回っています", /* main_alert_low */
        "PASS", NULL, NULL, "合格", /* main_pass_count */
        "NEW LOT", NULL, NULL, "新規ロット", /* main_btn_new_lot */
        "Start a new lot?", NULL, NULL, "新しいロットを開始しますか?", /* main_lot_confirm */
        "Start", NULL, NULL, "開始", /* main_lot_confirm_btn */
        "New lot requested", NULL, NULL, "新規ロットを要求しました", /* main_lot_sent */
        "Failed - MQTT not connected", NULL, NULL, "失敗 - MQTT未接続", /* main_lot_offline */
        "Machine ID not set (Settings > Device)", NULL, NULL, "マシンIDが未設定です (設定 > デバイス)", /* main_lot_no_machine */
        "current lot", NULL, NULL, "現在のロット", /* main_lot_current */
        "no active lot", NULL, NULL, "ロットなし", /* main_lot_none */
        "since %s", NULL, NULL, "%s 開始", /* main_lot_since_fmt */
        "requesting...", NULL, NULL, "要求中...", /* main_lot_pending */
        "Lot #%ld started", NULL, NULL, "ロット #%ld を開始しました", /* main_lot_ok_fmt */
        "New lot failed - try again", NULL, NULL, "ロット開始に失敗しました", /* main_lot_failed */
        "No reply - check connection", NULL, NULL, "確認できません - 接続を確認", /* main_lot_timeout */
        "Models (%u)", NULL, NULL, "モデル一覧 (%u)", /* models_title_fmt */
        "name", NULL, NULL, "名前", /* models_col_name */
        "lower", NULL, NULL, "下限", /* models_col_lower */
        "standard", NULL, NULL, "標準", /* models_col_standard */
        "upper", NULL, NULL, "上限", /* models_col_upper */
        "No models yet - tap + New model", NULL, NULL, "モデルがありません - 新規モデルを追加", /* models_empty */
        "New Model", NULL, NULL, "新規モデル", /* models_new */
        "New Model", NULL, NULL, "新規モデル", /* edit_title_new */
        "Edit Model", NULL, NULL, "モデル編集", /* edit_title_edit */
        "model name", NULL, NULL, "モデル名", /* edit_field_name */
        "lower limit", NULL, NULL, "下限値", /* edit_field_lower */
        "standard", NULL, NULL, "標準値", /* edit_field_std */
        "upper limit", NULL, NULL, "上限値", /* edit_field_upper */
        "delete model", NULL, NULL, "モデルを削除", /* edit_delete_btn */
        "name is empty", NULL, NULL, "名前を入力してください", /* edit_status_name_empty */
        "lower must be <= standard", NULL, NULL, "下限 <= 標準 にしてください", /* edit_status_lower */
        "standard must be <= upper", NULL, NULL, "標準 <= 上限 にしてください", /* edit_status_upper */
        "set lower / standard / upper", NULL, NULL, "下限・標準・上限を設定してください", /* edit_status_all_zero */
        "ready to save", NULL, NULL, "保存できます", /* edit_status_ready */
        "Model name", NULL, NULL, "モデル名", /* edit_name_title */
        "e.g. 200g sachet", NULL, NULL, "例: 200g袋", /* edit_name_placeholder */
        "cancel", NULL, NULL, "戻る", /* edit_action_cancel */
        "clr", NULL, NULL, "消去", /* edit_action_clr */
        "save", NULL, NULL, "保存", /* edit_action_save */
        "Cancel", NULL, NULL, "キャンセル", /* edit_cancel */
        "Save", NULL, NULL, "保存", /* edit_save */
        "Settings", NULL, NULL, "設定", /* settings_title */
        "back", NULL, NULL, "戻る", /* settings_back */
        "WiFi", NULL, NULL, "WiFi", /* settings_wifi */
        "MQTT broker", NULL, NULL, "MQTTブローカー", /* settings_mqtt */
        "Unit", NULL, NULL, "単位", /* settings_unit */
        "Decimal places", NULL, NULL, "小数点以下", /* settings_decimal */
        "Scale", NULL, NULL, "スケール", /* settings_scale */
        "Stability", NULL, NULL, "安定性", /* settings_stability */
        "Audio", NULL, NULL, "音量", /* settings_audio */
        "Device ID", NULL, NULL, "デバイスID", /* settings_device */
        "Tenant", NULL, NULL, "組織", /* settings_tenant */
        "About", NULL, NULL, "情報", /* settings_about */
        "Language", NULL, NULL, "言語", /* settings_language */
        "English", NULL, NULL, "英語", /* settings_lang_en */
        "Japanese", NULL, NULL, "日本語", /* settings_lang_ja */
        "0 decimals", NULL, NULL, "小数点なし", /* settings_dec_0 */
        "1 decimal", NULL, NULL, "小数点1桁", /* settings_dec_1 */
        "2 decimals", NULL, NULL, "小数点2桁", /* settings_dec_2 */
        "3 decimals", NULL, NULL, "小数点3桁", /* settings_dec_3 */
        "3 samples", NULL, NULL, "3サンプル", /* settings_stab_3 */
        "5 samples", NULL, NULL, "5サンプル", /* settings_stab_5 */
        "7 samples", NULL, NULL, "7サンプル", /* settings_stab_7 */
        "10 samples", NULL, NULL, "10サンプル", /* settings_stab_10 */
        "Mute", NULL, NULL, "消音", /* settings_mute */
        "Unmute", NULL, NULL, "消音解除", /* settings_unmute */
        "Short slug (e.g. gim)", NULL, NULL, "略称 (例: gim)", /* settings_tenant_short */
        "Tenant UUID", NULL, NULL, "組織UUID", /* settings_tenant_uuid */
        "connected", NULL, NULL, "接続済み", /* status_connected */
        "disconnected", NULL, NULL, "未接続", /* status_disconnected */
        "not configured", NULL, NULL, "未設定", /* status_not_configured */
        "(not set)", NULL, NULL, "(未設定)", /* status_not_set */
        "muted", NULL, NULL, "消音中", /* status_muted */
        "unmuted", NULL, NULL, "消音解除", /* status_unmuted */
        "WiFi Setup", NULL, NULL, "WiFi設定", /* wifi_title */
        "rescan", NULL, NULL, "再スキャン", /* wifi_scan */
        "Scanning...", NULL, NULL, "スキャン中...", /* wifi_scanning */
        "No networks found", NULL, NULL, "ネットワークが見つかりません", /* wifi_no_networks */
        "Select a network to enter password", NULL, NULL, "ネットワークを選択してください", /* wifi_select_network */
        "Password for", NULL, NULL, "パスワード", /* wifi_password_for */
        "Connect", NULL, NULL, "接続", /* wifi_connect */
        "(no password)", NULL, NULL, "(パスワードなし)", /* wifi_no_password */
        "Current network", NULL, NULL, "現在のネットワーク", /* wifi_current */
        "Not connected", NULL, NULL, "未接続", /* wifi_not_connected */
        "Connecting...", NULL, NULL, "接続中...", /* wifi_connecting */
        "Disconnect", NULL, NULL, "切断", /* wifi_disconnect */
        "Reconnect", NULL, NULL, "再接続", /* wifi_reconnect */
        "Disconnect WiFi? Readings will not be sent until you reconnect.", NULL, NULL, "WiFiを切断しますか? 再接続するまでデータは送信されません。", /* wifi_disconnect_confirm */
        "Disconnected (auto-reconnect off)", NULL, NULL, "切断中 (自動再接続オフ)", /* wifi_disconnected_manual */
        "Could not join", NULL, NULL, "接続できません", /* wifi_join_failed */
        "wrong password", NULL, NULL, "パスワードが違います", /* wifi_wrong_password */
        "network not found", NULL, NULL, "ネットワークが見つかりません", /* wifi_ap_not_found */
        "connection failed", NULL, NULL, "接続失敗", /* wifi_join_error */
        "MQTT Broker", NULL, NULL, "MQTT設定", /* mqtt_title */
        "Broker host", NULL, NULL, "ブローカーホスト", /* mqtt_host */
        "Port", NULL, NULL, "ポート", /* mqtt_port */
        "Port              TLS", NULL, NULL, "ポート              TLS", /* mqtt_port_tls */
        "Username", NULL, NULL, "ユーザー名", /* mqtt_user */
        "Password", NULL, NULL, "パスワード", /* mqtt_pass */
        "Connect", NULL, NULL, "接続", /* mqtt_connect */
        "broker.example.com", NULL, NULL, "broker.example.com", /* mqtt_host_placeholder */
        "(optional)", NULL, NULL, "(optional)", /* mqtt_user_placeholder */
        "(optional)", NULL, NULL, "(optional)", /* mqtt_pass_placeholder */
        "Host required!", NULL, NULL, "ホストを入力してください", /* mqtt_host_required */
        "1-65535", NULL, NULL, "1-65535", /* mqtt_port_invalid */
        "Connecting to MQTT broker...", NULL, NULL, "Connecting to MQTT broker...", /* mqtt_connecting */
        "Connect failed - check broker settings", NULL, NULL, "接続失敗 - 設定を確認してください", /* mqtt_connect_failed */
        "Done", NULL, NULL, "完了", /* ui_done */
        "Device name", NULL, NULL, "デバイス名", /* ui_device_name */
        "Machine ID (for NEW LOT)", NULL, NULL, "マシンID (新規ロット用)", /* ui_machine_id */
        "Static IP", NULL, NULL, "固定IP", /* ui_static_ip */
        "Static", NULL, NULL, "固定", /* ui_static */
        "IP Settings", NULL, NULL, "IP設定", /* ui_ip_settings */
        "IP Address", NULL, NULL, "IPアドレス", /* ui_ip_address */
        "Gateway", NULL, NULL, "ゲートウェイ", /* ui_gateway */
        "Netmask", NULL, NULL, "サブネットマスク", /* ui_netmask */
        "DNS (optional)", NULL, NULL, "DNS (任意)", /* ui_dns */
        "IDs must be UUIDs:", NULL, NULL, "UUIDを入力してください:", /* ui_uuid_error */
        "PASS  123", NULL, NULL, "合格  123", /* sample_pass_count */
        "since 09:36", NULL, NULL, "09:36 開始", /* sample_lot_since */
        "Models (3)", NULL, NULL, "モデル一覧 (3)", /* sample_models_title */
        "OfficeWiFi | connected", NULL, NULL, "OfficeWiFi | 接続済み", /* sample_wifi_value */
        "broker.example.com:8883 | connected", NULL, NULL, "broker.example.com:8883 | 接続済み", /* sample_mqtt_value */
        "5 samples | +-0.5g", NULL, NULL, "5サンプル | +-0.5g", /* sample_stability_value */
        "vol 70 | unmuted", NULL, NULL, "vol 70 | 消音解除", /* sample_audio_value */
        "Reading exceeds upper limit (205.0)", NULL, NULL, "上限を超えています (205.0)", /* sample_alert */
    };
#endif

/**********************
 *  GLOBAL VARIABLES
 **********************/

/*--------------------
 *  Permanent screens
 *-------------------*/

lv_obj_t * screen_components = NULL;

/*----------------
 * Fonts
 *----------------*/

lv_font_t * font_body_symbols;
extern lv_font_t font_body_symbols_data;
lv_font_t * font_body;
extern lv_font_t font_body_data;
lv_font_t * font_h5;
extern lv_font_t font_h5_data;
lv_font_t * font_h4;
extern lv_font_t font_h4_data;
lv_font_t * font_h3;
extern lv_font_t font_h3_data;
lv_font_t * font_h2;
extern lv_font_t font_h2_data;
lv_font_t * font_h1;
extern lv_font_t font_h1_data;
lv_font_t * hmi_font_14;
extern lv_font_t hmi_font_14_data;
lv_font_t * hmi_font_16;
extern lv_font_t hmi_font_16_data;
lv_font_t * hmi_font_18;
extern lv_font_t hmi_font_18_data;
lv_font_t * hmi_font_28;
extern lv_font_t hmi_font_28_data;
lv_font_t * hmi_font_32;
extern lv_font_t hmi_font_32_data;
lv_font_t * hmi_font_weight;
extern lv_font_t hmi_font_weight_data;

/*----------------
 * Images
 *----------------*/

/* Targets: any */
const void * icon_arrow_down = NULL;
extern const void * icon_arrow_down_data;
const void * icon_arrow_left = NULL;
extern const void * icon_arrow_left_data;
const void * icon_arrow_right = NULL;
extern const void * icon_arrow_right_data;
const void * icon_arrow_up = NULL;
extern const void * icon_arrow_up_data;
const void * icon_battery = NULL;
extern const void * icon_battery_data;
const void * icon_battery_full = NULL;
extern const void * icon_battery_full_data;
const void * icon_bell = NULL;
extern const void * icon_bell_data;
const void * icon_bluetooth = NULL;
extern const void * icon_bluetooth_data;
const void * icon_calendar = NULL;
extern const void * icon_calendar_data;
const void * icon_camera = NULL;
extern const void * icon_camera_data;
const void * icon_check = NULL;
extern const void * icon_check_data;
const void * icon_chevron_down = NULL;
extern const void * icon_chevron_down_data;
const void * icon_chevron_left = NULL;
extern const void * icon_chevron_left_data;
const void * icon_chevron_right = NULL;
extern const void * icon_chevron_right_data;
const void * icon_chevron_up = NULL;
extern const void * icon_chevron_up_data;
const void * icon_clock = NULL;
extern const void * icon_clock_data;
const void * icon_close = NULL;
extern const void * icon_close_data;
const void * icon_download = NULL;
extern const void * icon_download_data;
const void * icon_edit = NULL;
extern const void * icon_edit_data;
const void * icon_heart = NULL;
extern const void * icon_heart_data;
const void * icon_home = NULL;
extern const void * icon_home_data;
const void * icon_info = NULL;
extern const void * icon_info_data;
const void * icon_lock = NULL;
extern const void * icon_lock_data;
const void * icon_mail = NULL;
extern const void * icon_mail_data;
const void * icon_menu = NULL;
extern const void * icon_menu_data;
const void * icon_minus = NULL;
extern const void * icon_minus_data;
const void * icon_moon = NULL;
extern const void * icon_moon_data;
const void * icon_pause = NULL;
extern const void * icon_pause_data;
const void * icon_play = NULL;
extern const void * icon_play_data;
const void * icon_plus = NULL;
extern const void * icon_plus_data;
const void * icon_power = NULL;
extern const void * icon_power_data;
const void * icon_refresh = NULL;
extern const void * icon_refresh_data;
const void * icon_search = NULL;
extern const void * icon_search_data;
const void * icon_settings = NULL;
extern const void * icon_settings_data;
const void * icon_signal = NULL;
extern const void * icon_signal_data;
const void * icon_star = NULL;
extern const void * icon_star_data;
const void * icon_sun = NULL;
extern const void * icon_sun_data;
const void * icon_trash = NULL;
extern const void * icon_trash_data;
const void * icon_unlock = NULL;
extern const void * icon_unlock_data;
const void * icon_upload = NULL;
extern const void * icon_upload_data;
const void * icon_user = NULL;
extern const void * icon_user_data;
const void * icon_volume = NULL;
extern const void * icon_volume_data;
const void * icon_wifi = NULL;
extern const void * icon_wifi_data;
const void * icon_wifi_high = NULL;
extern const void * icon_wifi_high_data;
const void * icon_wifi_low = NULL;
extern const void * icon_wifi_low_data;
const void * icon_wifi_zero = NULL;
extern const void * icon_wifi_zero_data;
const void * icon_backspace = NULL;
extern const void * icon_backspace_data;

/*----------------
 * Global styles
 *----------------*/

lv_style_t style_screen_light;
lv_style_t style_screen_dark;
lv_style_t style_panel_light;
lv_style_t style_panel_dark;
lv_style_t style_text_accent;
lv_style_t style_text_muted;
lv_style_t style_scrollbar;
lv_style_t hmi_style_screen;
lv_style_t hmi_style_card;
lv_style_t hmi_style_area;
lv_style_t hmi_style_clear;
lv_style_t hmi_style_caption;
lv_style_t hmi_style_key;
lv_style_t hmi_style_key_control;
lv_style_t hmi_style_key_pressed;
lv_style_t hmi_style_input_active;
lv_style_t hmi_style_cursor_off;

/*----------------
 * Subjects
 *----------------*/

lv_subject_t * subject_theme_dark;
lv_subject_t * subject_brightness;
lv_subject_t * subject_show_keyboard;
lv_subject_t * subject_hmi_popup;
lv_subject_t * subject_hmi_field;
lv_subject_t * subject_hmi_layout;
lv_subject_t * subject_hmi_katakana;
lv_subject_t * subject_hmi_unit;
lv_subject_t * subject_hmi_decimal;
lv_subject_t * subject_hmi_stability;
lv_subject_t * subject_hmi_volume;
lv_subject_t * subject_hmi_muted;
lv_subject_t * subject_hmi_wifi_level;
lv_subject_t * subject_hmi_model;
lv_subject_t * subject_hmi_tls;
lv_subject_t * subject_hmi_ip_static;

/**********************
 *      MACROS
 **********************/

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

void lvgl_ui_project_init_gen(const char * asset_path)
{

    /*----------------
     * Fonts
     *----------------*/

    /* Targets: any */

    #if LVGL_UI_PROJECT_CHECK_COMPILE_TARGET(LVGL_UI_PROJECT_TARGET_ALL)
    if (lvgl_ui_project_check_target(LVGL_UI_PROJECT_TARGET_ALL)) {
        if (!font_body_symbols) {
            /* font_body_symbols */
            /* get font 'font_body_symbols' from a C array */
            font_body_symbols = &font_body_symbols_data;

        }
        if (!font_body) {
            /* font_body */
            /* get font 'font_body' from a C array */
            font_body = &font_body_data;

        }
        if (!font_h5) {
            /* font_h5 */
            /* get font 'font_h5' from a C array */
            font_h5 = &font_h5_data;

        }
        if (!font_h4) {
            /* font_h4 */
            /* get font 'font_h4' from a C array */
            font_h4 = &font_h4_data;

        }
        if (!font_h3) {
            /* font_h3 */
            /* get font 'font_h3' from a C array */
            font_h3 = &font_h3_data;

        }
        if (!font_h2) {
            /* font_h2 */
            /* get font 'font_h2' from a C array */
            font_h2 = &font_h2_data;

        }
        if (!font_h1) {
            /* font_h1 */
            /* get font 'font_h1' from a C array */
            font_h1 = &font_h1_data;

        }
        if (!hmi_font_14) {
            /* hmi_font_14 */
            /* get font 'hmi_font_14' from a C array */
            hmi_font_14 = &hmi_font_14_data;

        }
        if (!hmi_font_16) {
            /* hmi_font_16 */
            /* get font 'hmi_font_16' from a C array */
            hmi_font_16 = &hmi_font_16_data;

        }
        if (!hmi_font_18) {
            /* hmi_font_18 */
            /* get font 'hmi_font_18' from a C array */
            hmi_font_18 = &hmi_font_18_data;

        }
        if (!hmi_font_28) {
            /* hmi_font_28 */
            /* get font 'hmi_font_28' from a C array */
            hmi_font_28 = &hmi_font_28_data;

        }
        if (!hmi_font_32) {
            /* hmi_font_32 */
            /* get font 'hmi_font_32' from a C array */
            hmi_font_32 = &hmi_font_32_data;

        }
        if (!hmi_font_weight) {
            /* hmi_font_weight */
            /* get font 'hmi_font_weight' from a C array */
            hmi_font_weight = &hmi_font_weight_data;

        }
    }
    #endif

    /*----------------
     * Images
     *----------------*/

    /* Targets: any */
    #if LVGL_UI_PROJECT_CHECK_COMPILE_TARGET(LVGL_UI_PROJECT_TARGET_ALL)
    if (lvgl_ui_project_check_target(LVGL_UI_PROJECT_TARGET_ALL)) {
        /* icon_arrow_down */
        if (!icon_arrow_down) {
            icon_arrow_down = &icon_arrow_down_data;
        }
        /* icon_arrow_left */
        if (!icon_arrow_left) {
            icon_arrow_left = &icon_arrow_left_data;
        }
        /* icon_arrow_right */
        if (!icon_arrow_right) {
            icon_arrow_right = &icon_arrow_right_data;
        }
        /* icon_arrow_up */
        if (!icon_arrow_up) {
            icon_arrow_up = &icon_arrow_up_data;
        }
        /* icon_battery */
        if (!icon_battery) {
            icon_battery = &icon_battery_data;
        }
        /* icon_battery_full */
        if (!icon_battery_full) {
            icon_battery_full = &icon_battery_full_data;
        }
        /* icon_bell */
        if (!icon_bell) {
            icon_bell = &icon_bell_data;
        }
        /* icon_bluetooth */
        if (!icon_bluetooth) {
            icon_bluetooth = &icon_bluetooth_data;
        }
        /* icon_calendar */
        if (!icon_calendar) {
            icon_calendar = &icon_calendar_data;
        }
        /* icon_camera */
        if (!icon_camera) {
            icon_camera = &icon_camera_data;
        }
        /* icon_check */
        if (!icon_check) {
            icon_check = &icon_check_data;
        }
        /* icon_chevron_down */
        if (!icon_chevron_down) {
            icon_chevron_down = &icon_chevron_down_data;
        }
        /* icon_chevron_left */
        if (!icon_chevron_left) {
            icon_chevron_left = &icon_chevron_left_data;
        }
        /* icon_chevron_right */
        if (!icon_chevron_right) {
            icon_chevron_right = &icon_chevron_right_data;
        }
        /* icon_chevron_up */
        if (!icon_chevron_up) {
            icon_chevron_up = &icon_chevron_up_data;
        }
        /* icon_clock */
        if (!icon_clock) {
            icon_clock = &icon_clock_data;
        }
        /* icon_close */
        if (!icon_close) {
            icon_close = &icon_close_data;
        }
        /* icon_download */
        if (!icon_download) {
            icon_download = &icon_download_data;
        }
        /* icon_edit */
        if (!icon_edit) {
            icon_edit = &icon_edit_data;
        }
        /* icon_heart */
        if (!icon_heart) {
            icon_heart = &icon_heart_data;
        }
        /* icon_home */
        if (!icon_home) {
            icon_home = &icon_home_data;
        }
        /* icon_info */
        if (!icon_info) {
            icon_info = &icon_info_data;
        }
        /* icon_lock */
        if (!icon_lock) {
            icon_lock = &icon_lock_data;
        }
        /* icon_mail */
        if (!icon_mail) {
            icon_mail = &icon_mail_data;
        }
        /* icon_menu */
        if (!icon_menu) {
            icon_menu = &icon_menu_data;
        }
        /* icon_minus */
        if (!icon_minus) {
            icon_minus = &icon_minus_data;
        }
        /* icon_moon */
        if (!icon_moon) {
            icon_moon = &icon_moon_data;
        }
        /* icon_pause */
        if (!icon_pause) {
            icon_pause = &icon_pause_data;
        }
        /* icon_play */
        if (!icon_play) {
            icon_play = &icon_play_data;
        }
        /* icon_plus */
        if (!icon_plus) {
            icon_plus = &icon_plus_data;
        }
        /* icon_power */
        if (!icon_power) {
            icon_power = &icon_power_data;
        }
        /* icon_refresh */
        if (!icon_refresh) {
            icon_refresh = &icon_refresh_data;
        }
        /* icon_search */
        if (!icon_search) {
            icon_search = &icon_search_data;
        }
        /* icon_settings */
        if (!icon_settings) {
            icon_settings = &icon_settings_data;
        }
        /* icon_signal */
        if (!icon_signal) {
            icon_signal = &icon_signal_data;
        }
        /* icon_star */
        if (!icon_star) {
            icon_star = &icon_star_data;
        }
        /* icon_sun */
        if (!icon_sun) {
            icon_sun = &icon_sun_data;
        }
        /* icon_trash */
        if (!icon_trash) {
            icon_trash = &icon_trash_data;
        }
        /* icon_unlock */
        if (!icon_unlock) {
            icon_unlock = &icon_unlock_data;
        }
        /* icon_upload */
        if (!icon_upload) {
            icon_upload = &icon_upload_data;
        }
        /* icon_user */
        if (!icon_user) {
            icon_user = &icon_user_data;
        }
        /* icon_volume */
        if (!icon_volume) {
            icon_volume = &icon_volume_data;
        }
        /* icon_wifi */
        if (!icon_wifi) {
            icon_wifi = &icon_wifi_data;
        }
        /* icon_wifi_high */
        if (!icon_wifi_high) {
            icon_wifi_high = &icon_wifi_high_data;
        }
        /* icon_wifi_low */
        if (!icon_wifi_low) {
            icon_wifi_low = &icon_wifi_low_data;
        }
        /* icon_wifi_zero */
        if (!icon_wifi_zero) {
            icon_wifi_zero = &icon_wifi_zero_data;
        }
        /* icon_backspace */
        if (!icon_backspace) {
            icon_backspace = &icon_backspace_data;
        }
    }
    #endif

    /*----------------
     * Global styles
     *----------------*/

    static bool style_inited = false;

    if (!style_inited) {
        /*Init all styles*/
        lv_style_init(&style_screen_light);
        lv_style_init(&style_screen_dark);
        lv_style_init(&style_panel_light);
        lv_style_init(&style_panel_dark);
        lv_style_init(&style_text_accent);
        lv_style_init(&style_text_muted);
        lv_style_init(&style_scrollbar);
        lv_style_init(&hmi_style_screen);
        lv_style_init(&hmi_style_card);
        lv_style_init(&hmi_style_area);
        lv_style_init(&hmi_style_clear);
        lv_style_init(&hmi_style_caption);
        lv_style_init(&hmi_style_key);
        lv_style_init(&hmi_style_key_control);
        lv_style_init(&hmi_style_key_pressed);
        lv_style_init(&hmi_style_input_active);
        lv_style_init(&hmi_style_cursor_off);

        lv_style_set_bg_color(&style_screen_light, COLOR_LIGHT_BG);
        lv_style_set_bg_opa(&style_screen_light, (255 * 100 / 100));
        lv_style_set_text_color(&style_screen_light, COLOR_LIGHT_TEXT);
        lv_style_set_text_font(&style_screen_light, font_body);
        lv_style_set_bg_color(&style_screen_dark, COLOR_DARK_BG);
        lv_style_set_bg_opa(&style_screen_dark, (255 * 100 / 100));
        lv_style_set_text_color(&style_screen_dark, COLOR_DARK_TEXT);
        lv_style_set_text_font(&style_screen_dark, font_body);
        lv_style_set_bg_color(&style_panel_light, COLOR_LIGHT_PANEL);
        lv_style_set_bg_opa(&style_panel_light, (255 * 100 / 100));
        lv_style_set_border_color(&style_panel_light, COLOR_LIGHT_TEXT);
        lv_style_set_border_opa(&style_panel_light, (255 * 20 / 100));
        lv_style_set_border_width(&style_panel_light, BORDER_WIDTH);
        lv_style_set_text_color(&style_panel_light, COLOR_LIGHT_TEXT);
        lv_style_set_pad_all(&style_panel_light, SPACE_MD);
        lv_style_set_radius(&style_panel_light, RADIUS_DEFAULT);
        lv_style_set_bg_color(&style_panel_dark, COLOR_DARK_PANEL);
        lv_style_set_bg_opa(&style_panel_dark, (255 * 100 / 100));
        lv_style_set_border_color(&style_panel_dark, COLOR_DARK_TEXT);
        lv_style_set_border_opa(&style_panel_dark, (255 * 20 / 100));
        lv_style_set_border_width(&style_panel_dark, BORDER_WIDTH);
        lv_style_set_text_color(&style_panel_dark, COLOR_DARK_TEXT);
        lv_style_set_pad_all(&style_panel_dark, SPACE_MD);
        lv_style_set_radius(&style_panel_dark, RADIUS_DEFAULT);
        lv_style_set_text_color(&style_text_accent, COLOR_ACCENT);
        lv_style_set_text_opa(&style_text_muted, (255 * 60 / 100));
        lv_style_set_width(&style_scrollbar, SPACE_SM);
        lv_style_set_radius(&style_scrollbar, SPACE_SM);
        lv_style_set_bg_color(&style_scrollbar, COLOR_TRACK);
        lv_style_set_bg_opa(&style_scrollbar, (255 * 80 / 100));
        lv_style_set_pad_all(&style_scrollbar, SPACE_SM);
        lv_style_set_bg_color(&hmi_style_screen, COLOR_DARK_BG);
        lv_style_set_bg_opa(&hmi_style_screen, (255 * 100 / 100));
        lv_style_set_text_color(&hmi_style_screen, COLOR_DARK_TEXT);
        lv_style_set_text_font(&hmi_style_screen, hmi_font_14);
        lv_style_set_pad_all(&hmi_style_screen, 0);
        lv_style_set_bg_color(&hmi_style_card, COLOR_DARK_PANEL);
        lv_style_set_bg_opa(&hmi_style_card, (255 * 100 / 100));
        lv_style_set_border_width(&hmi_style_card, 0);
        lv_style_set_radius(&hmi_style_card, RADIUS_DEFAULT);
        lv_style_set_bg_color(&hmi_style_area, COLOR_DARK_BG);
        lv_style_set_bg_opa(&hmi_style_area, (255 * 100 / 100));
        lv_style_set_border_width(&hmi_style_area, 0);
        lv_style_set_radius(&hmi_style_area, 0);
        lv_style_set_pad_all(&hmi_style_area, HMI_PAD);
        lv_style_set_bg_opa(&hmi_style_clear, 0);
        lv_style_set_border_width(&hmi_style_clear, 0);
        lv_style_set_radius(&hmi_style_clear, 0);
        lv_style_set_pad_all(&hmi_style_clear, 0);
        lv_style_set_text_color(&hmi_style_caption, HMI_COLOR_TEXT_MUTED);
        lv_style_set_text_font(&hmi_style_caption, hmi_font_14);
        lv_style_set_bg_color(&hmi_style_key, COLOR_DARK_BG);
        lv_style_set_bg_opa(&hmi_style_key, (255 * 100 / 100));
        lv_style_set_text_color(&hmi_style_key, COLOR_DARK_TEXT);
        lv_style_set_radius(&hmi_style_key, RADIUS_DEFAULT);
        lv_style_set_border_width(&hmi_style_key, 0);
        lv_style_set_shadow_width(&hmi_style_key, 0);
        lv_style_set_bg_color(&hmi_style_key_control, COLOR_DARK_KEY);
        lv_style_set_recolor(&hmi_style_key_pressed, COLOR_TRACK);
        lv_style_set_recolor_opa(&hmi_style_key_pressed, (255 * 40 / 100));
        lv_style_set_border_color(&hmi_style_input_active, COLOR_ACCENT);
        lv_style_set_border_opa(&hmi_style_input_active, (255 * 100 / 100));
        lv_style_set_border_width(&hmi_style_input_active, 2);
        lv_style_set_border_opa(&hmi_style_cursor_off, 0);

        style_inited = true;
    }

    /*----------------
     * Subjects
     *----------------*/
    subject_theme_dark = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(subject_theme_dark, 0);
    lv_subject_set_max_value_int(subject_theme_dark, 1);
    lv_subject_set_int(subject_theme_dark, 1);
    subject_brightness = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(subject_brightness, 0);
    lv_subject_set_max_value_int(subject_brightness, 100);
    lv_subject_set_int(subject_brightness, 60);
    subject_show_keyboard = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_int(subject_show_keyboard, 0);
    subject_hmi_popup = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_int(subject_hmi_popup, 0);
    subject_hmi_field = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_int(subject_hmi_field, 0);
    subject_hmi_layout = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(subject_hmi_layout, 0);
    lv_subject_set_max_value_int(subject_hmi_layout, 2);
    lv_subject_set_int(subject_hmi_layout, 0);
    subject_hmi_katakana = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(subject_hmi_katakana, 0);
    lv_subject_set_max_value_int(subject_hmi_katakana, 1);
    lv_subject_set_int(subject_hmi_katakana, 0);
    subject_hmi_unit = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_int(subject_hmi_unit, 0);
    subject_hmi_decimal = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(subject_hmi_decimal, 0);
    lv_subject_set_max_value_int(subject_hmi_decimal, 3);
    lv_subject_set_int(subject_hmi_decimal, 1);
    subject_hmi_stability = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_int(subject_hmi_stability, 1);
    subject_hmi_volume = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(subject_hmi_volume, 0);
    lv_subject_set_max_value_int(subject_hmi_volume, 100);
    lv_subject_set_int(subject_hmi_volume, 70);
    subject_hmi_muted = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(subject_hmi_muted, 0);
    lv_subject_set_max_value_int(subject_hmi_muted, 1);
    lv_subject_set_int(subject_hmi_muted, 0);
    subject_hmi_wifi_level = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(subject_hmi_wifi_level, 0);
    lv_subject_set_max_value_int(subject_hmi_wifi_level, 3);
    lv_subject_set_int(subject_hmi_wifi_level, 3);
    subject_hmi_model = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(subject_hmi_model, 0);
    lv_subject_set_int(subject_hmi_model, 0);
    subject_hmi_tls = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(subject_hmi_tls, 0);
    lv_subject_set_max_value_int(subject_hmi_tls, 1);
    lv_subject_set_int(subject_hmi_tls, 1);
    subject_hmi_ip_static = lv_subject_create(LV_SUBJECT_TYPE_INT);
    lv_subject_set_min_value_int(subject_hmi_ip_static, 0);
    lv_subject_set_max_value_int(subject_hmi_ip_static, 1);
    lv_subject_set_int(subject_hmi_ip_static, 0);

    /*----------------
     * Translations
     *----------------*/

    #ifndef LV_EDITOR_PREVIEW
        lv_translation_add_static(translation_languages, translation_tags, translation_texts);
        lv_translation_set_language(translation_languages[0]);
    #endif

#if defined(LV_USE_XML) && LV_USE_XML
    /* Register widgets */

    /* Check all fonts / default if needed. This prevents fonts that are used in one target but
       defined in another from causing assertion failures during rendering of the Preview. */
    check_font(&font_body_symbols, "font_body_symbols");
    check_font(&font_body, "font_body");
    check_font(&font_h5, "font_h5");
    check_font(&font_h4, "font_h4");
    check_font(&font_h3, "font_h3");
    check_font(&font_h2, "font_h2");
    check_font(&font_h1, "font_h1");
    check_font(&hmi_font_14, "hmi_font_14");
    check_font(&hmi_font_16, "hmi_font_16");
    check_font(&hmi_font_18, "hmi_font_18");
    check_font(&hmi_font_28, "hmi_font_28");
    check_font(&hmi_font_32, "hmi_font_32");
    check_font(&hmi_font_weight, "hmi_font_weight");

    /* Register fonts */
    lv_xml_register_font(NULL, "font_body_symbols", font_body_symbols);
    lv_xml_register_font(NULL, "font_body", font_body);
    lv_xml_register_font(NULL, "font_h5", font_h5);
    lv_xml_register_font(NULL, "font_h4", font_h4);
    lv_xml_register_font(NULL, "font_h3", font_h3);
    lv_xml_register_font(NULL, "font_h2", font_h2);
    lv_xml_register_font(NULL, "font_h1", font_h1);
    lv_xml_register_font(NULL, "hmi_font_14", hmi_font_14);
    lv_xml_register_font(NULL, "hmi_font_16", hmi_font_16);
    lv_xml_register_font(NULL, "hmi_font_18", hmi_font_18);
    lv_xml_register_font(NULL, "hmi_font_28", hmi_font_28);
    lv_xml_register_font(NULL, "hmi_font_32", hmi_font_32);
    lv_xml_register_font(NULL, "hmi_font_weight", hmi_font_weight);

    /* Register subjects */
    lv_xml_register_subject(NULL, "subject_theme_dark", subject_theme_dark);
    lv_xml_register_subject(NULL, "subject_brightness", subject_brightness);
    lv_xml_register_subject(NULL, "subject_show_keyboard", subject_show_keyboard);
    lv_xml_register_subject(NULL, "subject_hmi_popup", subject_hmi_popup);
    lv_xml_register_subject(NULL, "subject_hmi_field", subject_hmi_field);
    lv_xml_register_subject(NULL, "subject_hmi_layout", subject_hmi_layout);
    lv_xml_register_subject(NULL, "subject_hmi_katakana", subject_hmi_katakana);
    lv_xml_register_subject(NULL, "subject_hmi_unit", subject_hmi_unit);
    lv_xml_register_subject(NULL, "subject_hmi_decimal", subject_hmi_decimal);
    lv_xml_register_subject(NULL, "subject_hmi_stability", subject_hmi_stability);
    lv_xml_register_subject(NULL, "subject_hmi_volume", subject_hmi_volume);
    lv_xml_register_subject(NULL, "subject_hmi_muted", subject_hmi_muted);
    lv_xml_register_subject(NULL, "subject_hmi_wifi_level", subject_hmi_wifi_level);
    lv_xml_register_subject(NULL, "subject_hmi_model", subject_hmi_model);
    lv_xml_register_subject(NULL, "subject_hmi_tls", subject_hmi_tls);
    lv_xml_register_subject(NULL, "subject_hmi_ip_static", subject_hmi_ip_static);

    /* Register callbacks */
    lv_xml_register_event_cb(NULL, "hmi_keyboard_on_event", hmi_keyboard_on_event);
    lv_xml_register_event_cb(NULL, "hmi_settings_on_volume_changed", hmi_settings_on_volume_changed);
    lv_xml_register_event_cb(NULL, "hmi_settings_on_volume_released", hmi_settings_on_volume_released);
    lv_xml_register_event_cb(NULL, "hmi_settings_on_mute", hmi_settings_on_mute);
    lv_xml_register_event_cb(NULL, "hmi_settings_on_unmute", hmi_settings_on_unmute);
    lv_xml_register_event_cb(NULL, "hmi_settings_on_audio_done", hmi_settings_on_audio_done);
    lv_xml_register_event_cb(NULL, "hmi_settings_on_decimal_option", hmi_settings_on_decimal_option);
    lv_xml_register_event_cb(NULL, "hmi_settings_on_device_cancel", hmi_settings_on_device_cancel);
    lv_xml_register_event_cb(NULL, "hmi_settings_on_device_save", hmi_settings_on_device_save);
    lv_xml_register_event_cb(NULL, "hmi_wifi_on_disconnect_confirm", hmi_wifi_on_disconnect_confirm);
    lv_xml_register_event_cb(NULL, "hmi_wifi_on_ip_mode", hmi_wifi_on_ip_mode);
    lv_xml_register_event_cb(NULL, "hmi_wifi_on_ip_cancel", hmi_wifi_on_ip_cancel);
    lv_xml_register_event_cb(NULL, "hmi_wifi_on_ip_save", hmi_wifi_on_ip_save);
    lv_xml_register_event_cb(NULL, "hmi_kana_on_key", hmi_kana_on_key);
    lv_xml_register_event_cb(NULL, "hmi_romaji_on_key", hmi_romaji_on_key);
    lv_xml_register_event_cb(NULL, "hmi_main_on_lot_confirm", hmi_main_on_lot_confirm);
    lv_xml_register_event_cb(NULL, "hmi_model_edit_on_name_cancel", hmi_model_edit_on_name_cancel);
    lv_xml_register_event_cb(NULL, "hmi_model_edit_on_name_save", hmi_model_edit_on_name_save);
    lv_xml_register_event_cb(NULL, "hmi_settings_on_stability_option", hmi_settings_on_stability_option);
    lv_xml_register_event_cb(NULL, "hmi_settings_on_tenant_cancel", hmi_settings_on_tenant_cancel);
    lv_xml_register_event_cb(NULL, "hmi_settings_on_tenant_save", hmi_settings_on_tenant_save);
    lv_xml_register_event_cb(NULL, "hmi_settings_on_unit_option", hmi_settings_on_unit_option);
    lv_xml_register_event_cb(NULL, "hmi_main_on_model_picked", hmi_main_on_model_picked);
    lv_xml_register_event_cb(NULL, "hmi_main_on_runstop_btn", hmi_main_on_runstop_btn);
    lv_xml_register_event_cb(NULL, "hmi_main_on_newlot_btn", hmi_main_on_newlot_btn);
    lv_xml_register_event_cb(NULL, "hmi_main_on_alert_dismiss", hmi_main_on_alert_dismiss);
    lv_xml_register_event_cb(NULL, "hmi_main_on_screen_load", hmi_main_on_screen_load);
    lv_xml_register_event_cb(NULL, "hmi_model_edit_on_field_click", hmi_model_edit_on_field_click);
    lv_xml_register_event_cb(NULL, "hmi_model_edit_on_delete", hmi_model_edit_on_delete);
    lv_xml_register_event_cb(NULL, "hmi_model_edit_on_numpad_btn", hmi_model_edit_on_numpad_btn);
    lv_xml_register_event_cb(NULL, "hmi_model_edit_on_screen_load", hmi_model_edit_on_screen_load);
    lv_xml_register_event_cb(NULL, "hmi_models_on_new", hmi_models_on_new);
    lv_xml_register_event_cb(NULL, "hmi_models_on_row_click", hmi_models_on_row_click);
    lv_xml_register_event_cb(NULL, "hmi_models_on_screen_load", hmi_models_on_screen_load);
    lv_xml_register_event_cb(NULL, "hmi_mqtt_on_connect", hmi_mqtt_on_connect);
    lv_xml_register_event_cb(NULL, "hmi_mqtt_on_port_value_changed", hmi_mqtt_on_port_value_changed);
    lv_xml_register_event_cb(NULL, "hmi_mqtt_on_tls_changed", hmi_mqtt_on_tls_changed);
    lv_xml_register_event_cb(NULL, "hmi_mqtt_on_screen_load", hmi_mqtt_on_screen_load);
    lv_xml_register_event_cb(NULL, "hmi_settings_on_unit_card", hmi_settings_on_unit_card);
    lv_xml_register_event_cb(NULL, "hmi_settings_on_decimal_card", hmi_settings_on_decimal_card);
    lv_xml_register_event_cb(NULL, "hmi_settings_on_stability_card", hmi_settings_on_stability_card);
    lv_xml_register_event_cb(NULL, "hmi_settings_on_audio_card", hmi_settings_on_audio_card);
    lv_xml_register_event_cb(NULL, "hmi_settings_on_device_card", hmi_settings_on_device_card);
    lv_xml_register_event_cb(NULL, "hmi_settings_on_tenant_card", hmi_settings_on_tenant_card);
    lv_xml_register_event_cb(NULL, "hmi_settings_on_lang_en", hmi_settings_on_lang_en);
    lv_xml_register_event_cb(NULL, "hmi_settings_on_lang_ja", hmi_settings_on_lang_ja);
    lv_xml_register_event_cb(NULL, "hmi_settings_on_screen_load", hmi_settings_on_screen_load);
    lv_xml_register_event_cb(NULL, "hmi_settings_on_screen_unload", hmi_settings_on_screen_unload);
    lv_xml_register_event_cb(NULL, "hmi_wifi_on_rescan", hmi_wifi_on_rescan);
    lv_xml_register_event_cb(NULL, "hmi_wifi_on_ssid_picked", hmi_wifi_on_ssid_picked);
    lv_xml_register_event_cb(NULL, "hmi_wifi_on_ip_settings_open", hmi_wifi_on_ip_settings_open);
    lv_xml_register_event_cb(NULL, "hmi_wifi_on_cur_btn", hmi_wifi_on_cur_btn);
    lv_xml_register_event_cb(NULL, "hmi_wifi_on_connect", hmi_wifi_on_connect);
    lv_xml_register_event_cb(NULL, "hmi_wifi_on_screen_load", hmi_wifi_on_screen_load);
    lv_xml_register_event_cb(NULL, "hmi_wifi_on_screen_unload", hmi_wifi_on_screen_unload);

    /* Register easing callbacks */

    /* Register images */
    lv_xml_register_image(NULL, "icon_arrow_down", icon_arrow_down);
    lv_xml_register_image(NULL, "icon_arrow_left", icon_arrow_left);
    lv_xml_register_image(NULL, "icon_arrow_right", icon_arrow_right);
    lv_xml_register_image(NULL, "icon_arrow_up", icon_arrow_up);
    lv_xml_register_image(NULL, "icon_battery", icon_battery);
    lv_xml_register_image(NULL, "icon_battery_full", icon_battery_full);
    lv_xml_register_image(NULL, "icon_bell", icon_bell);
    lv_xml_register_image(NULL, "icon_bluetooth", icon_bluetooth);
    lv_xml_register_image(NULL, "icon_calendar", icon_calendar);
    lv_xml_register_image(NULL, "icon_camera", icon_camera);
    lv_xml_register_image(NULL, "icon_check", icon_check);
    lv_xml_register_image(NULL, "icon_chevron_down", icon_chevron_down);
    lv_xml_register_image(NULL, "icon_chevron_left", icon_chevron_left);
    lv_xml_register_image(NULL, "icon_chevron_right", icon_chevron_right);
    lv_xml_register_image(NULL, "icon_chevron_up", icon_chevron_up);
    lv_xml_register_image(NULL, "icon_clock", icon_clock);
    lv_xml_register_image(NULL, "icon_close", icon_close);
    lv_xml_register_image(NULL, "icon_download", icon_download);
    lv_xml_register_image(NULL, "icon_edit", icon_edit);
    lv_xml_register_image(NULL, "icon_heart", icon_heart);
    lv_xml_register_image(NULL, "icon_home", icon_home);
    lv_xml_register_image(NULL, "icon_info", icon_info);
    lv_xml_register_image(NULL, "icon_lock", icon_lock);
    lv_xml_register_image(NULL, "icon_mail", icon_mail);
    lv_xml_register_image(NULL, "icon_menu", icon_menu);
    lv_xml_register_image(NULL, "icon_minus", icon_minus);
    lv_xml_register_image(NULL, "icon_moon", icon_moon);
    lv_xml_register_image(NULL, "icon_pause", icon_pause);
    lv_xml_register_image(NULL, "icon_play", icon_play);
    lv_xml_register_image(NULL, "icon_plus", icon_plus);
    lv_xml_register_image(NULL, "icon_power", icon_power);
    lv_xml_register_image(NULL, "icon_refresh", icon_refresh);
    lv_xml_register_image(NULL, "icon_search", icon_search);
    lv_xml_register_image(NULL, "icon_settings", icon_settings);
    lv_xml_register_image(NULL, "icon_signal", icon_signal);
    lv_xml_register_image(NULL, "icon_star", icon_star);
    lv_xml_register_image(NULL, "icon_sun", icon_sun);
    lv_xml_register_image(NULL, "icon_trash", icon_trash);
    lv_xml_register_image(NULL, "icon_unlock", icon_unlock);
    lv_xml_register_image(NULL, "icon_upload", icon_upload);
    lv_xml_register_image(NULL, "icon_user", icon_user);
    lv_xml_register_image(NULL, "icon_volume", icon_volume);
    lv_xml_register_image(NULL, "icon_wifi", icon_wifi);
    lv_xml_register_image(NULL, "icon_wifi_high", icon_wifi_high);
    lv_xml_register_image(NULL, "icon_wifi_low", icon_wifi_low);
    lv_xml_register_image(NULL, "icon_wifi_zero", icon_wifi_zero);
    lv_xml_register_image(NULL, "icon_backspace", icon_backspace);
#endif

#if !defined(LV_USE_XML) || LV_USE_XML == 0
    /*--------------------
     *  Permanent screens
     *-------------------*/
    /* If XML is enabled it's assumed that the permanent screens are created
     * manually from XML using lv_xml_create() */
    /* Create all the permanent screens first so that they can reference each other */
    screen_components = lv_obj_create(NULL);

    screen_components_create();
#endif
}

void lvgl_ui_project_set_target(uint32_t target)
{
    lvgl_ui_project_target = target;
}

uint32_t lvgl_ui_project_get_target(void)
{
    return lvgl_ui_project_target;
}

bool lvgl_ui_project_check_target(uint32_t target)
{
    return (lvgl_ui_project_target & target) ? true : false;
}

/* Callbacks */
#if defined(LV_EDITOR_PREVIEW)
void __attribute__((weak)) hmi_keyboard_on_event(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG("hmi_keyboard_on_event was called\n");
}
void __attribute__((weak)) hmi_settings_on_volume_changed(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG("hmi_settings_on_volume_changed was called\n");
}
void __attribute__((weak)) hmi_settings_on_volume_released(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG("hmi_settings_on_volume_released was called\n");
}
void __attribute__((weak)) hmi_settings_on_mute(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG("hmi_settings_on_mute was called\n");
}
void __attribute__((weak)) hmi_settings_on_unmute(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG("hmi_settings_on_unmute was called\n");
}
void __attribute__((weak)) hmi_settings_on_audio_done(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG("hmi_settings_on_audio_done was called\n");
}
void __attribute__((weak)) hmi_settings_on_decimal_option(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG("hmi_settings_on_decimal_option was called\n");
}
void __attribute__((weak)) hmi_settings_on_device_cancel(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG("hmi_settings_on_device_cancel was called\n");
}
void __attribute__((weak)) hmi_settings_on_device_save(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG("hmi_settings_on_device_save was called\n");
}
void __attribute__((weak)) hmi_wifi_on_disconnect_confirm(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG("hmi_wifi_on_disconnect_confirm was called\n");
}
void __attribute__((weak)) hmi_wifi_on_ip_mode(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG("hmi_wifi_on_ip_mode was called\n");
}
void __attribute__((weak)) hmi_wifi_on_ip_cancel(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG("hmi_wifi_on_ip_cancel was called\n");
}
void __attribute__((weak)) hmi_wifi_on_ip_save(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG("hmi_wifi_on_ip_save was called\n");
}
void __attribute__((weak)) hmi_kana_on_key(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG("hmi_kana_on_key was called\n");
}
void __attribute__((weak)) hmi_romaji_on_key(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG("hmi_romaji_on_key was called\n");
}
void __attribute__((weak)) hmi_main_on_lot_confirm(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG("hmi_main_on_lot_confirm was called\n");
}
void __attribute__((weak)) hmi_model_edit_on_name_cancel(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG("hmi_model_edit_on_name_cancel was called\n");
}
void __attribute__((weak)) hmi_model_edit_on_name_save(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG("hmi_model_edit_on_name_save was called\n");
}
void __attribute__((weak)) hmi_settings_on_stability_option(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG("hmi_settings_on_stability_option was called\n");
}
void __attribute__((weak)) hmi_settings_on_tenant_cancel(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG("hmi_settings_on_tenant_cancel was called\n");
}
void __attribute__((weak)) hmi_settings_on_tenant_save(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG("hmi_settings_on_tenant_save was called\n");
}
void __attribute__((weak)) hmi_settings_on_unit_option(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG("hmi_settings_on_unit_option was called\n");
}
void __attribute__((weak)) hmi_main_on_model_picked(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG("hmi_main_on_model_picked was called\n");
}
void __attribute__((weak)) hmi_main_on_runstop_btn(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG("hmi_main_on_runstop_btn was called\n");
}
void __attribute__((weak)) hmi_main_on_newlot_btn(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG("hmi_main_on_newlot_btn was called\n");
}
void __attribute__((weak)) hmi_main_on_alert_dismiss(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG("hmi_main_on_alert_dismiss was called\n");
}
void __attribute__((weak)) hmi_main_on_screen_load(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG("hmi_main_on_screen_load was called\n");
}
void __attribute__((weak)) hmi_model_edit_on_field_click(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG("hmi_model_edit_on_field_click was called\n");
}
void __attribute__((weak)) hmi_model_edit_on_delete(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG("hmi_model_edit_on_delete was called\n");
}
void __attribute__((weak)) hmi_model_edit_on_numpad_btn(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG("hmi_model_edit_on_numpad_btn was called\n");
}
void __attribute__((weak)) hmi_model_edit_on_screen_load(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG("hmi_model_edit_on_screen_load was called\n");
}
void __attribute__((weak)) hmi_models_on_new(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG("hmi_models_on_new was called\n");
}
void __attribute__((weak)) hmi_models_on_row_click(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG("hmi_models_on_row_click was called\n");
}
void __attribute__((weak)) hmi_models_on_screen_load(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG("hmi_models_on_screen_load was called\n");
}
void __attribute__((weak)) hmi_mqtt_on_connect(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG("hmi_mqtt_on_connect was called\n");
}
void __attribute__((weak)) hmi_mqtt_on_port_value_changed(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG("hmi_mqtt_on_port_value_changed was called\n");
}
void __attribute__((weak)) hmi_mqtt_on_tls_changed(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG("hmi_mqtt_on_tls_changed was called\n");
}
void __attribute__((weak)) hmi_mqtt_on_screen_load(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG("hmi_mqtt_on_screen_load was called\n");
}
void __attribute__((weak)) hmi_settings_on_unit_card(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG("hmi_settings_on_unit_card was called\n");
}
void __attribute__((weak)) hmi_settings_on_decimal_card(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG("hmi_settings_on_decimal_card was called\n");
}
void __attribute__((weak)) hmi_settings_on_stability_card(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG("hmi_settings_on_stability_card was called\n");
}
void __attribute__((weak)) hmi_settings_on_audio_card(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG("hmi_settings_on_audio_card was called\n");
}
void __attribute__((weak)) hmi_settings_on_device_card(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG("hmi_settings_on_device_card was called\n");
}
void __attribute__((weak)) hmi_settings_on_tenant_card(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG("hmi_settings_on_tenant_card was called\n");
}
void __attribute__((weak)) hmi_settings_on_lang_en(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG("hmi_settings_on_lang_en was called\n");
}
void __attribute__((weak)) hmi_settings_on_lang_ja(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG("hmi_settings_on_lang_ja was called\n");
}
void __attribute__((weak)) hmi_settings_on_screen_load(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG("hmi_settings_on_screen_load was called\n");
}
void __attribute__((weak)) hmi_settings_on_screen_unload(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG("hmi_settings_on_screen_unload was called\n");
}
void __attribute__((weak)) hmi_wifi_on_rescan(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG("hmi_wifi_on_rescan was called\n");
}
void __attribute__((weak)) hmi_wifi_on_ssid_picked(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG("hmi_wifi_on_ssid_picked was called\n");
}
void __attribute__((weak)) hmi_wifi_on_ip_settings_open(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG("hmi_wifi_on_ip_settings_open was called\n");
}
void __attribute__((weak)) hmi_wifi_on_cur_btn(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG("hmi_wifi_on_cur_btn was called\n");
}
void __attribute__((weak)) hmi_wifi_on_connect(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG("hmi_wifi_on_connect was called\n");
}
void __attribute__((weak)) hmi_wifi_on_screen_load(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG("hmi_wifi_on_screen_load was called\n");
}
void __attribute__((weak)) hmi_wifi_on_screen_unload(lv_event_t * e)
{
    LV_UNUSED(e);
    LV_LOG("hmi_wifi_on_screen_unload was called\n");
}
#endif

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void check_font(lv_font_t ** font, const char * name)
{
    if (!(*font)) {
        *font = (lv_font_t *)LV_FONT_DEFAULT;
        LV_LOG_WARN("font `%s` was not set. Using `LV_FONT_DEFAULT` instead", name);
    }
}