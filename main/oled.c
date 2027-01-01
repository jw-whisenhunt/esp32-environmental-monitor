#include <string.h>
#include "oled.h"
#include "esp_lcd_panel_io.h"
#include "esp_lcd_panel_ops.h"
#include "esp_lcd_panel_vendor.h"
#include "font.h"

#define OLED_ADDR 0x3C

static esp_lcd_panel_handle_t panel;
static uint8_t framebuffer[OLED_WIDTH * OLED_HEIGHT / 8];   // 1024 bytes, 1 bit per pixel

esp_err_t oled_init(i2c_master_bus_handle_t bus) {
    esp_lcd_panel_io_handle_t io;
    esp_lcd_panel_io_i2c_config_t io_cfg = {
        .dev_addr = OLED_ADDR,
        .scl_speed_hz = 400000,
        .control_phase_bytes = 1,
        .lcd_cmd_bits = 8,
        .lcd_param_bits = 8,
        .dc_bit_offset = 6,
    };
    ESP_ERROR_CHECK(esp_lcd_new_panel_io_i2c(bus, &io_cfg, &io));

    esp_lcd_panel_ssd1306_config_t ssd_cfg = { .height = OLED_HEIGHT };
    esp_lcd_panel_dev_config_t panel_cfg = {
        .bits_per_pixel = 1,
        .reset_gpio_num = -1,
        .vendor_config = &ssd_cfg,
    };
    ESP_ERROR_CHECK(esp_lcd_new_panel_ssd1306(io, &panel_cfg, &panel));

    ESP_ERROR_CHECK(esp_lcd_panel_reset(panel));
    ESP_ERROR_CHECK(esp_lcd_panel_init(panel));
    return esp_lcd_panel_disp_on_off(panel, true);
}

void oled_clear(void) {
    memset(framebuffer, 0, sizeof(framebuffer));
}

void oled_set_pixel(int x, int y, bool on) {
    if(x < 0 || x >= OLED_WIDTH || y< 0 || y >= OLED_HEIGHT){
        return;
    }

    int index = x + (y / 8) * OLED_WIDTH;
    int bit = y % 8;

    if(on){
        framebuffer[index] |= (1 << bit);
    }else{
        framebuffer[index] &= ~(1 << bit);
    }
}

esp_err_t oled_update(void) {
    return esp_lcd_panel_draw_bitmap(panel, 0, 0, OLED_WIDTH, OLED_HEIGHT, framebuffer);
}

void oled_draw_char(int x, int y, char c) {
    size_t i = 0;
    while(i < FONT_COUNT){
        if(font[i].c == c){
            break;
        }
        i++;
    }
    if(i == FONT_COUNT){
        return;
    }
   
    for(int j = 0; j < FONT_WIDTH; j++){
        for(int k = 0; k < FONT_HEIGHT; k++){
            if((font[i].cols[j] >> k) & 1){
                oled_set_pixel(x +j, y + k, true);
            }
        }
    }
}

void oled_draw_string(int x, int y, const char *str) {
    while(*str != '\0'){
        oled_draw_char(x, y, *str);
        x += FONT_WIDTH + 1;
        str++;
    }
}