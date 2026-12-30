/**
 * @file weight_ui.c
 *
 * UI subsystem - initialises the Waveshare BSP (display, touch, LVGL adapter)
 * and shows the main screen. The screens themselves are exported from the LVGL
 * editor project (lvgl_ui_project), screens/ adds the live values and actions.
 *
 * The BSP does the heavy lifting:
 *   - bsp_display_start() configures MIPI-DSI bus, JD9365 panel, GT911 touch,
 *     and starts the LVGL task with proper tearing-avoid mode.
 *   - bsp_display_lock() / unlock() are the mutex pair for all LVGL calls
 *     from outside the LVGL task itself.
 *
 * IMPORTANT: do NOT call lv_init() ourselves - the BSP's
 * esp_lv_adapter_init() does that. Calling lv_init twice can cause subtle
 * memory corruption.
 */

#include "weight_ui.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "bsp/esp32_p4_wifi6_touch_lcd_x.h"
#include "bsp/display.h"
#include "lvgl.h"
#include "ui_common.h"
#include "weight_config.h"

static const char *TAG = "ui";

esp_err_t weight_ui_init(void)
{
    ESP_LOGI(TAG, "starting BSP display...");

    /* Use bsp_display_start_with_config() so we can set rotation 90°.
     * The 10.1" panel is natively portrait (800x1280); rotating 90° gives
     * us landscape (1280x800) which matches our screen designs. */
    bsp_display_cfg_t cfg = {
        .lv_adapter_cfg = ESP_LV_ADAPTER_DEFAULT_CONFIG(),
        .rotation = ESP_LV_ADAPTER_ROTATE_270,
        .tear_avoid_mode = ESP_LV_ADAPTER_TEAR_AVOID_MODE_TRIPLE_PARTIAL,
        .touch_flags = {
            .swap_xy = 1,
            .mirror_x = 0,
            .mirror_y = 1,
        },
    };
    lv_display_t *disp = bsp_display_start_with_config(&cfg);
    if (!disp)
    {
        ESP_LOGE(TAG, "bsp_display_start_with_config failed");
        return ESP_FAIL;
    }

    /* Give the LVGL task time to fully start before we try the lock */
    vTaskDelay(pdMS_TO_TICKS(100));

    bsp_display_brightness_set(80);

    /* Only the screen that is shown exists. Buttons create the next one, and it
     * replaces the old one, so WiFi keeps enough internal RAM for its buffers. */
    if (bsp_display_lock(pdMS_TO_TICKS(1000)) != ESP_OK)
    {
        ESP_LOGE(TAG, "bsp_display_lock failed");
        return ESP_FAIL;
    }

    lvgl_ui_project_init(NULL); /* fonts and images are compiled in, no asset folder */
    ui_set_language(weight_config_get_lang());
    ui_go(hmi_main_create);

    bsp_display_unlock();

    weight_ui_watchdog_start();

    ESP_LOGI(TAG, "UI ready");
    return ESP_OK;
}
