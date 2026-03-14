idf_component_register(
    SRCS "ui.c"
    INCLUDE_DIRS "."
    REQUIRES driver freertos system_state button ssd1306
)