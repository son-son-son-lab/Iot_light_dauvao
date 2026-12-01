#ifndef WIFI_STA_H
#define WIFI_STA_H

#include "sdkconfig.h"
#include "esp_err.h"
#include "freertos/FreeRTOS.h"
#include "freertos/event_groups.h"

// WiFi configuration (cau hinh qua idf.py menuconfig -> Light IoT Configuration)
#define ESP_WIFI_SSID       CONFIG_LIGHT_WIFI_SSID
#define ESP_WIFI_PASSWORD   CONFIG_LIGHT_WIFI_PASSWORD
#define ESP_MAXIMUM_RETRY   CONFIG_LIGHT_WIFI_MAX_RETRY

#define WIFI_CONNECTED_BIT BIT0
#define WIFI_FAIL_BIT      BIT1

// Tra ve ESP_OK neu ket noi duoc WiFi, ESP_FAIL neu that bai
esp_err_t wifi_init_sta(void);

#endif 
