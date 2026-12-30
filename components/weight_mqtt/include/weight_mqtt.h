/**
 * @file weight_mqtt.h
 * @brief EMQX MQTT client with TLS + basic auth.
 *
 * Topics use the short tenant slug (weight_config tenant_short) to keep them
 * compact on the broker, while the JSON payload still carries the full
 * tenant_id UUID for database joins. device_id is the configured device id,
 * falling back to the MAC-derived one.
 *
 *   PUB  {tenant_short}/devices/payload          reading JSON (QoS1) + heartbeat (30 s)
 *   PUB  {tenant_short}/{device_id}/status       LWT + retained status
 *   PUB  {tenant_short}/{device_id}/sync/req     request full model resync
 *   PUB  {tenant_short}/{device_id}/lot/new      new-lot request
 *   PUB  {tenant_short}/{device_id}/lot/get      ask current lot (on connect)
 *   SUB  {tenant_short}/{device_id}/lot/ack      goweight-bridge answer to new/get
 *   PUB  {tenant_short}/models/push              HMI model edits / deletes
 *   SUB  {tenant_short}/models/sync/#            upsert/delete events from Go svc
 *   SUB  {tenant_short}/{device_id}/post         dashboard commands {"cmd":..,"cmd_id":..}
 *   PUB  {tenant_short}/{device_id}/ack          {"cmd_id":..,"ok":true,"fw":..}
 *
 * Readings share {tenant_short}/devices/payload with the heartbeat because
 * that is the only topic the EMQX rule bridges to Kafka (gcl_devices_payload)
 * for gokafka-raw. device_id travels in the JSON body.
 *
 * Reading JSON shape:
 *   {
 *     "device_id": "...", "tenant_id": "...",
 *     "timestamp": "2026-06-05T14:32:18Z",
 *     "ts_valid": false, "uptime_ms": 12345,      <- only before SNTP sync
 *     "readings": {"value": 1234.5, "unit": "g", "status": "pass",
 *                  "model_id": "...", "model_name": "200g sachet"},
 *     "limits": {"lower": 1150.0, "standard": 1200.0, "upper": 1250.0}
 *   }
 *
 * All publish functions are non-blocking and safe to call from any task
 * (LVGL, evaluator, esp_timer). Readings that cannot be sent right now are
 * buffered in PSRAM and flushed on the next connect.
 */

#pragma once

#include <stdint.h>
#include <stdbool.h>
#include <time.h>
#include "esp_err.h"
#include "weight_state.h"
#include "weight_model_store.h"

struct cJSON; /* forward decl - avoids pulling cJSON into every includer */

#ifdef __cplusplus
extern "C"
{
#endif

    esp_err_t weight_mqtt_init(void);

    /* Build and start the MQTT client - only succeeds when a broker host is
     * configured. Safe to call repeatedly (no-op once started). */
    esp_err_t weight_mqtt_start_if_ready(void);

    /* Queue a stable weight reading (buffered offline if not connected).
     * Returns ESP_OK if queued for sending now, ESP_ERR_INVALID_STATE if it
     * was buffered for later. */
    esp_err_t weight_mqtt_publish_reading(float value, weight_status_t status, time_t ts);

    /* Push current model + run-mode status as retained message. Called
     * automatically on connect and whenever mode / active model changes. */
    esp_err_t weight_mqtt_publish_status(void);

    /* Request full re-sync of models (also sent automatically on connect). */
    esp_err_t weight_mqtt_request_sync(void);

    /* Tear down and rebuild the client (new device id / broker settings).
     * Blocks up to ~10 s - call from a worker task, not the LVGL task. */
    esp_err_t weight_mqtt_restart(void);

    bool weight_mqtt_is_connected(void);

    esp_err_t weight_mqtt_publish_heartbeat(void);

    esp_err_t weight_mqtt_publish_model_push(const weight_model_t *m);

    esp_err_t weight_mqtt_publish_model_delete(const char *id);

    /* Returns ESP_ERR_NOT_FOUND if machine_id unset, ESP_ERR_INVALID_STATE if offline. */
    esp_err_t weight_mqtt_publish_new_lot(void);

    /* Ask goweight-bridge for the machine's current lot (answer updates
     * weight_state lot fields). Done automatically on every connect; call
     * this after the machine id changes. */
    esp_err_t weight_mqtt_request_lot(void);

    /* ---- Dashboard commands + OTA (used by weight_ota) ---- */

    /* Handles a parsed command object from {tenant_short}/{device_id}/post.
     * Returns true if it was accepted. Runs in the MQTT task: must not block.
     * Set before weight_mqtt_init(). */
    typedef bool (*weight_mqtt_command_cb_t)(const struct cJSON *root);
    void weight_mqtt_set_command_handler(weight_mqtt_command_cb_t cb);

    /* Bucket folder sent as "ota_dir" in the heartbeat; the dashboard finds
     * latest.json from it. The string is not copied. */
    void weight_mqtt_set_ota_dir(const char *dir);

    /* Publish a payload with status.kind = kind ("ota_*"). version and detail
     * may be NULL; progress_pct < 0 leaves it out. */
    esp_err_t weight_mqtt_publish_ota_status(const char *kind, const char *version,
                                             const char *detail, int progress_pct);

    /* Readings buffered in RAM until the broker is back */
    size_t weight_mqtt_pending_readings(void);

#ifdef __cplusplus
}
#endif
