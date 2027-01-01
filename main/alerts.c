#include "alerts.h"
#include "driver/gpio.h"

#define LED_PIN    4
#define BUZZER_PIN 5

esp_err_t alerts_init(void) {
    gpio_config_t cfg = {
        .pin_bit_mask = (1ULL << LED_PIN) | (1ULL << BUZZER_PIN),
        .mode = GPIO_MODE_OUTPUT,
    };
    esp_err_t err = gpio_config(&cfg);
    if (err != ESP_OK) {
        return err;
    }
    gpio_set_level(LED_PIN, 0);
    gpio_set_level(BUZZER_PIN, 0);
    return ESP_OK;
}

uint8_t alerts_check(float temp_c, float humidity) {
    uint8_t flags = 0;
    if (humidity > HUMID_HIGH_LIMIT) {
        flags |= ALERT_HUMID_HIGH;
    }
    if(humidity < HUMID_LOW_LIMIT){
        flags |= ALERT_HUMID_LOW;
    }
    if(temp_c > TEMP_HIGH_LIMIT){
        flags |= ALERT_TEMP_HIGH;
    }
    return flags;
}

void alerts_apply(uint8_t flags) {
    if(flags != 0){
        gpio_set_level(LED_PIN, 1);
    }else{
        gpio_set_level(LED_PIN, 0);
    }

    if(flags & ALERT_HUMID_HIGH){
        gpio_set_level(BUZZER_PIN, 1);
    }else{
        gpio_set_level(BUZZER_PIN, 0);
    }
}