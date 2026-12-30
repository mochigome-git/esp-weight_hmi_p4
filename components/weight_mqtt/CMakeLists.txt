idf_component_register(
    SRCS "weight_mqtt.c"
    INCLUDE_DIRS "include"
    REQUIRES weight_state weight_config weight_model_store
    PRIV_REQUIRES esp_app_format nvs_flash
    EMBED_TXTFILES "../../certs/emqxsl-ca.crt"
)
