#include <stdio.h>
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "sht41.h"
#include "driver/i2c_master.h"
#include "oled.h"

#define SDA_PIN 8
#define SCL_PIN 9

static const char *TAG = "env_monitor";

void app_main(void){
    i2c_master_bus_config_t bus_cfg = {
        .i2c_port = -1,
        .sda_io_num = SDA_PIN,
        .scl_io_num = SCL_PIN,
        .clk_source = I2C_CLK_SRC_DEFAULT,
        .glitch_ignore_cnt = 7,
        .flags.enable_internal_pullup = true,
    };
    i2c_master_bus_handle_t bus;
    ESP_ERROR_CHECK(i2c_new_master_bus(&bus_cfg, &bus));
    
    ESP_ERROR_CHECK(sht41_init(bus));
    ESP_LOGI(TAG, "SHT41 ready");

    ESP_ERROR_CHECK(oled_init(bus));
    ESP_LOGI(TAG, "OLED ready");

    while (1) {
        float temp, rh;
        esp_err_t err = sht41_read(&temp, &rh);

        if (err == ESP_OK) {
            ESP_LOGI(TAG, "Temp: %.2f C  Humidity: %.2f %%RH", temp, rh);

            char line[20];
            oled_clear();

            snprintf(line, sizeof(line), "T: %.1f C", temp);
            oled_draw_string(0, 0, line);

            snprintf(line, sizeof(line), "H: %.1f %%", rh);
            oled_draw_string(0, 16, line);

            oled_update();
        } else {
            ESP_LOGE(TAG, "Read failed: %s", esp_err_to_name(err));
        }

        vTaskDelay(pdMS_TO_TICKS(2000));
    }
}