idf_component_register(SRCS "main.c" "Switch.c" "Clock.c" "UART.c"
                    INCLUDE_DIRS "."
                    REQUIRES esp_driver_gpio esp_system esp_driver_uart)
