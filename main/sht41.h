#pragma once
#include <stdint.h>
#include "esp_err.h"

uint8_t sht41_crc(const uint8_t *data, int len);
float sht41_temp_c(uint16_t raw);
float sht41_humidity(uint16_t raw);

esp_err_t sht41_init(int sda_pin, int scl_pin);
esp_err_t sht41_read(float *temp_c, float *humidity);