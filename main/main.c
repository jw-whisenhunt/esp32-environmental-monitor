#include <stdio.h>
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "sht41.h"

#define SDA_PIN 8
#define SCL_PIN 9

static const char *TAG = "env_monitor";

void app_main(void)
{
    ESP_ERROR_CHECK(sht41_init(SDA_PIN, SCL_PIN));
    ESP_LOGI(TAG, "SHT41 ready");

    while (1) {
        float temp, rh;
        esp_err_t err = sht41_read(&temp, &rh);

        if (err == ESP_OK) {
            ESP_LOGI(TAG, "Temp: %.2f C  Humidity: %.2f %%RH", temp, rh);
        } else {
            ESP_LOGE(TAG, "Read failed: %s", esp_err_to_name(err));
        }

        vTaskDelay(pdMS_TO_TICKS(2000));
    }
}