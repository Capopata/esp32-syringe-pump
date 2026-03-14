idf_component_register(
    SRCS "main.c"
    INCLUDE_DIRS "."
    REQUIRES button motor encoder nvs_flash esp_timer system_state pid ui
)

