#ifndef LSM6DSR_DRIVER_H
#define LSM6DSR_DRIVER_H

#include "driver/spi_master.h"
#include "driver/i2c.h"
#include "lsm6dsr_reg.h"

#define LSM6DSR_SPI_HOST  SPI2_HOST

// LIS3MDL Registers
#define LIS3MDL_WHO_AM_I_REG    0x0F
#define LIS3MDL_CTRL_REG1       0x20
#define LIS3MDL_CTRL_REG2       0x21
#define LIS3MDL_CTRL_REG3       0x22
#define LIS3MDL_CTRL_REG4       0x23
#define LIS3MDL_CTRL_REG5       0x24
#define LIS3MDL_OUT_X_L         0x28
#define LIS3MDL_I2C_ADDRESS     0x1E

typedef struct {
    int16_t x;
    int16_t y;
    int16_t z;
} sensor_data_t;

esp_err_t lsm6dsr_init(spi_device_handle_t *spi);
esp_err_t lsm6dsr_read_acc(spi_device_handle_t spi, sensor_data_t *acc_data);
esp_err_t lsm6dsr_read_gyro(spi_device_handle_t spi, sensor_data_t *gyro_data);
esp_err_t lsm6dsr_read_mag(spi_device_handle_t spi, sensor_data_t *mag_data);
esp_err_t lsm6dsr_sensor_hub_init(spi_device_handle_t spi);

#endif // LSM6DSR_DRIVER_H
