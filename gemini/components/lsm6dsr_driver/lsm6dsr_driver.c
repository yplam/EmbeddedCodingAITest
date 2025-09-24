#include "lsm6dsr_driver.h"
#include "esp_log.h"
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

static const char *TAG = "LSM6DSR_DRIVER";

static int32_t platform_write(void *handle, uint8_t reg, const uint8_t *bufp, uint16_t len);
static int32_t platform_read(void *handle, uint8_t reg, uint8_t *bufp, uint16_t len);

static stmdev_ctx_t dev_ctx;

esp_err_t lsm6dsr_init(spi_device_handle_t *spi) {
    spi_bus_config_t buscfg = {
        .miso_io_num = GPIO_NUM_9,
        .mosi_io_num = GPIO_NUM_10,
        .sclk_io_num = GPIO_NUM_8,
        .quadwp_io_num = -1,
        .quadhd_io_num = -1,
        .max_transfer_sz = 32,
    };

    spi_device_interface_config_t devcfg = {
        .clock_speed_hz = 10 * 1000 * 1000, // 10 MHz
        .mode = 3,
        .spics_io_num = GPIO_NUM_4,
        .queue_size = 7,
    };

    esp_err_t ret = spi_bus_initialize(LSM6DSR_SPI_HOST, &buscfg, SPI_DMA_CH_AUTO);
    if (ret != ESP_OK) {
        printf("Failed to initialize SPI bus: %s\n", esp_err_to_name(ret));
        return ret;
    }

    ret = spi_bus_add_device(LSM6DSR_SPI_HOST, &devcfg, spi);
    if (ret != ESP_OK) {
        printf("Failed to add SPI device: %s\n", esp_err_to_name(ret));
        return ret;
    }

    dev_ctx.write_reg = platform_write;
    dev_ctx.read_reg = platform_read;
    dev_ctx.handle = spi;

    uint8_t who_am_i = 0;
    lsm6dsr_device_id_get(&dev_ctx, &who_am_i);

    if (who_am_i != LSM6DSR_ID) {
        printf("LSM6DSR not found, who_am_i = 0x%x\n", who_am_i);
        return ESP_FAIL;
    }

    lsm6dsr_reset_set(&dev_ctx, PROPERTY_ENABLE);
    uint8_t rst;
    do {
        lsm6dsr_reset_get(&dev_ctx, &rst);
    } while (rst);

    lsm6dsr_block_data_update_set(&dev_ctx, PROPERTY_ENABLE);
    lsm6dsr_xl_data_rate_set(&dev_ctx, LSM6DSR_XL_ODR_104Hz);
    lsm6dsr_gy_data_rate_set(&dev_ctx, LSM6DSR_GY_ODR_104Hz);
    lsm6dsr_xl_full_scale_set(&dev_ctx, LSM6DSR_4g);
    lsm6dsr_gy_full_scale_set(&dev_ctx, LSM6DSR_2000dps);

    return ESP_OK;
}

esp_err_t lsm6dsr_sensor_hub_init(spi_device_handle_t spi) {
    uint8_t who_am_i = 0;
    uint8_t data;
    lsm6dsr_sh_cfg_write_t cfg_write;
    lsm6dsr_sh_cfg_read_t cfg_read;
    lsm6dsr_status_master_t status;

    lsm6dsr_mem_bank_set(&dev_ctx, LSM6DSR_SENSOR_HUB_BANK);
    lsm6dsr_sh_master_set(&dev_ctx, PROPERTY_DISABLE);

    // Read WHO_AM_I from LIS3MDL
    cfg_read.slv_add = LIS3MDL_I2C_ADDRESS;
    cfg_read.slv_subadd = LIS3MDL_WHO_AM_I_REG;
    cfg_read.slv_len = 1;
    lsm6dsr_sh_slv0_cfg_read(&dev_ctx, &cfg_read);
    lsm6dsr_sh_master_set(&dev_ctx, PROPERTY_ENABLE);
    lsm6dsr_sh_write_mode_set(&dev_ctx, LSM6DSR_ONLY_FIRST_CYCLE);
    
    vTaskDelay(pdMS_TO_TICKS(20));
    
    lsm6dsr_sh_status_get(&dev_ctx, &status);
    if (status.sens_hub_endop) {
        lsm6dsr_sh_read_data_raw_get(&dev_ctx, &who_am_i, 1);
    }
    lsm6dsr_sh_master_set(&dev_ctx, PROPERTY_DISABLE);

    lsm6dsr_mem_bank_set(&dev_ctx, LSM6DSR_USER_BANK);

    if (who_am_i != 0x3D) { // LIS3MDL_WHO_AM_I
        printf("LIS3MDL not found, who_am_i = 0x%x\n", who_am_i);
        return ESP_FAIL;
    }

    lsm6dsr_mem_bank_set(&dev_ctx, LSM6DSR_SENSOR_HUB_BANK);

    // Configure LIS3MDL
    cfg_write.slv0_add = LIS3MDL_I2C_ADDRESS;
    
    data = 0x70; // OM = 11 (high performance), ODR = 100 (10 Hz)
    cfg_write.slv0_subadd = LIS3MDL_CTRL_REG1;
    cfg_write.slv0_data = data;
    lsm6dsr_sh_cfg_write(&dev_ctx, &cfg_write);

    data = 0x00; // FS = 00 (+/- 4 gauss)
    cfg_write.slv0_subadd = LIS3MDL_CTRL_REG2;
    cfg_write.slv0_data = data;
    lsm6dsr_sh_cfg_write(&dev_ctx, &cfg_write);

    data = 0x00; // MD = 00 (continuous conversion)
    cfg_write.slv0_subadd = LIS3MDL_CTRL_REG3;
    cfg_write.slv0_data = data;
    lsm6dsr_sh_cfg_write(&dev_ctx, &cfg_write);

    data = 0x0C; // OMZ = 11 (high performance)
    cfg_write.slv0_subadd = LIS3MDL_CTRL_REG4;
    cfg_write.slv0_data = data;
    lsm6dsr_sh_cfg_write(&dev_ctx, &cfg_write);

    // Configure sensor hub to read magnetometer continuously
    cfg_read.slv_add = LIS3MDL_I2C_ADDRESS;
    cfg_read.slv_subadd = LIS3MDL_OUT_X_L | 0x80; // set MSb for auto-increment
    cfg_read.slv_len = 6;
    lsm6dsr_sh_slv0_cfg_read(&dev_ctx, &cfg_read);

    lsm6dsr_sh_slave_connected_set(&dev_ctx, LSM6DSR_SLV_0);
    lsm6dsr_sh_master_set(&dev_ctx, PROPERTY_ENABLE);
    lsm6dsr_sh_write_mode_set(&dev_ctx, LSM6DSR_EACH_SH_CYCLE);

    lsm6dsr_mem_bank_set(&dev_ctx, LSM6DSR_USER_BANK);

    return ESP_OK;
}

esp_err_t lsm6dsr_read_acc(spi_device_handle_t spi, sensor_data_t *acc_data) {
    int16_t data_raw[3];
    lsm6dsr_acceleration_raw_get(&dev_ctx, data_raw);
    acc_data->x = data_raw[0];
    acc_data->y = data_raw[1];
    acc_data->z = data_raw[2];
    return ESP_OK;
}

esp_err_t lsm6dsr_read_gyro(spi_device_handle_t spi, sensor_data_t *gyro_data) {
    int16_t data_raw[3];
    lsm6dsr_angular_rate_raw_get(&dev_ctx, data_raw);
    gyro_data->x = data_raw[0];
    gyro_data->y = data_raw[1];
    gyro_data->z = data_raw[2];
    return ESP_OK;
}

esp_err_t lsm6dsr_read_mag(spi_device_handle_t spi, sensor_data_t *mag_data) {
    uint8_t data_raw[6];
    lsm6dsr_sh_read_data_raw_get(&dev_ctx, data_raw, 6);
    mag_data->x = (int16_t)(data_raw[1] << 8 | data_raw[0]);
    mag_data->y = (int16_t)(data_raw[3] << 8 | data_raw[2]);
    mag_data->z = (int16_t)(data_raw[5] << 8 | data_raw[4]);
    return ESP_OK;
}

static int32_t platform_write(void *handle, uint8_t reg, const uint8_t *bufp, uint16_t len) {
    spi_device_handle_t spi = *(spi_device_handle_t*)handle;
    spi_transaction_t t;
    memset(&t, 0, sizeof(t));
    t.addr = reg;
    t.length = len * 8;
    t.tx_buffer = bufp;
    return spi_device_transmit(spi, &t);
}

static int32_t platform_read(void *handle, uint8_t reg, uint8_t *bufp, uint16_t len) {
    spi_device_handle_t spi = *(spi_device_handle_t*)handle;
    spi_transaction_t t;
    memset(&t, 0, sizeof(t));
    t.addr = reg | 0x80;
    t.length = len * 8;
    t.rxlength = len * 8;
    t.rx_buffer = bufp;
    return spi_device_transmit(spi, &t);
}
