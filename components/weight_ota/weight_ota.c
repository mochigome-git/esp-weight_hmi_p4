/**
 * @file weight_ota.c
 *
 * Port of esp-ecm50-core/components/ecm50_core/src/ota_update.c.
 *
 * The command handler runs in the MQTT task and only sets flags. All network
 * and flash work happens in the "ota" task.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "esp_system.h"
#include "esp_timer.h"
#include "esp_heap_caps.h"
#include "esp_ota_ops.h"
#include "esp_app_desc.h"
#include "esp_http_client.h"
#include "esp_https_ota.h"
#include "esp_crt_bundle.h"
#include "cJSON.h"

#include "weight_ota.h"
#include "weight_ota_config.h"
#include "weight_mqtt.h"
#include "weight_state.h"

static const char *TAG = "ota";

#define OTA_URL_MAX 512
#define OTA_VERSION_MAX 32 /* size of esp_app_desc_t.version */
#define MANIFEST_MAX 1024
#define HTTP_TIMEOUT_MS 15000
#define PROGRESS_STEP_PCT 25
/* MQTT must stay up this long before a new image is kept. Longer than the
 * 20 s UI freeze limit in weight_ui_watchdog.c, so a frozen UI rolls back. */
#define CONFIRM_AFTER_S 30

#define OTA_ENABLED (OTA_BUCKET_URL[0] != '\0')
static const char MANIFEST_URL[] = OTA_BUCKET_URL "/" OTA_DIR "/latest.json";

static TaskHandle_t s_task;
static portMUX_TYPE s_lock = portMUX_INITIALIZER_UNLOCKED;

/* Requests from the MQTT task, guarded by s_lock */
static bool s_check_pending;
static bool s_force_pending;
static bool s_url_pending;
static bool s_url_force;
static char s_url[OTA_URL_MAX];

/* Version the bootloader rolled back from. Never reinstalled by a normal
 * check, so a bad release can't boot-loop. */
static char s_bad_version[OTA_VERSION_MAX];

/* An update was found while the machine was busy: check again when it's free */
static bool s_wait_free;

static const char *running_version(void)
{
    return esp_app_get_description()->version;
}

/* "1.0.5" yes, "1.0.5-3-gabc1234" (built from commits after the tag) no */
static bool is_release_version(const char *v)
{
    unsigned a, b, c;
    char rest;
    return sscanf(v, "%u.%u.%u%c", &a, &b, &c, &rest) == 3;
}

static void publish(const char *kind, const char *version, const char *detail, int pct)
{
    if (weight_mqtt_publish_ota_status(kind, version, detail, pct) != ESP_OK)
        ESP_LOGW(TAG, "status publish failed (%s)", kind);
}

/* Why a restart would hurt right now, or NULL when it wouldn't */
static const char *busy_reason(void)
{
    weight_state_snapshot_t snap;
    weight_state_get_snapshot(&snap);
    if (snap.mode == WEIGHT_MODE_RUN)
        return "waiting: machine is running";
    if (weight_mqtt_pending_readings() > 0) /* RAM only, a restart loses them */
        return "waiting: unsent readings";
    return NULL;
}

static bool force_requested(void)
{
    portENTER_CRITICAL(&s_lock);
    bool f = s_force_pending || (s_url_pending && s_url_force);
    portEXIT_CRITICAL(&s_lock);
    return f;
}

/* ============================================================================
 * Manifest
 * ========================================================================== */
static esp_err_t fetch_manifest(char *version, size_t version_len, char *url, size_t url_len)
{
    esp_http_client_config_t cfg = {
        .url = MANIFEST_URL,
        .timeout_ms = HTTP_TIMEOUT_MS,
        .crt_bundle_attach = esp_crt_bundle_attach,
    };
    esp_http_client_handle_t client = esp_http_client_init(&cfg);
    if (!client)
        return ESP_FAIL;

    esp_err_t err = esp_http_client_open(client, 0);
    if (err != ESP_OK)
    {
        ESP_LOGW(TAG, "manifest: connect failed (%s)", esp_err_to_name(err));
        esp_http_client_cleanup(client);
        return err;
    }

    esp_http_client_fetch_headers(client);
    int code = esp_http_client_get_status_code(client);

    char *body = calloc(1, MANIFEST_MAX + 1);
    int total = 0;
    while (body && total < MANIFEST_MAX)
    {
        int n = esp_http_client_read(client, body + total, MANIFEST_MAX - total);
        if (n <= 0)
            break;
        total += n;
    }
    esp_http_client_close(client);
    esp_http_client_cleanup(client);

    if (!body)
        return ESP_ERR_NO_MEM;
    if (code != 200)
    {
        /* S3 answers 403 until the first release is published */
        ESP_LOGW(TAG, "manifest: HTTP %d", code);
        free(body);
        return ESP_FAIL;
    }

    cJSON *root = cJSON_ParseWithLength(body, total);
    free(body);

    err = ESP_ERR_INVALID_RESPONSE;
    const cJSON *v = cJSON_GetObjectItemCaseSensitive(root, "version");
    const cJSON *u = cJSON_GetObjectItemCaseSensitive(root, "url");
    if (cJSON_IsString(v) && v->valuestring[0] && strlen(v->valuestring) < version_len &&
        cJSON_IsString(u) && u->valuestring[0] && strlen(u->valuestring) < url_len)
    {
        strlcpy(version, v->valuestring, version_len);
        strlcpy(url, u->valuestring, url_len);
        err = ESP_OK;
    }
    else
    {
        ESP_LOGW(TAG, "manifest: not JSON with string fields \"version\" and \"url\"");
    }
    cJSON_Delete(root);
    return err;
}

/* ============================================================================
 * Download + install
 * ========================================================================== */
static void publish_open_error(const char *what, const char *version, esp_err_t err)
{
    /* The heap numbers tell a TLS out-of-memory from a dropped connection */
    char detail[112];
    snprintf(detail, sizeof(detail), "%s: %s, heap %u, largest %u", what, esp_err_to_name(err),
             (unsigned)esp_get_free_heap_size(),
             (unsigned)heap_caps_get_largest_free_block(MALLOC_CAP_8BIT));
    ESP_LOGE(TAG, "%s", detail);
    publish("ota_failed", version, detail, -1);
}

/* Streams the image into the inactive slot, makes it the boot slot and
 * restarts. Returns only when nothing was installed. */
static void install_from(const char *url, const char *expected_version, bool force)
{
    ESP_LOGW(TAG, "downloading %s", url);
    publish("ota_start", expected_version, NULL, -1);

    esp_http_client_config_t http_cfg = {
        .url = url,
        .timeout_ms = HTTP_TIMEOUT_MS,
        .crt_bundle_attach = esp_crt_bundle_attach,
        .keep_alive_enable = true,
        .buffer_size = 4096,
        .buffer_size_tx = 2048, /* presigned URLs are long */
    };
    esp_https_ota_config_t ota_cfg = {
        .http_config = &http_cfg,
    };

    esp_https_ota_handle_t h = NULL;
    esp_err_t err = esp_https_ota_begin(&ota_cfg, &h);
    if (err != ESP_OK)
    {
        publish_open_error("begin failed", expected_version, err);
        return;
    }

    esp_app_desc_t img;
    err = esp_https_ota_get_img_desc(h, &img);
    if (err != ESP_OK)
    {
        publish_open_error("bad image header", expected_version, err);
        esp_https_ota_abort(h);
        return;
    }
    ESP_LOGW(TAG, "image: project=%s version=%s", img.project_name, img.version);

    const esp_app_desc_t *running = esp_app_get_description();
    if (!force && strncmp(img.project_name, running->project_name, sizeof(img.project_name)) != 0)
    {
        ESP_LOGE(TAG, "image is for project '%s', this is '%s'", img.project_name,
                 running->project_name);
        publish("ota_failed", img.version, "wrong project", -1);
        esp_https_ota_abort(h);
        return;
    }
    if (!force && strncmp(img.version, running->version, sizeof(img.version)) == 0)
    {
        /* Installing would loop forever if the manifest names another version */
        ESP_LOGW(TAG, "image version %s is already running - skipped", img.version);
        publish("ota_skipped", img.version, "same version as running", -1);
        esp_https_ota_abort(h);
        return;
    }

    int last_pct = -PROGRESS_STEP_PCT;
    while ((err = esp_https_ota_perform(h)) == ESP_ERR_HTTPS_OTA_IN_PROGRESS)
    {
        int size = esp_https_ota_get_image_size(h);
        int read = esp_https_ota_get_image_len_read(h);
        if (size <= 0)
            continue;
        int pct = (int)((int64_t)read * 100 / size);
        if (pct >= last_pct + PROGRESS_STEP_PCT)
        {
            last_pct = pct - pct % PROGRESS_STEP_PCT;
            ESP_LOGI(TAG, "%d%% (%d / %d bytes)", pct, read, size);
            publish("ota_progress", img.version, NULL, last_pct);
        }
    }

    if (err != ESP_OK || !esp_https_ota_is_complete_data_received(h))
    {
        ESP_LOGE(TAG, "download failed: %s", esp_err_to_name(err));
        publish("ota_failed", img.version,
                err != ESP_OK ? esp_err_to_name(err) : "incomplete download", -1);
        esp_https_ota_abort(h);
        return;
    }

    err = esp_https_ota_finish(h); /* validates the image, sets the boot slot */
    if (err != ESP_OK)
    {
        ESP_LOGE(TAG, "finish failed: %s", esp_err_to_name(err));
        publish("ota_failed", img.version,
                err == ESP_ERR_OTA_VALIDATE_FAILED ? "image corrupted" : esp_err_to_name(err), -1);
        return;
    }

    /* The operator may have pressed READY during the download */
    const char *busy = force ? NULL : busy_reason();
    if (busy)
    {
        ESP_LOGW(TAG, "installed %s, restart is %s", img.version, busy);
        publish("ota_progress", img.version, busy, 100);
        while (busy_reason() && !force_requested())
            vTaskDelay(pdMS_TO_TICKS(1000));
    }

    ESP_LOGW(TAG, "installed %s - restarting", img.version);
    publish("ota_rebooting", img.version, NULL, 100);
    vTaskDelay(pdMS_TO_TICKS(2000)); /* let the status go out */
    esp_restart();
}

/* force: install whatever the manifest points at, right now.
 * on_demand: someone asked, so answer also when there is nothing to do. */
static void check_manifest(bool force, bool on_demand)
{
    s_wait_free = false;
    if (!OTA_ENABLED)
    {
        publish("ota_failed", NULL, "OTA_BUCKET_URL not set", -1);
        return;
    }

    char version[OTA_VERSION_MAX];
    char *url = malloc(OTA_URL_MAX);
    if (!url)
        return;

    const char *busy = NULL;
    if (fetch_manifest(version, sizeof(version), url, OTA_URL_MAX) != ESP_OK)
    {
        if (on_demand)
            publish("ota_failed", NULL, "manifest unreadable", -1);
    }
    else if (force)
    {
        ESP_LOGW(TAG, "forced update to %s (running %s)", version, running_version());
        install_from(url, version, true);
    }
    else if (strcmp(version, running_version()) == 0)
    {
        ESP_LOGI(TAG, "up to date (%s)", version);
        if (on_demand)
            publish("ota_skipped", version, "already up to date", -1);
    }
    else if (s_bad_version[0] && strcmp(version, s_bad_version) == 0)
    {
        ESP_LOGW(TAG, "manifest offers %s, which was rolled back - skipped", version);
        if (on_demand)
            publish("ota_skipped", version, "rolled back before, use ota_force", -1);
    }
    else if ((busy = busy_reason()) != NULL)
    {
        ESP_LOGW(TAG, "%s available, %s", version, busy);
        publish("ota_skipped", version, busy, -1);
        s_wait_free = true;
    }
    else
    {
        install_from(url, version, false);
    }
    free(url);
}

/* ota_update command. Keeps the request when the machine is busy. */
static void install_from_command(void)
{
    static bool announced;

    char *url = malloc(OTA_URL_MAX);
    if (!url)
        return;

    portENTER_CRITICAL(&s_lock);
    bool force = s_url_force;
    portEXIT_CRITICAL(&s_lock);

    const char *busy = force ? NULL : busy_reason();
    if (busy)
    {
        if (!announced)
            publish("ota_skipped", NULL, busy, -1);
        announced = true;
        free(url);
        return;
    }
    announced = false;

    portENTER_CRITICAL(&s_lock);
    memcpy(url, s_url, OTA_URL_MAX);
    force = s_url_force;
    s_url_pending = false;
    portEXIT_CRITICAL(&s_lock);

    install_from(url, NULL, force);
    free(url);
}

/* ============================================================================
 * Task
 * ========================================================================== */
static void confirm_running_image(void)
{
    /* Without MQTT an image stays unconfirmed and the next reset goes back to
     * the previous one. Restart the count if the connection drops. */
    for (int up = 0; up < CONFIRM_AFTER_S;)
    {
        vTaskDelay(pdMS_TO_TICKS(1000));
        up = weight_mqtt_is_connected() ? up + 1 : 0;
    }

    const esp_partition_t *running = esp_ota_get_running_partition();
    esp_ota_img_states_t state;
    if (esp_ota_get_state_partition(running, &state) == ESP_OK &&
        state == ESP_OTA_IMG_PENDING_VERIFY &&
        esp_ota_mark_app_valid_cancel_rollback() == ESP_OK)
    {
        ESP_LOGW(TAG, "firmware %s confirmed (rollback cancelled)", running_version());
        publish("ota_ok", running_version(), NULL, -1);
    }

    const esp_partition_t *bad = esp_ota_get_last_invalid_partition();
    esp_app_desc_t desc;
    if (bad && esp_ota_get_partition_description(bad, &desc) == ESP_OK)
    {
        strlcpy(s_bad_version, desc.version, sizeof(s_bad_version));
        ESP_LOGW(TAG, "previous update %s was rolled back", s_bad_version);
        publish("ota_rolled_back", s_bad_version, NULL, -1);
    }

    ESP_LOGI(TAG, "running %s from %s, manifest %s", running_version(), running->label,
             OTA_ENABLED ? MANIFEST_URL : "(OTA_BUCKET_URL not set)");
}

static void ota_task(void *arg)
{
    confirm_running_image();

    bool automatic = OTA_ENABLED && is_release_version(running_version());
    if (!automatic)
        ESP_LOGW(TAG, "%s is not a release - no automatic updates", running_version());
    int64_t next_check_us = OTA_FIRST_CHECK_S * 1000000LL; /* since boot */

    for (;;)
    {
        portENTER_CRITICAL(&s_lock);
        bool check = s_check_pending;
        bool force = s_force_pending;
        bool by_url = s_url_pending;
        s_check_pending = false;
        s_force_pending = false;
        portEXIT_CRITICAL(&s_lock);

        bool on_demand = check || force;
        if (automatic && esp_timer_get_time() >= next_check_us)
        {
            next_check_us = esp_timer_get_time() + OTA_CHECK_INTERVAL_S * 1000000LL;
            check = true;
        }
        if (s_wait_free && !busy_reason())
            check = true;

        if (check || force)
            check_manifest(force, on_demand);
        if (by_url)
            install_from_command();

        /* Woken early by a command, otherwise once a minute */
        ulTaskNotifyTake(pdTRUE, pdMS_TO_TICKS(60 * 1000));
    }
}

/* ============================================================================
 * MQTT commands (MQTT task: must not block)
 * ========================================================================== */
static bool on_command(const cJSON *root)
{
    const cJSON *cmd = cJSON_GetObjectItemCaseSensitive(root, "cmd");
    if (!cJSON_IsString(cmd))
        return false;

    if (strcmp(cmd->valuestring, "ota_check") == 0)
    {
        portENTER_CRITICAL(&s_lock);
        s_check_pending = true;
        portEXIT_CRITICAL(&s_lock);
    }
    else if (strcmp(cmd->valuestring, "ota_force") == 0)
    {
        portENTER_CRITICAL(&s_lock);
        s_force_pending = true;
        portEXIT_CRITICAL(&s_lock);
    }
    else if (strcmp(cmd->valuestring, "ota_update") == 0)
    {
        const cJSON *u = cJSON_GetObjectItemCaseSensitive(root, "url");
        if (!cJSON_IsString(u) || strncmp(u->valuestring, "https://", 8) != 0 ||
            strlen(u->valuestring) >= OTA_URL_MAX)
        {
            ESP_LOGW(TAG, "ota_update needs an https:// \"url\" under %d chars", OTA_URL_MAX);
            return false;
        }
        bool force = cJSON_IsTrue(cJSON_GetObjectItemCaseSensitive(root, "force"));
        portENTER_CRITICAL(&s_lock);
        strlcpy(s_url, u->valuestring, sizeof(s_url));
        s_url_force = force;
        s_url_pending = true;
        portEXIT_CRITICAL(&s_lock);
    }
    else
    {
        return false;
    }

    ESP_LOGW(TAG, "command %s queued", cmd->valuestring);
    if (s_task)
        xTaskNotifyGive(s_task);
    return true;
}

void weight_ota_init(void)
{
    weight_mqtt_set_ota_dir(OTA_DIR);
    weight_mqtt_set_command_handler(on_command);
}

esp_err_t weight_ota_start(void)
{
    if (s_task)
        return ESP_OK;
    return xTaskCreate(ota_task, "ota", 8192, NULL, 4, &s_task) == pdPASS ? ESP_OK : ESP_ERR_NO_MEM;
}
