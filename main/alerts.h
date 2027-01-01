#pragma once
#include <stdint.h>
#include "esp_err.h"

// Each alert is one bit
#define ALERT_HUMID_HIGH  (1 << 0)
#define ALERT_HUMID_LOW   (1 << 1)
#define ALERT_TEMP_HIGH   (1 << 2)
#define ALERT_SENSOR_FAIL (1 << 3)

// Thresholds
#define HUMID_HIGH_LIMIT 60.0f
#define HUMID_LOW_LIMIT  20.0f
#define TEMP_HIGH_LIMIT  30.0f

esp_err_t alerts_init(void);
uint8_t alerts_check(float temp_c, float humidity);
void alerts_apply(uint8_t flags);