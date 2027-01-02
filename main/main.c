#include <stdio.h>
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "driver/i2c_master.h"
#include "sht41.h"
#include "oled.h"
#include "alerts.h"

#define SDA_PIN 8
#define SCL_PIN 9

static const char *TAG = "env_monitor";

// One reading, passed from the sensor task to the display task
typedef struct {
    float temp;
    float rh;
    esp_err_t err;
} reading_t;

static QueueHandle_t reading_queue;

// Producer: reads the sensor every 2 seconds and sends the result to the queue
static void sensor_task(void *arg) {
    while (1) {
        reading_t r;
        r.err = sht41_read(&r.temp, &r.rh);
        xQueueSend(reading_queue, &r, portMAX_DELAY);
        vTaskDelay(pdMS_TO_TICKS(2000));
    }
}

// Consumer: waits for each reading, then updates the OLED and alerts
static void display_task(void *arg) {
    while (1) {
        reading_t r;
        xQueueReceive(reading_queue, &r, portMAX_DELAY);

        if (r.err == ESP_OK) {
            ESP_LOGI(TAG, "Temp: %.2f C  Humidity: %.2f %%RH", r.temp, r.rh);

            char line[20];
            oled_clear();

            snprintf(line, sizeof(line), "T: %.1f C", r.temp);
            oled_draw_string(0, 0, line);

            snprintf(line, sizeof(line), "H: %.1f %%", r.rh);
            oled_draw_string(0, 16, line);

            oled_update();

            uint8_t flags = alerts_check(r.temp, r.rh);
            ESP_LOGI(TAG, "Alert flags: 0x%02X", flags);
            alerts_apply(flags);
        } else {
            ESP_LOGE(TAG, "Read failed: %s", esp_err_to_name(r.err));
            alerts_apply(ALERT_SENSOR_FAIL);
        }
    }
}

void app_main(void) {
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
    ESP_ERROR_CHECK(oled_init(bus));
    ESP_ERROR_CHECK(alerts_init());
    ESP_LOGI(TAG, "All devices ready");

    reading_queue = xQueueCreate(5, sizeof(reading_t));

    xTaskCreate(sensor_task, "sensor", 4096, NULL, 5, NULL);
    xTaskCreate(display_task, "display", 4096, NULL, 4, NULL);
}