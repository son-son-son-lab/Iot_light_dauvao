idf_component_register(
    SRCS
        "main.c"
        "../components/wifi/wifi.c"
        "../components/I2C bus/i2c_bus.c"
        "../components/bh1750/bh1750.c"
        "../components/http/http.c"
    INCLUDE_DIRS
        "."
        "../components/wifi"
        "../components/I2C bus"
        "../components/bh1750"
        "../components/http"
    PRIV_REQUIRES
        nvs_flash
        esp_wifi
        esp_event
        esp_netif
        esp_driver_i2c
        esp_http_client
)
