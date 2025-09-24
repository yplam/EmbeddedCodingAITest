#pragma once

#include <stdbool.h>
#include <stdint.h>

#include "esp_err.h"
#include "driver/gpio.h"
#include "driver/spi_master.h"
#include "lsm6dsr_reg.h"

#ifdef __cplusplus
extern "C" {
#endif

#define LSM6DSR_SPI_DEFAULT_CLOCK_HZ (10 * 1000 * 1000)
#define LIS3MDLTR_DEFAULT_I2C_ADDR   0x3CU

typedef struct {
    spi_host_device_t host;
    int clock_speed_hz;
    gpio_num_t sclk_io_num;
    gpio_num_t mosi_io_num;
    gpio_num_t miso_io_num;
    gpio_num_t cs_io_num;
    int dma_channel;
} lsm6dsr_spi_config_t;

typedef struct {
    bool enable;
    bool use_internal_pullups;
    uint8_t i2c_address;
    lsm6dsr_shub_odr_t update_rate;
} lsm6dsr_sensorhub_config_t;

typedef struct {
    lsm6dsr_spi_config_t spi;
    lsm6dsr_fs_xl_t accel_range;
    lsm6dsr_odr_xl_t accel_odr;
    lsm6dsr_fs_g_t gyro_range;
    lsm6dsr_odr_g_t gyro_odr;
    lsm6dsr_sensorhub_config_t sensorhub;
} lsm6dsr_config_t;

typedef struct {
    int16_t accel[3];
    int16_t gyro[3];
    int16_t mag[3];
} lsm6dsr_raw_sample_t;

typedef struct {
    float accel_mg[3];
    float gyro_mdps[3];
    float mag_mgauss[3];
} lsm6dsr_sample_t;

typedef struct {
    lsm6dsr_config_t config;
    spi_device_handle_t spi_handle;
    stmdev_ctx_t ctx;
    float accel_scale_mg;
    float gyro_scale_mdps;
    float mag_scale_mgauss;
    float gyro_bias_mdps[3];
    bool gyro_bias_ready;
} lsm6dsr_device_t;

esp_err_t lsm6dsr_init(lsm6dsr_device_t *dev, const lsm6dsr_config_t *config);
esp_err_t lsm6dsr_deinit(lsm6dsr_device_t *dev);
esp_err_t lsm6dsr_read_raw(lsm6dsr_device_t *dev, lsm6dsr_raw_sample_t *raw);
esp_err_t lsm6dsr_read_sample(lsm6dsr_device_t *dev, lsm6dsr_sample_t *sample);

#ifdef __cplusplus
}
#endif
