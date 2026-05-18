idf_component_register(
    SRCS "main.cpp"
    INCLUDE_DIRS "."
    REQUIRES indicator drivers/esp_logger drivers/esp_gpio drivers/freertos_rtos
)
