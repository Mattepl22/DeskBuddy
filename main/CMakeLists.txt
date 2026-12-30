idf_component_register(
        SRCS            "main.c"
                        "App/Src/display.c"
        
        INCLUDE_DIRS    "App/Inc"
        
        PRIV_REQUIRES   esp_driver_gpio
                        esp_driver_spi
)