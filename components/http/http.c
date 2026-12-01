#include <stdio.h>
#include "sdkconfig.h"
#include "esp_log.h"
#include "esp_err.h"
#include "esp_http_client.h"

#include "light_http.h"

static const char *TAG_HTTP = "light_http";

// Gui gia tri lux len server bang HTTP POST (JSON)
// Tra ve ESP_OK neu server phan hoi 201 Created
esp_err_t light_http_post_lux(float lux)
{
    char body[96];

    int len = snprintf(body, sizeof(body),
                       "{\"device_id\":\"%s\",\"lux\":%.2f}",
                       CONFIG_LIGHT_DEVICE_ID, lux);
    // Kiem tra do dai body, bao loi neu qua dai
    if (len < 0 || len >= (int)sizeof(body)) {
        return ESP_ERR_INVALID_SIZE;
    }

    // Cấu hình HTTP client
    esp_http_client_config_t config = {
        .url = CONFIG_LIGHT_SERVER_URL,
        .method = HTTP_METHOD_POST,
        .timeout_ms = CONFIG_LIGHT_HTTP_TIMEOUT_MS,
    };

    // Khoi tao HTTP client
    esp_http_client_handle_t client = esp_http_client_init(&config);
    if (client == NULL) {
        ESP_LOGE(TAG_HTTP, "Failed to init HTTP client");
        return ESP_FAIL;
    }

    // server.py yeu cau Content-Type chinh xac la application/json
    esp_http_client_set_header(client, "Content-Type", "application/json");
    esp_http_client_set_post_field(client, body, len);

    // Thuc hien HTTP POST
    esp_err_t err = esp_http_client_perform(client);

    if (err == ESP_OK) {
        int status = esp_http_client_get_status_code(client);
        if (status == 201) {
            ESP_LOGI(TAG_HTTP, "POST OK (201): %s", body);
        } else {
            ESP_LOGW(TAG_HTTP, "Server returned HTTP %d", status);
            err = ESP_FAIL;
        }
    } else {
        ESP_LOGE(TAG_HTTP, "POST failed: %s", esp_err_to_name(err));
    }

    // Cleanup HTTP client
    esp_http_client_cleanup(client);
    return err;
}
