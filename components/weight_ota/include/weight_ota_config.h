/**
 * @file weight_ota_config.h
 * @brief Where the HMI looks for new firmware. tools/ota_release.py reads
 *        OTA_BUCKET_URL and OTA_DIR from this file too.
 *
 * Same bucket as the ESP32-S3 gateways, one folder per firmware:
 *     <OTA_BUCKET_URL>/<OTA_DIR>/latest.json
 *     { "version": "1.0.5", "url": "<OTA_BUCKET_URL>/<OTA_DIR>/<OTA_DIR>-1.0.5.bin" }
 */
#pragma once

/* No trailing slash. "" = no manifest checks (ota_update with a URL still works). */
#define OTA_BUCKET_URL "https://pixelsofts-esp-firmware.s3.ap-southeast-1.amazonaws.com"
#define OTA_DIR "weight_hmi_p4"

#define OTA_FIRST_CHECK_S 120           /* after boot */
#define OTA_CHECK_INTERVAL_S (6 * 3600) /* then every 6 h */
