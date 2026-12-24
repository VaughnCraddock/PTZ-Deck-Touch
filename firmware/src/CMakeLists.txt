idf_component_register(SRCS "main.c"
                       INCLUDE_DIRS "."
                       REQUIRES usb esp_driver_uart esp_system
                                esp_eth esp_netif esp_event lwip ip101
                                esp_lcd esp_driver_gpio esp_driver_spi
                                esp_timer esp_adc nvs_flash
                                esp_http_server esp_driver_ledc)
