#pragma once
#include <stdint.h>
#include <stdbool.h>
#include "esp_err.h"
#include "driver/i2c_master.h"

#define OLED_WIDTH  128
#define OLED_HEIGHT 64

esp_err_t oled_init(i2c_master_bus_handle_t bus);
void oled_clear(void);
void oled_set_pixel(int x, int y, bool on);
esp_err_t oled_update(void);

void oled_draw_char(int x, int y, char c);
void oled_draw_string(int x, int y, const char *str);