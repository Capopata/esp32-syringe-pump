idf_component_register(
    SRCS "system_state.c"
    INCLUDE_DIRS "."
    REQUIRES driver freertos button
)
