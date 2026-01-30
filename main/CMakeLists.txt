idf_component_register(
    SRCS "hello_world_main.c"
    INCLUDE_DIRS "."
    REQUIRES onewire ds18x20 esp_idf_lib_helpers
)
