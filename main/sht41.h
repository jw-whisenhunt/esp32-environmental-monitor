#pragma once
#include <stdint.h>
#include "esp_err.h"
#include "driver/i2c_master.h"

uint8_t sht41_crc(const uint8_t *data, int len);
float sht41_temp_c(uint16_t raw);
float sht41_humidity(uint16_t raw);

esp_err_t sht41_init(i2c_master_bus_handle_t bus);
esp_err_t sht41_read(float *temp_c, float *humidity);