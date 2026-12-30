idf_component_register(
    SRCS
        "weight_ui.c"
        "weight_ui_watchdog.c"
        "screens/ui_common.c"
        "screens/screen_main.c"
        "screens/screen_models.c"
        "screens/screen_model_edit.c"
        "screens/screen_settings.c"
        "screens/screen_wifi.c"
        "screens/screen_mqtt.c"
    INCLUDE_DIRS "include"
    EMBED_FILES "${CMAKE_SOURCE_DIR}/DEVICE_ID"
    PRIV_INCLUDE_DIRS "screens"
    # The editor's export has empty "weak" copies of the event functions in screens/.
    # Without this the linker keeps those and drops the real ones.
    WHOLE_ARCHIVE
    REQUIRES
        esp_app_format               # firmware version
        esp_timer
        esp32_p4_wifi6_touch_lcd_x   # Waveshare BSP - provides bsp_display_*, lvgl, etc.
        lvgl_ui                      # screens exported from lvgl_ui_project
        weight_state
        weight_config
        weight_model_store
        weight_wifi
        weight_mqtt
        weight_audio
)
