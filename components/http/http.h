#ifndef LIGHT_HTTP_H
#define LIGHT_HTTP_H
#include "esp_err.h"

// Gui gia tri lux len server bang HTTP POST (JSON).
// Tra ve ESP_OK neu server phan hoi 201 Created.
esp_err_t light_http_post_lux(float lux);

#endif 
