#include "lsm6dsr_driver.h"

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_check.h"
#include "esp_log.h"

#define TAG "lsm6dsr"

#define LSM6DSR_SPI_MODE (3)
#define LSM6DSR_SPI_MAX_TRANSFER (32)
#define LSM6DSR_TICK_TIMEOUT_MS (100)

#define LIS3MDLTR_REG_WHOAMI   0x0FU
#define LIS3MDLTR_REG_CTRL1    0x20U
#define LIS3MDLTR_REG_CTRL2    0x21U
#define LIS3MDLTR_REG_CTRL3    0x22U
#define LIS3MDLTR_REG_CTRL4    0x23U
#define LIS3MDLTR_REG_CTRL5    0x24U
#define LIS3MDLTR_REG_OUTX_L   0x28U
#define LIS3MDLTR_REG_OUT_LEN  6U

#define LIS3MDLTR_SENSITIVITY_4GAUSS (1000.0f / 6842.0f)

static esp_err_t lsm6dsr_configure_bus(lsm6dsr_device_t *dev);
static esp_err_t lsm6dsr_configure_core(lsm6dsr_device_t *dev);
static esp_err_t lsm6dsr_configure_sensorhub(lsm6dsr_device_t *dev);
static esp_err_t lsm6dsr_sensorhub_write(lsm6dsr_device_t *dev, uint8_t reg, uint8_t value);
static esp_err_t lsm6dsr_sensorhub_read_once(lsm6dsr_device_t *dev, uint8_t reg, uint8_t *value);
static esp_err_t lsm6dsr_sensorhub_wait(lsm6dsr_device_t *dev);
static esp_err_t lsm6dsr_wait_for_data(lsm6dsr_device_t *dev, TickType_t timeout_ticks);
static esp_err_t lsm6dsr_calibrate_bias(lsm6dsr_device_t *dev);
static float lsm6dsr_accel_sensitivity(lsm6dsr_fs_xl_t fs);
static float lsm6dsr_gyro_sensitivity(lsm6dsr_fs_g_t fs);
static float lsm6dsr_accel_from_raw(const lsm6dsr_device_t *dev, int16_t raw);
static float lsm6dsr_gyro_from_raw(const lsm6dsr_device_t *dev, int16_t raw);
static int32_t lsm6dsr_spi_read(void *handle, uint8_t reg, uint8_t *data, uint16_t len);
static int32_t lsm6dsr_spi_write(void *handle, uint8_t reg, const uint8_t *data, uint16_t len);

static inline esp_err_t st_to_esp_err(int32_t ret)
{
    return (ret == 0) ? ESP_OK : ESP_FAIL;
}

esp_err_t lsm6dsr_init(lsm6dsr_device_t *dev, const lsm6dsr_config_t *config)
{
    ESP_RETURN_ON_FALSE(dev != NULL, ESP_ERR_INVALID_ARG, TAG, "device context is NULL");
    ESP_RETURN_ON_FALSE(config != NULL, ESP_ERR_INVALID_ARG, TAG, "config is NULL");

    memset(dev, 0, sizeof(*dev));

    lsm6dsr_config_t cfg = *config;
    if (cfg.spi.clock_speed_hz <= 0) {
        cfg.spi.clock_speed_hz = LSM6DSR_SPI_DEFAULT_CLOCK_HZ;
    }
    if (cfg.spi.dma_channel < 0) {
        cfg.spi.dma_channel = SPI_DMA_CH_AUTO;
    }
    if (cfg.accel_odr == LSM6DSR_XL_ODR_OFF) {
        cfg.accel_odr = LSM6DSR_XL_ODR_104Hz;
    }
    if (cfg.gyro_odr == LSM6DSR_GY_ODR_OFF) {
        cfg.gyro_odr = LSM6DSR_GY_ODR_104Hz;
    }
    if (cfg.sensorhub.i2c_address == 0) {
        cfg.sensorhub.i2c_address = LIS3MDLTR_DEFAULT_I2C_ADDR;
    }
    dev->config = cfg;

    ESP_RETURN_ON_ERROR(lsm6dsr_configure_bus(dev), TAG, "spi init failed");

    dev->ctx.handle = dev;
    dev->ctx.read_reg = lsm6dsr_spi_read;
    dev->ctx.write_reg = lsm6dsr_spi_write;

    dev->gyro_bias_ready = false;
    memset(dev->gyro_bias_mdps, 0, sizeof(dev->gyro_bias_mdps));

    uint8_t who_am_i = 0;
    ESP_RETURN_ON_ERROR(st_to_esp_err(lsm6dsr_device_id_get(&dev->ctx, &who_am_i)), TAG, "failed to read who am I");
    ESP_RETURN_ON_FALSE(who_am_i == LSM6DSR_ID, ESP_FAIL, TAG, "unexpected who am I: 0x%02X", who_am_i);

    ESP_RETURN_ON_ERROR(st_to_esp_err(lsm6dsr_reset_set(&dev->ctx, PROPERTY_ENABLE)), TAG, "soft reset failed");
    uint8_t rst_done = 1;
    for (int i = 0; i < 10 && rst_done; ++i) {
        vTaskDelay(pdMS_TO_TICKS(10));
        ESP_RETURN_ON_ERROR(st_to_esp_err(lsm6dsr_reset_get(&dev->ctx, &rst_done)), TAG, "reset poll failed");
    }
    ESP_RETURN_ON_FALSE(rst_done == 0, ESP_ERR_TIMEOUT, TAG, "reset timeout");

    ESP_RETURN_ON_ERROR(lsm6dsr_configure_core(dev), TAG, "core config failed");

    if (dev->config.sensorhub.enable) {
        esp_err_t sh_err = lsm6dsr_configure_sensorhub(dev);
        if (sh_err == ESP_ERR_NOT_FOUND) {
            fprintf(stderr, "[lsm6dsr] LIS3MDLTR not detected; continuing without magnetometer data\n");
            dev->config.sensorhub.enable = false;
            dev->mag_scale_mgauss = 0.0f;
        } else {
            ESP_RETURN_ON_ERROR(sh_err, TAG, "sensor hub init failed");
        }
    }

    esp_err_t calib_err = lsm6dsr_calibrate_bias(dev);
    if (calib_err != ESP_OK) {
        fprintf(stderr, "[lsm6dsr] gyro bias calibration skipped (err=0x%x); raw data will be unadjusted\n", calib_err);
    }

    return ESP_OK;
}

esp_err_t lsm6dsr_deinit(lsm6dsr_device_t *dev)
{
    ESP_RETURN_ON_FALSE(dev != NULL, ESP_ERR_INVALID_ARG, TAG, "device context is NULL");

    if (dev->config.sensorhub.enable) {
        lsm6dsr_sh_master_set(&dev->ctx, PROPERTY_DISABLE);
    }

    lsm6dsr_xl_data_rate_set(&dev->ctx, LSM6DSR_XL_ODR_OFF);
    lsm6dsr_gy_data_rate_set(&dev->ctx, LSM6DSR_GY_ODR_OFF);

    if (dev->spi_handle) {
        spi_bus_remove_device(dev->spi_handle);
        dev->spi_handle = NULL;
    }

    return ESP_OK;
}

esp_err_t lsm6dsr_read_raw(lsm6dsr_device_t *dev, lsm6dsr_raw_sample_t *raw)
{
    ESP_RETURN_ON_FALSE(dev != NULL, ESP_ERR_INVALID_ARG, TAG, "device context is NULL");
    ESP_RETURN_ON_FALSE(raw != NULL, ESP_ERR_INVALID_ARG, TAG, "raw buffer is NULL");

    ESP_RETURN_ON_ERROR(lsm6dsr_wait_for_data(dev, pdMS_TO_TICKS(LSM6DSR_TICK_TIMEOUT_MS)), TAG, "data ready timeout");

    ESP_RETURN_ON_ERROR(st_to_esp_err(lsm6dsr_acceleration_raw_get(&dev->ctx, raw->accel)), TAG, "accel read failed");
    ESP_RETURN_ON_ERROR(st_to_esp_err(lsm6dsr_angular_rate_raw_get(&dev->ctx, raw->gyro)), TAG, "gyro read failed");

    if (dev->config.sensorhub.enable) {
        uint8_t buffer[LIS3MDLTR_REG_OUT_LEN] = {0};
        ESP_RETURN_ON_ERROR(st_to_esp_err(lsm6dsr_sh_read_data_raw_get(&dev->ctx, buffer, sizeof(buffer))), TAG, "mag read failed");
        raw->mag[0] = (int16_t)((buffer[1] << 8) | buffer[0]);
        raw->mag[1] = (int16_t)((buffer[3] << 8) | buffer[2]);
        raw->mag[2] = (int16_t)((buffer[5] << 8) | buffer[4]);
    } else {
        memset(raw->mag, 0, sizeof(raw->mag));
    }

    return ESP_OK;
}

esp_err_t lsm6dsr_read_sample(lsm6dsr_device_t *dev, lsm6dsr_sample_t *sample)
{
    ESP_RETURN_ON_FALSE(dev != NULL, ESP_ERR_INVALID_ARG, TAG, "device context is NULL");
    ESP_RETURN_ON_FALSE(sample != NULL, ESP_ERR_INVALID_ARG, TAG, "sample buffer is NULL");

    lsm6dsr_raw_sample_t raw = {0};
    ESP_RETURN_ON_ERROR(lsm6dsr_read_raw(dev, &raw), TAG, "raw read failed");

    for (int i = 0; i < 3; ++i) {
        float acc = lsm6dsr_accel_from_raw(dev, raw.accel[i]);
        float gyro = lsm6dsr_gyro_from_raw(dev, raw.gyro[i]);

        if (dev->gyro_bias_ready) {
            gyro -= dev->gyro_bias_mdps[i];
        }

        sample->accel_mg[i] = acc;
        sample->gyro_mdps[i] = gyro;
        sample->mag_mgauss[i] = raw.mag[i] * dev->mag_scale_mgauss;
    }

    return ESP_OK;
}

static esp_err_t lsm6dsr_configure_bus(lsm6dsr_device_t *dev)
{
    const lsm6dsr_spi_config_t *spi_cfg = &dev->config.spi;

    spi_bus_config_t bus_cfg = {
        .mosi_io_num = spi_cfg->mosi_io_num,
        .miso_io_num = spi_cfg->miso_io_num,
        .sclk_io_num = spi_cfg->sclk_io_num,
        .quadwp_io_num = -1,
        .quadhd_io_num = -1,
        .max_transfer_sz = LSM6DSR_SPI_MAX_TRANSFER,
    };

    esp_err_t err = spi_bus_initialize(spi_cfg->host, &bus_cfg, spi_cfg->dma_channel);
    if (err == ESP_ERR_INVALID_STATE) {
        err = ESP_OK;
    }
    ESP_RETURN_ON_ERROR(err, TAG, "bus init failed");

    spi_device_interface_config_t dev_cfg = {
        .mode = LSM6DSR_SPI_MODE,
        .clock_speed_hz = spi_cfg->clock_speed_hz,
        .spics_io_num = spi_cfg->cs_io_num,
        .queue_size = 1,
    };

    return spi_bus_add_device(spi_cfg->host, &dev_cfg, &dev->spi_handle);
}

static esp_err_t lsm6dsr_configure_core(lsm6dsr_device_t *dev)
{
    ESP_RETURN_ON_ERROR(st_to_esp_err(lsm6dsr_i3c_disable_set(&dev->ctx, LSM6DSR_I3C_DISABLE)), TAG, "disable i3c failed");
    ESP_RETURN_ON_ERROR(st_to_esp_err(lsm6dsr_i2c_interface_set(&dev->ctx, LSM6DSR_I2C_DISABLE)), TAG, "disable i2c failed");
    ESP_RETURN_ON_ERROR(st_to_esp_err(lsm6dsr_spi_mode_set(&dev->ctx, LSM6DSR_SPI_4_WIRE)), TAG, "spi mode failed");

    ESP_RETURN_ON_ERROR(st_to_esp_err(lsm6dsr_block_data_update_set(&dev->ctx, PROPERTY_ENABLE)), TAG, "bdu set failed");
    ESP_RETURN_ON_ERROR(st_to_esp_err(lsm6dsr_auto_increment_set(&dev->ctx, PROPERTY_ENABLE)), TAG, "auto inc failed");

    ESP_RETURN_ON_ERROR(st_to_esp_err(lsm6dsr_xl_full_scale_set(&dev->ctx, dev->config.accel_range)), TAG, "accel fs failed");
    ESP_RETURN_ON_ERROR(st_to_esp_err(lsm6dsr_gy_full_scale_set(&dev->ctx, dev->config.gyro_range)), TAG, "gyro fs failed");

    lsm6dsr_fs_xl_t actual_fs_xl;
    lsm6dsr_fs_g_t actual_fs_g;
    ESP_RETURN_ON_ERROR(st_to_esp_err(lsm6dsr_xl_full_scale_get(&dev->ctx, &actual_fs_xl)), TAG, "accel fs verify failed");
    ESP_RETURN_ON_ERROR(st_to_esp_err(lsm6dsr_gy_full_scale_get(&dev->ctx, &actual_fs_g)), TAG, "gyro fs verify failed");
    if (actual_fs_xl != dev->config.accel_range) {
        fprintf(stderr, "[lsm6dsr] accel range clamped to %d\n", actual_fs_xl);
        dev->config.accel_range = actual_fs_xl;
    }
    if (actual_fs_g != dev->config.gyro_range) {
        fprintf(stderr, "[lsm6dsr] gyro range clamped to %d\n", actual_fs_g);
        dev->config.gyro_range = actual_fs_g;
    }

    dev->accel_scale_mg = lsm6dsr_accel_sensitivity(dev->config.accel_range);
    dev->gyro_scale_mdps = lsm6dsr_gyro_sensitivity(dev->config.gyro_range);

    ESP_RETURN_ON_ERROR(st_to_esp_err(lsm6dsr_xl_power_mode_set(&dev->ctx, LSM6DSR_HIGH_PERFORMANCE_MD)), TAG, "accel power mode failed");
    ESP_RETURN_ON_ERROR(st_to_esp_err(lsm6dsr_gy_power_mode_set(&dev->ctx, LSM6DSR_GY_HIGH_PERFORMANCE)), TAG, "gyro power mode failed");

    ESP_RETURN_ON_ERROR(st_to_esp_err(lsm6dsr_xl_data_rate_set(&dev->ctx, dev->config.accel_odr)), TAG, "accel odr failed");
    ESP_RETURN_ON_ERROR(st_to_esp_err(lsm6dsr_gy_data_rate_set(&dev->ctx, dev->config.gyro_odr)), TAG, "gyro odr failed");

    dev->accel_scale_mg = lsm6dsr_accel_sensitivity(dev->config.accel_range);
    dev->gyro_scale_mdps = lsm6dsr_gyro_sensitivity(dev->config.gyro_range);
    dev->mag_scale_mgauss = dev->config.sensorhub.enable ? LIS3MDLTR_SENSITIVITY_4GAUSS : 0.0f;

    return ESP_OK;
}

static esp_err_t lsm6dsr_configure_sensorhub(lsm6dsr_device_t *dev)
{
    ESP_RETURN_ON_ERROR(st_to_esp_err(lsm6dsr_sh_reset_set(&dev->ctx)), TAG, "sensor hub reset failed");
    ESP_RETURN_ON_ERROR(st_to_esp_err(lsm6dsr_sh_write_mode_set(&dev->ctx, LSM6DSR_ONLY_FIRST_CYCLE)), TAG, "sh write mode failed");
    ESP_RETURN_ON_ERROR(st_to_esp_err(lsm6dsr_sh_slave_connected_set(&dev->ctx, LSM6DSR_SLV_0)), TAG, "sh slave set failed");
    ESP_RETURN_ON_ERROR(st_to_esp_err(lsm6dsr_sh_data_rate_set(&dev->ctx, dev->config.sensorhub.update_rate)), TAG, "sh odr failed");
    ESP_RETURN_ON_ERROR(st_to_esp_err(lsm6dsr_sh_syncro_mode_set(&dev->ctx, LSM6DSR_XL_GY_DRDY)), TAG, "sh sync mode failed");

    lsm6dsr_shub_pu_en_t pullup = dev->config.sensorhub.use_internal_pullups ?
        LSM6DSR_INTERNAL_PULL_UP : LSM6DSR_EXT_PULL_UP;
    ESP_RETURN_ON_ERROR(st_to_esp_err(lsm6dsr_sh_pin_mode_set(&dev->ctx, pullup)), TAG, "sh pullups failed");

    esp_err_t err = lsm6dsr_sensorhub_write(dev, LIS3MDLTR_REG_CTRL2, 0x04);
    ESP_RETURN_ON_ERROR((err == ESP_ERR_TIMEOUT) ? ESP_ERR_NOT_FOUND : err, TAG, "lis3 soft reset failed");
    vTaskDelay(pdMS_TO_TICKS(20));
    err = lsm6dsr_sensorhub_write(dev, LIS3MDLTR_REG_CTRL2, 0x00);
    ESP_RETURN_ON_ERROR((err == ESP_ERR_TIMEOUT) ? ESP_ERR_NOT_FOUND : err, TAG, "lis3 ctrl2 cfg failed");

    err = lsm6dsr_sensorhub_write(dev, LIS3MDLTR_REG_CTRL3, 0x00);
    ESP_RETURN_ON_ERROR((err == ESP_ERR_TIMEOUT) ? ESP_ERR_NOT_FOUND : err, TAG, "lis3 ctrl3 failed");
    err = lsm6dsr_sensorhub_write(dev, LIS3MDLTR_REG_CTRL1, 0x9C);
    ESP_RETURN_ON_ERROR((err == ESP_ERR_TIMEOUT) ? ESP_ERR_NOT_FOUND : err, TAG, "lis3 ctrl1 failed");
    err = lsm6dsr_sensorhub_write(dev, LIS3MDLTR_REG_CTRL2, 0x00);
    ESP_RETURN_ON_ERROR((err == ESP_ERR_TIMEOUT) ? ESP_ERR_NOT_FOUND : err, TAG, "lis3 ctrl2 confirm failed");

    uint8_t who_am_i = 0;
    err = lsm6dsr_sensorhub_read_once(dev, LIS3MDLTR_REG_WHOAMI, &who_am_i);
    ESP_RETURN_ON_ERROR((err == ESP_ERR_TIMEOUT) ? ESP_ERR_NOT_FOUND : err, TAG, "lis3 whoami read failed");
    if (who_am_i != 0x3D) {
        return ESP_ERR_NOT_FOUND;
    }

    lsm6dsr_sh_cfg_read_t sh_read = {
        .slv_add = dev->config.sensorhub.i2c_address,
        .slv_subadd = LIS3MDLTR_REG_OUTX_L,
        .slv_len = LIS3MDLTR_REG_OUT_LEN,
    };
    ESP_RETURN_ON_ERROR(st_to_esp_err(lsm6dsr_sh_slv0_cfg_read(&dev->ctx, &sh_read)), TAG, "sh read cfg failed");

    ESP_RETURN_ON_ERROR(st_to_esp_err(lsm6dsr_sh_master_set(&dev->ctx, PROPERTY_ENABLE)), TAG, "enable sensor hub failed");

    return ESP_OK;
}

static esp_err_t lsm6dsr_sensorhub_write(lsm6dsr_device_t *dev, uint8_t reg, uint8_t value)
{
    lsm6dsr_sh_cfg_write_t write_cfg = {
        .slv0_add = dev->config.sensorhub.i2c_address,
        .slv0_subadd = reg,
        .slv0_data = value,
    };
    ESP_RETURN_ON_ERROR(st_to_esp_err(lsm6dsr_sh_cfg_write(&dev->ctx, &write_cfg)), TAG, "sh cfg write failed");

    ESP_RETURN_ON_ERROR(st_to_esp_err(lsm6dsr_sh_master_set(&dev->ctx, PROPERTY_ENABLE)), TAG, "enable sh master failed");
    vTaskDelay(pdMS_TO_TICKS(5));
    ESP_RETURN_ON_ERROR(lsm6dsr_sensorhub_wait(dev), TAG, "sh wait write failed");

    return st_to_esp_err(lsm6dsr_sh_master_set(&dev->ctx, PROPERTY_DISABLE));
}

static esp_err_t lsm6dsr_sensorhub_read_once(lsm6dsr_device_t *dev, uint8_t reg, uint8_t *value)
{
    lsm6dsr_sh_cfg_read_t read_cfg = {
        .slv_add = dev->config.sensorhub.i2c_address,
        .slv_subadd = reg,
        .slv_len = 1,
    };
    ESP_RETURN_ON_ERROR(st_to_esp_err(lsm6dsr_sh_slv0_cfg_read(&dev->ctx, &read_cfg)), TAG, "sh read cfg failed");
    ESP_RETURN_ON_ERROR(st_to_esp_err(lsm6dsr_sh_master_set(&dev->ctx, PROPERTY_ENABLE)), TAG, "enable sh master failed");
    vTaskDelay(pdMS_TO_TICKS(5));
    ESP_RETURN_ON_ERROR(lsm6dsr_sensorhub_wait(dev), TAG, "sh wait read failed");

    uint8_t raw = 0;
    ESP_RETURN_ON_ERROR(st_to_esp_err(lsm6dsr_sh_read_data_raw_get(&dev->ctx, &raw, 1)), TAG, "sh read data failed");
    ESP_RETURN_ON_ERROR(st_to_esp_err(lsm6dsr_sh_master_set(&dev->ctx, PROPERTY_DISABLE)), TAG, "disable sh master failed");

    *value = raw;
    return ESP_OK;
}

static esp_err_t lsm6dsr_sensorhub_wait(lsm6dsr_device_t *dev)
{
    lsm6dsr_status_master_t status = {0};
    const TickType_t timeout_ticks = pdMS_TO_TICKS(LSM6DSR_TICK_TIMEOUT_MS);
    const TickType_t start = xTaskGetTickCount();

    do {
        vTaskDelay(pdMS_TO_TICKS(1));
        ESP_RETURN_ON_ERROR(st_to_esp_err(lsm6dsr_sh_status_get(&dev->ctx, &status)), TAG, "sh status failed");
        if ((xTaskGetTickCount() - start) > timeout_ticks) {
            return ESP_ERR_TIMEOUT;
        }
    } while (status.sens_hub_endop == 0);

    return ESP_OK;
}

static esp_err_t lsm6dsr_wait_for_data(lsm6dsr_device_t *dev, TickType_t timeout_ticks)
{
    const TickType_t start = xTaskGetTickCount();
    bool xl_ready = false;
    bool gy_ready = false;

    do {
        if (!xl_ready) {
            uint8_t ready = 0;
            ESP_RETURN_ON_ERROR(st_to_esp_err(lsm6dsr_xl_flag_data_ready_get(&dev->ctx, &ready)), TAG, "xl drdy failed");
            xl_ready = (ready != 0);
        }

        if (!gy_ready) {
            uint8_t ready = 0;
            ESP_RETURN_ON_ERROR(st_to_esp_err(lsm6dsr_gy_flag_data_ready_get(&dev->ctx, &ready)), TAG, "gy drdy failed");
            gy_ready = (ready != 0);
        }

        if (xl_ready && gy_ready) {
            return ESP_OK;
        }

        vTaskDelay(pdMS_TO_TICKS(1));
    } while ((xTaskGetTickCount() - start) <= timeout_ticks);

    return ESP_ERR_TIMEOUT;
}

static float lsm6dsr_accel_sensitivity(lsm6dsr_fs_xl_t fs)
{
    switch (fs) {
        case LSM6DSR_2g:
            return lsm6dsr_from_fs2g_to_mg(1);
        case LSM6DSR_4g:
            return lsm6dsr_from_fs4g_to_mg(1);
        case LSM6DSR_8g:
            return lsm6dsr_from_fs8g_to_mg(1);
        case LSM6DSR_16g:
            return lsm6dsr_from_fs16g_to_mg(1);
        default:
            return lsm6dsr_from_fs2g_to_mg(1);
    }
}

static float lsm6dsr_gyro_sensitivity(lsm6dsr_fs_g_t fs)
{
    switch (fs) {
        case LSM6DSR_125dps:
            return lsm6dsr_from_fs125dps_to_mdps(1);
        case LSM6DSR_250dps:
            return lsm6dsr_from_fs250dps_to_mdps(1);
        case LSM6DSR_500dps:
            return lsm6dsr_from_fs500dps_to_mdps(1);
        case LSM6DSR_1000dps:
            return lsm6dsr_from_fs1000dps_to_mdps(1);
        case LSM6DSR_2000dps:
            return lsm6dsr_from_fs2000dps_to_mdps(1);
        case LSM6DSR_4000dps:
            return lsm6dsr_from_fs4000dps_to_mdps(1);
        default:
            return lsm6dsr_from_fs250dps_to_mdps(1);
    }
}

static float lsm6dsr_accel_from_raw(const lsm6dsr_device_t *dev, int16_t raw)
{
    switch (dev->config.accel_range) {
        case LSM6DSR_2g:
            return lsm6dsr_from_fs2g_to_mg(raw);
        case LSM6DSR_4g:
            return lsm6dsr_from_fs4g_to_mg(raw);
        case LSM6DSR_8g:
            return lsm6dsr_from_fs8g_to_mg(raw);
        case LSM6DSR_16g:
            return lsm6dsr_from_fs16g_to_mg(raw);
        default:
            return lsm6dsr_from_fs4g_to_mg(raw);
    }
}

static float lsm6dsr_gyro_from_raw(const lsm6dsr_device_t *dev, int16_t raw)
{
    switch (dev->config.gyro_range) {
        case LSM6DSR_125dps:
            return lsm6dsr_from_fs125dps_to_mdps(raw);
        case LSM6DSR_250dps:
            return lsm6dsr_from_fs250dps_to_mdps(raw);
        case LSM6DSR_500dps:
            return lsm6dsr_from_fs500dps_to_mdps(raw);
        case LSM6DSR_1000dps:
            return lsm6dsr_from_fs1000dps_to_mdps(raw);
        case LSM6DSR_2000dps:
            return lsm6dsr_from_fs2000dps_to_mdps(raw);
        case LSM6DSR_4000dps:
            return lsm6dsr_from_fs4000dps_to_mdps(raw);
        default:
            return lsm6dsr_from_fs250dps_to_mdps(raw);
    }
}

static esp_err_t lsm6dsr_calibrate_bias(lsm6dsr_device_t *dev)
{
    const int sample_count = 64;
    float sum_gyro[3] = {0.0f};

    vTaskDelay(pdMS_TO_TICKS(50));

    for (int i = 0; i < sample_count; ++i) {
        lsm6dsr_raw_sample_t raw = {0};
        ESP_RETURN_ON_ERROR(lsm6dsr_read_raw(dev, &raw), TAG, "calibration read failed");

        for (int axis = 0; axis < 3; ++axis) {
            float gyro = lsm6dsr_gyro_from_raw(dev, raw.gyro[axis]);
            sum_gyro[axis] += gyro;
        }
    }

    float avg_gyro[3];
    for (int axis = 0; axis < 3; ++axis) {
        avg_gyro[axis] = sum_gyro[axis] / sample_count;
        dev->gyro_bias_mdps[axis] = avg_gyro[axis];
    }
    dev->gyro_bias_ready = true;

    return ESP_OK;
}

static int32_t lsm6dsr_spi_read(void *handle, uint8_t reg, uint8_t *data, uint16_t len)
{
    lsm6dsr_device_t *dev = (lsm6dsr_device_t *)handle;
    if (dev == NULL || data == NULL || len == 0) {
        return ESP_ERR_INVALID_ARG;
    }

    uint8_t addr = reg | 0x80U;
    if (len > 1) {
        addr |= 0x40U;
    }

    uint8_t tx_buffer[1 + len];
    uint8_t rx_buffer[1 + len];
    memset(tx_buffer, 0, sizeof(tx_buffer));
    tx_buffer[0] = addr;

    spi_transaction_t t = {
        .length = (len + 1) * 8,
        .tx_buffer = tx_buffer,
        .rx_buffer = rx_buffer,
    };

    esp_err_t err = spi_device_polling_transmit(dev->spi_handle, &t);
    if (err != ESP_OK) {
        return err;
    }

    memcpy(data, &rx_buffer[1], len);
    return ESP_OK;
}

static int32_t lsm6dsr_spi_write(void *handle, uint8_t reg, const uint8_t *data, uint16_t len)
{
    lsm6dsr_device_t *dev = (lsm6dsr_device_t *)handle;
    if (dev == NULL || data == NULL || len == 0) {
        return ESP_ERR_INVALID_ARG;
    }

    uint8_t addr = reg & ~0x80U;
    if (len > 1) {
        addr |= 0x40U;
    }

    uint8_t tx_buffer[1 + len];
    tx_buffer[0] = addr;
    memcpy(&tx_buffer[1], data, len);

    spi_transaction_t t = {
        .length = (len + 1) * 8,
        .tx_buffer = tx_buffer,
        .rx_buffer = NULL,
    };

    esp_err_t err = spi_device_polling_transmit(dev->spi_handle, &t);
    return err;
}
