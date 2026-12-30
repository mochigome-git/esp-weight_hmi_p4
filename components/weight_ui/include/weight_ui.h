/**
 * @file weight_ui.h
 * @brief LVGL UI subsystem.
 *
 * Starts the MIPI-DSI panel, the GT911 touch and the LVGL task, and shows the
 * screens of the LVGL editor project (lvgl_ui_project at the repo root).
 */

#pragma once

#include "esp_err.h"
#include "lvgl.h"

#ifdef __cplusplus
extern "C"
{
#endif

    /* Start the display and show the main screen. Needs weight_config_init(). */
    esp_err_t weight_ui_init(void);

    /* UI freeze guard: restarts the device if the LVGL task stops running
     * for 20 s, and logs heap usage every 60 s. Started by weight_ui_init(). */
    esp_err_t weight_ui_watchdog_start(void);
    void weight_ui_log_heap(const char *why);

#ifdef __cplusplus
}
#endif
