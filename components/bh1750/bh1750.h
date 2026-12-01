#ifndef BH1750_H
#define BH1750_H

#include <stdint.h>
#include "esp_err.h"
#include "driver/i2c_master.h"

// Dia chi BH1750 I2C 
#define BH1750_SENSOR_ADDR          0x23

// Cac lenh cho BH1750 
#define BH1750_POWER_OFF             0x00
#define BH1750_POWER_ON              0x01
#define BH1750_RESET                 0x07
#define BH1750_CONT_H_RES_MODE       0x10

// Thoi gian giua 2 lan doc du lieu anh sang tu BH1750
#define BH1750_MEASURE_INTERVAL_MS   500

//  Doc du lieu anh sang tu BH1750 (READ)
esp_err_t bh1750_read_data(
    i2c_master_dev_handle_t dev_handle,
    uint16_t *raw_data);

// Chuyen doi du lieu raw sang lux
float bh1750_lux(uint16_t raw_data);

// Khoi tao BH1750: Power ON, Reset, Chon che do Continuous High Resolution
esp_err_t bh1750_init(
    i2c_master_dev_handle_t dev_handle);

#endif
