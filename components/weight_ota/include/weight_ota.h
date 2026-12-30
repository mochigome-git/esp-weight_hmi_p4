/**
 * @file weight_ota.h
 * @brief Over-the-air firmware update (two app slots + rollback).
 *
 * Works like ota_update in esp-ecm50-core (the ESP32-S3 gateways): the HMI
 * reads <OTA_BUCKET_URL>/<OTA_DIR>/latest.json (weight_ota_config.h) and
 * installs its .bin when "version" differs from the running version. It checks
 * OTA_FIRST_CHECK_S after boot, every OTA_CHECK_INTERVAL_S, and on demand.
 *
 * Differences from the gateways, because an operator uses this device:
 *   - It does not install or restart while the machine is in RUN mode or while
 *     readings still wait for the broker. It waits until both are clear.
 *     A forced command does not wait.
 *   - A build that is not a release (version "1.0.5-3-gabc1234") is not
 *     replaced by the automatic check, only on command.
 *
 * Rollback: new firmware boots "pending verify" and is kept only after MQTT has
 * been connected for a while. If it crashes, freezes or never reaches the
 * broker, the next reset boots the previous firmware, and the automatic check
 * skips that version from then on.
 *
 * MQTT commands, on {tenant_short}/{device_id}/post:
 *   { "cmd": "ota_check" }   read the manifest now
 *   { "cmd": "ota_force" }   install the manifest's image now, even if it is the
 *                            running version or was rolled back
 *   { "cmd": "ota_update", "url": "https://.../fw.bin", "force": false }
 *                            install from this URL; the same version or another
 *                            project's image needs "force": true
 *
 * Progress goes to {tenant_short}/devices/payload with status.kind "ota_*".
 */
#pragma once

#include "esp_err.h"

#ifdef __cplusplus
extern "C"
{
#endif

    /* Register the MQTT commands. Call before weight_mqtt_init(). */
    void weight_ota_init(void);

    /* Start the update task. Call last in app_main: a new firmware that fails
     * earlier in the boot must not get confirmed. */
    esp_err_t weight_ota_start(void);

#ifdef __cplusplus
}
#endif
