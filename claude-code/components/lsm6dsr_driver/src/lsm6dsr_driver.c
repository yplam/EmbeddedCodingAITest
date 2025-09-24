/**
 * @file lsm6dsr_driver.c
 * @brief High-level LSM6DSR driver implementation
 */

#include "lsm6dsr_driver.h"
#include "esp_log.h"
#include <math.h>

static const char *TAG = "LSM6DSR_Driver";

// LSM6DSR WHO_AM_I value
#define LSM6DSR_WHO_AM_I_VAL    0x6B

// LIS3MDLTR I2C address and registers
#define LIS3MDLTR_I2C_ADDR      0x1E  // Standard LIS3MDLTR I2C address
#define LIS3MDLTR_WHO_AM_I_REG  0x0F
#define LIS3MDLTR_WHO_AM_I_VAL  0x3D
#define LIS3MDLTR_CTRL_REG1     0x20
#define LIS3MDLTR_CTRL_REG2     0x21
#define LIS3MDLTR_CTRL_REG3     0x22
#define LIS3MDLTR_OUT_X_L       0x28

// Use existing defines from lsm6dsr_reg.h
// LSM6DSR_FUNC_CFG_ACCESS, LSM6DSR_SENSOR_HUB_*, LSM6DSR_MASTER_CONFIG are already defined

// Scale factors for different full scale settings
static const float accel_scale_factors[] = {
    0.061f,   // ±2g  -> 0.061 mg/LSB
    0.122f,   // ±4g  -> 0.122 mg/LSB
    0.244f,   // ±8g  -> 0.244 mg/LSB
    0.488f    // ±16g -> 0.488 mg/LSB
};

static const float gyro_scale_factors[] = {
    4.375f,   // ±125dps  -> 4.375 mdps/LSB
    8.75f,    // ±250dps  -> 8.75 mdps/LSB
    17.5f,    // ±500dps  -> 17.5 mdps/LSB
    35.0f,    // ±1000dps -> 35.0 mdps/LSB
    70.0f     // ±2000dps -> 70.0 mdps/LSB
};

static const int gyro_fs_map[] = {1, 0, 2, -1, 4, -1, 6}; // Maps our enum to register values

esp_err_t lsm6dsr_init(lsm6dsr_handle_t *handle, const lsm6dsr_platform_config_t *config)
{
    esp_err_t ret;
    uint8_t device_id;

    if (handle == NULL || config == NULL) {
        return ESP_ERR_INVALID_ARG;
    }

    // Initialize platform
    ret = lsm6dsr_platform_init(config);
    if (ret != ESP_OK) {
        return ret;
    }

    // Store configuration
    handle->config = *config;

    // Initialize STM driver context
    handle->ctx.write_reg = lsm6dsr_platform_write;
    handle->ctx.read_reg = lsm6dsr_platform_read;
    handle->ctx.mdelay = lsm6dsr_platform_delay;
    handle->ctx.handle = NULL;

    // Check device ID
    if (lsm6dsr_device_id_get(&handle->ctx, &device_id) != 0) {
        ESP_LOGE(TAG, "Failed to read device ID");
        lsm6dsr_platform_deinit(config->spi_host);
        return ESP_ERR_NOT_FOUND;
    }

    if (device_id != LSM6DSR_WHO_AM_I_VAL) {
        ESP_LOGE(TAG, "Invalid device ID: 0x%02X, expected: 0x%02X", device_id, LSM6DSR_WHO_AM_I_VAL);
        lsm6dsr_platform_deinit(config->spi_host);
        return ESP_ERR_INVALID_RESPONSE;
    }

    // Perform software reset
    if (lsm6dsr_reset_set(&handle->ctx, PROPERTY_ENABLE) != 0) {
        ESP_LOGE(TAG, "Failed to perform software reset");
        lsm6dsr_platform_deinit(config->spi_host);
        return ESP_FAIL;
    }

    // Wait for reset completion
    uint8_t rst_val = 1;
    while (rst_val && (lsm6dsr_reset_get(&handle->ctx, &rst_val) == 0)) {
        lsm6dsr_platform_delay(10);
    }

    // Enable auto-increment for multi-byte reads
    if (lsm6dsr_auto_increment_set(&handle->ctx, PROPERTY_ENABLE) != 0) {
        ESP_LOGE(TAG, "Failed to enable auto-increment");
        lsm6dsr_platform_deinit(config->spi_host);
        return ESP_FAIL;
    }

    // Enable block data update
    if (lsm6dsr_block_data_update_set(&handle->ctx, PROPERTY_ENABLE) != 0) {
        ESP_LOGE(TAG, "Failed to enable block data update");
        lsm6dsr_platform_deinit(config->spi_host);
        return ESP_FAIL;
    }

    // Initialize with default values
    handle->accel_fs = LSM6DSR_ACCEL_FS_2G;
    handle->gyro_fs = LSM6DSR_GYRO_FS_250DPS;
    handle->accel_scale_factor = accel_scale_factors[LSM6DSR_ACCEL_FS_2G];
    handle->gyro_scale_factor = gyro_scale_factors[1]; // 250dps index
    handle->sensor_hub_enabled = false;

    ESP_LOGI(TAG, "LSM6DSR initialized successfully (ID: 0x%02X)", device_id);
    return ESP_OK;
}

esp_err_t lsm6dsr_deinit(lsm6dsr_handle_t *handle)
{
    if (handle == NULL) {
        return ESP_ERR_INVALID_ARG;
    }

    return lsm6dsr_platform_deinit(handle->config.spi_host);
}

esp_err_t lsm6dsr_config_accel(lsm6dsr_handle_t *handle, lsm6dsr_accel_fs_t fs, lsm6dsr_odr_t odr)
{
    if (handle == NULL) {
        return ESP_ERR_INVALID_ARG;
    }

    // Set full scale
    if (lsm6dsr_xl_full_scale_set(&handle->ctx, (lsm6dsr_fs_xl_t)fs) != 0) {
        ESP_LOGE(TAG, "Failed to set accelerometer full scale");
        return ESP_FAIL;
    }

    // Set output data rate
    if (lsm6dsr_xl_data_rate_set(&handle->ctx, (lsm6dsr_odr_xl_t)odr) != 0) {
        ESP_LOGE(TAG, "Failed to set accelerometer ODR");
        return ESP_FAIL;
    }

    // Update handle
    handle->accel_fs = fs;
    handle->accel_scale_factor = accel_scale_factors[fs];

    ESP_LOGI(TAG, "Accelerometer configured: FS=%d, ODR=%d", fs, odr);
    return ESP_OK;
}

esp_err_t lsm6dsr_config_gyro(lsm6dsr_handle_t *handle, lsm6dsr_gyro_fs_t fs, lsm6dsr_odr_t odr)
{
    if (handle == NULL) {
        return ESP_ERR_INVALID_ARG;
    }

    if (fs >= sizeof(gyro_fs_map)/sizeof(gyro_fs_map[0]) || gyro_fs_map[fs] < 0) {
        return ESP_ERR_INVALID_ARG;
    }

    // Set full scale
    if (lsm6dsr_gy_full_scale_set(&handle->ctx, (lsm6dsr_fs_g_t)gyro_fs_map[fs]) != 0) {
        ESP_LOGE(TAG, "Failed to set gyroscope full scale");
        return ESP_FAIL;
    }

    // Set output data rate
    if (lsm6dsr_gy_data_rate_set(&handle->ctx, (lsm6dsr_odr_g_t)odr) != 0) {
        ESP_LOGE(TAG, "Failed to set gyroscope ODR");
        return ESP_FAIL;
    }

    // Update handle
    handle->gyro_fs = fs;
    handle->gyro_scale_factor = gyro_scale_factors[fs];

    ESP_LOGI(TAG, "Gyroscope configured: FS=%d, ODR=%d", fs, odr);
    return ESP_OK;
}

esp_err_t lsm6dsr_data_ready(lsm6dsr_handle_t *handle, bool *accel_ready, bool *gyro_ready)
{
    if (handle == NULL || accel_ready == NULL || gyro_ready == NULL) {
        return ESP_ERR_INVALID_ARG;
    }

    uint8_t drdy_xl, drdy_g;

    if (lsm6dsr_xl_flag_data_ready_get(&handle->ctx, &drdy_xl) != 0) {
        return ESP_FAIL;
    }

    if (lsm6dsr_gy_flag_data_ready_get(&handle->ctx, &drdy_g) != 0) {
        return ESP_FAIL;
    }

    *accel_ready = (drdy_xl != 0);
    *gyro_ready = (drdy_g != 0);

    return ESP_OK;
}

esp_err_t lsm6dsr_read_imu(lsm6dsr_handle_t *handle, lsm6dsr_imu_data_t *data)
{
    if (handle == NULL || data == NULL) {
        return ESP_ERR_INVALID_ARG;
    }

    int16_t raw_accel[3], raw_gyro[3], raw_temp;

    // Read raw accelerometer data
    if (lsm6dsr_acceleration_raw_get(&handle->ctx, raw_accel) != 0) {
        ESP_LOGE(TAG, "Failed to read accelerometer data");
        return ESP_FAIL;
    }

    // Read raw gyroscope data
    if (lsm6dsr_angular_rate_raw_get(&handle->ctx, raw_gyro) != 0) {
        ESP_LOGE(TAG, "Failed to read gyroscope data");
        return ESP_FAIL;
    }

    // Read raw temperature data
    if (lsm6dsr_temperature_raw_get(&handle->ctx, &raw_temp) != 0) {
        ESP_LOGE(TAG, "Failed to read temperature data");
        return ESP_FAIL;
    }

    // Convert to physical units
    for (int i = 0; i < 3; i++) {
        data->accel_mg[i] = (float)raw_accel[i] * handle->accel_scale_factor;
        data->gyro_mdps[i] = (float)raw_gyro[i] * handle->gyro_scale_factor;
    }

    // Convert temperature (LSB = 1/256 °C, 0 LSB = 25°C)
    data->temp_celsius = 25.0f + ((float)raw_temp / 256.0f);

    return ESP_OK;
}

static esp_err_t lsm6dsr_detect_magnetometer(lsm6dsr_handle_t *handle, uint8_t *detected_addr)
{
    uint8_t possible_addresses[] = {0x1C, 0x1E}; // Try both common LIS3MDLTR addresses
    uint8_t who_am_i_value = 0;

    // Enable access to sensor hub registers
    uint8_t func_cfg_enable = 0x40;
    if (lsm6dsr_write_reg(&handle->ctx, LSM6DSR_FUNC_CFG_ACCESS, &func_cfg_enable, 1) != 0) {
        ESP_LOGE(TAG, "Failed to enable access to sensor hub registers during detection");
        return ESP_FAIL;
    }

    for (int i = 0; i < sizeof(possible_addresses); i++) {
        uint8_t test_addr = possible_addresses[i];
        ESP_LOGI(TAG, "Testing magnetometer at I2C address 0x%02X", test_addr);

        // Reset master config
        uint8_t master_config = 0x00;
        if (lsm6dsr_write_reg(&handle->ctx, 0x14, &master_config, 1) != 0) { // MASTER_CONFIG
            ESP_LOGW(TAG, "Failed to reset master config at 0x%02X", test_addr);
            continue;
        }

        // Enable pull-ups
        master_config = 0x08;
        if (lsm6dsr_write_reg(&handle->ctx, 0x14, &master_config, 1) != 0) { // MASTER_CONFIG
            ESP_LOGW(TAG, "Failed to enable pull-ups at 0x%02X", test_addr);
            continue;
        }

        // Configure slave 0 for WHO_AM_I read
        uint8_t slv0_addr = (test_addr << 1) | 0x01; // Read operation
        if (lsm6dsr_write_reg(&handle->ctx, 0x15, &slv0_addr, 1) != 0) { // SLV0_ADD
            ESP_LOGW(TAG, "Failed to set slave address at 0x%02X", test_addr);
            continue;
        }

        uint8_t slv0_subadd = LIS3MDLTR_WHO_AM_I_REG;
        if (lsm6dsr_write_reg(&handle->ctx, 0x16, &slv0_subadd, 1) != 0) { // SLV0_SUBADD
            ESP_LOGW(TAG, "Failed to set slave subaddress at 0x%02X", test_addr);
            continue;
        }

        uint8_t slv0_config = 0x01; // Read 1 byte
        if (lsm6dsr_write_reg(&handle->ctx, 0x17, &slv0_config, 1) != 0) { // SLV0_CONFIG
            ESP_LOGW(TAG, "Failed to set slave config at 0x%02X", test_addr);
            continue;
        }

        // Enable master operation
        master_config = 0x0C; // MASTER_ON=1, SHUB_PU_EN=1
        if (lsm6dsr_write_reg(&handle->ctx, 0x14, &master_config, 1) != 0) { // MASTER_CONFIG
            ESP_LOGW(TAG, "Failed to enable master at 0x%02X", test_addr);
            continue;
        }

        // Wait for sensor hub operation to complete
        lsm6dsr_platform_delay(100);

        // Read the WHO_AM_I value from sensor hub
        if (lsm6dsr_read_reg(&handle->ctx, 0x02, &who_am_i_value, 1) == 0) { // SENSOR_HUB_1
            ESP_LOGI(TAG, "Read WHO_AM_I = 0x%02X from address 0x%02X", who_am_i_value, test_addr);

            if (who_am_i_value == LIS3MDLTR_WHO_AM_I_VAL) {
                *detected_addr = test_addr;
                ESP_LOGI(TAG, "LIS3MDLTR detected at address 0x%02X", test_addr);

                // Disable access to sensor hub registers
                uint8_t func_cfg_disable = 0x00;
                lsm6dsr_write_reg(&handle->ctx, LSM6DSR_FUNC_CFG_ACCESS, &func_cfg_disable, 1);
                return ESP_OK;
            }
        } else {
            ESP_LOGW(TAG, "Failed to read WHO_AM_I from address 0x%02X", test_addr);
        }

        // Disable master before trying next address
        master_config = 0x08; // Keep pull-ups, disable master
        lsm6dsr_write_reg(&handle->ctx, 0x14, &master_config, 1);
        lsm6dsr_platform_delay(10);
    }

    // Disable access to sensor hub registers
    uint8_t func_cfg_disable = 0x00;
    lsm6dsr_write_reg(&handle->ctx, LSM6DSR_FUNC_CFG_ACCESS, &func_cfg_disable, 1);

    ESP_LOGE(TAG, "LIS3MDLTR not detected at any address. Last WHO_AM_I read: 0x%02X (expected: 0x%02X)",
             who_am_i_value, LIS3MDLTR_WHO_AM_I_VAL);
    return ESP_ERR_NOT_FOUND;
}

esp_err_t lsm6dsr_sensor_hub_init(lsm6dsr_handle_t *handle)
{
    if (handle == NULL) {
        return ESP_ERR_INVALID_ARG;
    }

    ESP_LOGI(TAG, "Initializing sensor hub for magnetometer");

    // Step 1: Detect magnetometer and get its actual I2C address
    uint8_t detected_mag_addr = 0;
    esp_err_t detect_result = lsm6dsr_detect_magnetometer(handle, &detected_mag_addr);
    if (detect_result != ESP_OK) {
        ESP_LOGE(TAG, "Magnetometer detection failed");
        return detect_result;
    }

    ESP_LOGI(TAG, "Using magnetometer at detected address 0x%02X", detected_mag_addr);

    // Step 2: Enable access to sensor hub registers for configuration
    uint8_t func_cfg_enable = 0x40;
    if (lsm6dsr_write_reg(&handle->ctx, LSM6DSR_FUNC_CFG_ACCESS, &func_cfg_enable, 1) != 0) {
        ESP_LOGE(TAG, "Failed to enable access to sensor hub registers");
        return ESP_FAIL;
    }

    // Step 3: Configure magnetometer via sensor hub using direct register writes
    // Configure for CTRL_REG2 soft reset
    uint8_t slv0_addr = (detected_mag_addr << 1) & 0xFE; // Write operation
    if (lsm6dsr_write_reg(&handle->ctx, 0x15, &slv0_addr, 1) != 0) { // SLV0_ADD
        ESP_LOGE(TAG, "Failed to set slave address for write");
        return ESP_FAIL;
    }

    uint8_t slv0_subadd = LIS3MDLTR_CTRL_REG2;
    if (lsm6dsr_write_reg(&handle->ctx, 0x16, &slv0_subadd, 1) != 0) { // SLV0_SUBADD
        ESP_LOGE(TAG, "Failed to set CTRL_REG2 subaddress");
        return ESP_FAIL;
    }

    uint8_t write_data = 0x04; // Soft reset
    if (lsm6dsr_write_reg(&handle->ctx, 0x21, &write_data, 1) != 0) { // DATAWRITE_SLV0
        ESP_LOGE(TAG, "Failed to set soft reset data");
        return ESP_FAIL;
    }

    uint8_t slv0_config = 0x00; // Write operation
    if (lsm6dsr_write_reg(&handle->ctx, 0x17, &slv0_config, 1) != 0) { // SLV0_CONFIG
        ESP_LOGE(TAG, "Failed to configure write operation");
        return ESP_FAIL;
    }

    // Enable master to perform write
    uint8_t master_config = 0x0C; // MASTER_ON=1, SHUB_PU_EN=1
    if (lsm6dsr_write_reg(&handle->ctx, 0x14, &master_config, 1) != 0) { // MASTER_CONFIG
        ESP_LOGE(TAG, "Failed to enable master for soft reset");
        return ESP_FAIL;
    }

    lsm6dsr_platform_delay(50);

    // Configure CTRL_REG3: Continuous conversion mode
    slv0_subadd = LIS3MDLTR_CTRL_REG3;
    if (lsm6dsr_write_reg(&handle->ctx, 0x16, &slv0_subadd, 1) != 0) {
        ESP_LOGE(TAG, "Failed to set CTRL_REG3 subaddress");
        return ESP_FAIL;
    }

    write_data = 0x00; // Continuous mode
    if (lsm6dsr_write_reg(&handle->ctx, 0x21, &write_data, 1) != 0) {
        ESP_LOGE(TAG, "Failed to set continuous mode data");
        return ESP_FAIL;
    }

    lsm6dsr_platform_delay(10);

    // Configure CTRL_REG1: Temperature enabled, high performance, 20Hz ODR
    slv0_subadd = LIS3MDLTR_CTRL_REG1;
    if (lsm6dsr_write_reg(&handle->ctx, 0x16, &slv0_subadd, 1) != 0) {
        ESP_LOGE(TAG, "Failed to set CTRL_REG1 subaddress");
        return ESP_FAIL;
    }

    write_data = 0x9C; // TEMP_EN=1, OM[1:0]=11, DO[2:0]=101 (20Hz)
    if (lsm6dsr_write_reg(&handle->ctx, 0x21, &write_data, 1) != 0) {
        ESP_LOGE(TAG, "Failed to set CTRL_REG1 data");
        return ESP_FAIL;
    }

    lsm6dsr_platform_delay(10);

    // Configure CTRL_REG2: ±4 gauss full scale
    slv0_subadd = LIS3MDLTR_CTRL_REG2;
    if (lsm6dsr_write_reg(&handle->ctx, 0x16, &slv0_subadd, 1) != 0) {
        ESP_LOGE(TAG, "Failed to set CTRL_REG2 subaddress for scale");
        return ESP_FAIL;
    }

    write_data = 0x00; // ±4 gauss
    if (lsm6dsr_write_reg(&handle->ctx, 0x21, &write_data, 1) != 0) {
        ESP_LOGE(TAG, "Failed to set CTRL_REG2 scale data");
        return ESP_FAIL;
    }

    lsm6dsr_platform_delay(10);

    // Step 4: Configure sensor hub to continuously read magnetometer data
    slv0_addr = (detected_mag_addr << 1) | 0x01; // Read operation
    if (lsm6dsr_write_reg(&handle->ctx, 0x15, &slv0_addr, 1) != 0) { // SLV0_ADD
        ESP_LOGE(TAG, "Failed to set slave address for read");
        return ESP_FAIL;
    }

    slv0_subadd = LIS3MDLTR_OUT_X_L;
    if (lsm6dsr_write_reg(&handle->ctx, 0x16, &slv0_subadd, 1) != 0) { // SLV0_SUBADD
        ESP_LOGE(TAG, "Failed to set output register subaddress");
        return ESP_FAIL;
    }

    slv0_config = 0x06; // Read 6 bytes
    if (lsm6dsr_write_reg(&handle->ctx, 0x17, &slv0_config, 1) != 0) { // SLV0_CONFIG
        ESP_LOGE(TAG, "Failed to configure continuous read");
        return ESP_FAIL;
    }

    // Step 5: Disable access to sensor hub registers
    uint8_t func_cfg_disable = 0x00;
    if (lsm6dsr_write_reg(&handle->ctx, LSM6DSR_FUNC_CFG_ACCESS, &func_cfg_disable, 1) != 0) {
        ESP_LOGE(TAG, "Failed to disable access to sensor hub registers");
        return ESP_FAIL;
    }

    handle->sensor_hub_enabled = true;
    ESP_LOGI(TAG, "Sensor hub initialized successfully with magnetometer at 0x%02X", detected_mag_addr);

    // Test read to verify functionality
    lsm6dsr_platform_delay(100); // Wait for first data cycle
    uint8_t test_data[6] = {0};

    // Re-enable access to read sensor hub data
    if (lsm6dsr_write_reg(&handle->ctx, LSM6DSR_FUNC_CFG_ACCESS, &func_cfg_enable, 1) == 0) {
        if (lsm6dsr_read_reg(&handle->ctx, 0x02, test_data, 6) == 0) { // SENSOR_HUB_1
            ESP_LOGI(TAG, "Sensor hub test read successful: 0x%02X 0x%02X 0x%02X 0x%02X 0x%02X 0x%02X",
                     test_data[0], test_data[1], test_data[2], test_data[3], test_data[4], test_data[5]);
        } else {
            ESP_LOGW(TAG, "Sensor hub test read failed");
        }
        lsm6dsr_write_reg(&handle->ctx, LSM6DSR_FUNC_CFG_ACCESS, &func_cfg_disable, 1);
    }

    return ESP_OK;
}

esp_err_t lsm6dsr_read_magnetometer(lsm6dsr_handle_t *handle, lsm6dsr_mag_data_t *mag_data)
{
    if (handle == NULL || mag_data == NULL) {
        return ESP_ERR_INVALID_ARG;
    }

    if (!handle->sensor_hub_enabled) {
        ESP_LOGE(TAG, "Sensor hub not initialized");
        return ESP_ERR_INVALID_STATE;
    }

    uint8_t mag_raw[6] = {0};

    // Enable access to sensor hub registers
    uint8_t func_cfg_enable = 0x40;
    if (lsm6dsr_write_reg(&handle->ctx, LSM6DSR_FUNC_CFG_ACCESS, &func_cfg_enable, 1) != 0) {
        ESP_LOGE(TAG, "Failed to enable access to sensor hub registers");
        return ESP_FAIL;
    }

    // Read sensor hub data (6 bytes for X, Y, Z magnetometer data)
    if (lsm6dsr_read_reg(&handle->ctx, 0x02, mag_raw, 6) != 0) { // SENSOR_HUB_1
        ESP_LOGE(TAG, "Failed to read sensor hub data");
        // Disable access before returning
        uint8_t func_cfg_disable = 0x00;
        lsm6dsr_write_reg(&handle->ctx, LSM6DSR_FUNC_CFG_ACCESS, &func_cfg_disable, 1);
        return ESP_FAIL;
    }

    // Disable access to sensor hub registers
    uint8_t func_cfg_disable = 0x00;
    lsm6dsr_write_reg(&handle->ctx, LSM6DSR_FUNC_CFG_ACCESS, &func_cfg_disable, 1);

    // Convert to 16-bit signed values (little-endian format)
    int16_t mag_raw_int[3];
    mag_raw_int[0] = (int16_t)((mag_raw[1] << 8) | mag_raw[0]); // X
    mag_raw_int[1] = (int16_t)((mag_raw[3] << 8) | mag_raw[2]); // Y
    mag_raw_int[2] = (int16_t)((mag_raw[5] << 8) | mag_raw[4]); // Z

    // Convert to mGauss (LIS3MDLTR: ±4 gauss range, sensitivity = 6842 LSB/gauss)
    // Scale factor = 1000 mGauss/gauss / 6842 LSB/gauss = 0.146 mGauss/LSB
    const float mag_scale = 0.146f;
    for (int i = 0; i < 3; i++) {
        mag_data->mag_mgauss[i] = (float)mag_raw_int[i] * mag_scale;
    }

    mag_data->data_ready = true;

    return ESP_OK;
}

esp_err_t lsm6dsr_get_device_id(lsm6dsr_handle_t *handle, uint8_t *device_id)
{
    if (handle == NULL || device_id == NULL) {
        return ESP_ERR_INVALID_ARG;
    }

    if (lsm6dsr_device_id_get(&handle->ctx, device_id) != 0) {
        return ESP_FAIL;
    }

    return ESP_OK;
}

esp_err_t lsm6dsr_software_reset(lsm6dsr_handle_t *handle)
{
    if (handle == NULL) {
        return ESP_ERR_INVALID_ARG;
    }

    if (lsm6dsr_reset_set(&handle->ctx, PROPERTY_ENABLE) != 0) {
        return ESP_FAIL;
    }

    // Wait for reset completion
    uint8_t rst_val = 1;
    int timeout = 100; // 100ms timeout
    while (rst_val && timeout > 0) {
        if (lsm6dsr_reset_get(&handle->ctx, &rst_val) != 0) {
            return ESP_FAIL;
        }
        lsm6dsr_platform_delay(1);
        timeout--;
    }

    if (timeout == 0) {
        ESP_LOGE(TAG, "Software reset timeout");
        return ESP_ERR_TIMEOUT;
    }

    return ESP_OK;
}