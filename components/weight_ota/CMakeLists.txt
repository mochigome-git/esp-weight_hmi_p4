idf_component_register(
    SRCS "weight_ota.c"
    INCLUDE_DIRS "include"
    REQUIRES esp_common
    PRIV_REQUIRES
        app_update
        esp_app_format
        esp_http_client
        esp_https_ota
        esp_timer
        mbedtls                 # CA bundle for the S3 certificate
        weight_mqtt
        weight_state
)
