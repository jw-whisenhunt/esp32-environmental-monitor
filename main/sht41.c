#include "sht41.h"
#include "driver/i2c_master.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#define SHT41_ADDR    0x44
#define SHT41_MEASURE 0xFD   // high-precision measurement command

static i2c_master_dev_handle_t dev;

// Calculates the CRC-8 checksum for 2 bytes of sensor data
uint8_t sht41_crc(const uint8_t *data, int len) {
    uint8_t crc = 0xFF;  // starting value from the datasheet
    for(int i = 0; i < len; i++){
        crc ^= data[i];
        for(int bit = 0; bit < 8; bit++){
                if(crc & 0x80){
                    crc <<= 1;
                    crc ^= 0x31;
                }else{
                    crc <<= 1;
                }
        }
    }
    return crc;
}

// Converts a raw temperature reading to degrees Celsius
float sht41_temp_c(uint16_t raw) {
    return -45.0f + 175.0f * raw / 65535.0f;
}

// Converts a raw humidity reading to %RH
float sht41_humidity(uint16_t raw) {
    float rh = -6.0f + 125.0f * raw / 65535.0f;
    if(rh < 0.0f){
        rh = 0.0f;
    }else if(rh > 100.0f){
        rh = 100.0f;
    }
    return rh;
}

esp_err_t sht41_init(int sda_pin, int scl_pin) {
    i2c_master_bus_config_t bus_cfg = {
        .i2c_port = -1,                      // pick any free I2C port
        .sda_io_num = sda_pin,
        .scl_io_num = scl_pin,
        .clk_source = I2C_CLK_SRC_DEFAULT,
        .glitch_ignore_cnt = 7,
        .flags.enable_internal_pullup = true,
    };
    i2c_master_bus_handle_t bus;
    ESP_ERROR_CHECK(i2c_new_master_bus(&bus_cfg, &bus));

    i2c_device_config_t dev_cfg = {
        .dev_addr_length = I2C_ADDR_BIT_LEN_7,
        .device_address = SHT41_ADDR,
        .scl_speed_hz = 100000,
    };
    return i2c_master_bus_add_device(bus, &dev_cfg, &dev);
}

esp_err_t sht41_read(float *temp_c, float *humidity) {
    uint8_t cmd = SHT41_MEASURE;
    uint8_t buf[6];

    esp_err_t err = i2c_master_transmit(dev, &cmd, 1, 100);
    if (err != ESP_OK) {
        return err;
    }    
    
    vTaskDelay(pdMS_TO_TICKS(10));
    
    err = i2c_master_receive(dev, buf, 6, 100);
    if (err != ESP_OK) {
        return err;
    }

    if (sht41_crc(&buf[0], 2) != buf[2] || sht41_crc(&buf[3], 2) != buf[5]) {
        return ESP_ERR_INVALID_CRC;
    }
    
    uint16_t raw_t  = ((uint16_t)buf[0] << 8) | buf[1];
    uint16_t raw_rh = ((uint16_t)buf[3] << 8) | buf[4];

    *temp_c = sht41_temp_c(raw_t);
    *humidity = sht41_humidity(raw_rh);

    return ESP_OK;
}