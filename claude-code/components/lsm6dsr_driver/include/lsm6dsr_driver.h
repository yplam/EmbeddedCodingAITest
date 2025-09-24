/**
 * @file lsm6dsr_driver.h
 * @brief High-level LSM6DSR driver API for ESP32-C3
 */

#ifndef LSM6DSR_DRIVER_H
#define LSM6DSR_DRIVER_H

#include <stdint.h>
#include <stdbool.h>
#include "esp_err.h"
#include "lsm6dsr_reg.h"
#include "lsm6dsr_platform.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief LSM6DSR accelerometer full scale values
 */
typedef enum {
    LSM6DSR_ACCEL_FS_2G  = 0, ///< ±2g full scale
    LSM6DSR_ACCEL_FS_4G  = 1, ///< ±4g full scale
    LSM6DSR_ACCEL_FS_8G  = 2, ///< ±8g full scale
    LSM6DSR_ACCEL_FS_16G = 3  ///< ±16g full scale
} lsm6dsr_accel_fs_t;

/**
 * @brief LSM6DSR gyroscope full scale values
 */
typedef enum {
    LSM6DSR_GYRO_FS_125DPS  = 1, ///< ±125 dps full scale
    LSM6DSR_GYRO_FS_250DPS  = 0, ///< ±250 dps full scale
    LSM6DSR_GYRO_FS_500DPS  = 2, ///< ±500 dps full scale
    LSM6DSR_GYRO_FS_1000DPS = 4, ///< ±1000 dps full scale
    LSM6DSR_GYRO_FS_2000DPS = 6  ///< ±2000 dps full scale
} lsm6dsr_gyro_fs_t;

/**
 * @brief LSM6DSR data rates
 */
typedef enum {
    LSM6DSR_ODR_OFF        = 0x00,
    LSM6DSR_ODR_12_5Hz     = 0x01,
    LSM6DSR_ODR_26Hz       = 0x02,
    LSM6DSR_ODR_52Hz       = 0x03,
    LSM6DSR_ODR_104Hz      = 0x04,
    LSM6DSR_ODR_208Hz      = 0x05,
    LSM6DSR_ODR_417Hz      = 0x06,
    LSM6DSR_ODR_833Hz      = 0x07,
    LSM6DSR_ODR_1667Hz     = 0x08,
    LSM6DSR_ODR_3333Hz     = 0x09,
    LSM6DSR_ODR_6667Hz     = 0x0A
} lsm6dsr_odr_t;

/**
 * @brief IMU data structure
 */
typedef struct {
    float accel_mg[3];    ///< Accelerometer data in mg [x, y, z]
    float gyro_mdps[3];   ///< Gyroscope data in mdps [x, y, z]
    float temp_celsius;   ///< Temperature in degrees Celsius
} lsm6dsr_imu_data_t;

/**
 * @brief Magnetometer data structure (from sensor hub)
 */
typedef struct {
    float mag_mgauss[3];  ///< Magnetometer data in mGauss [x, y, z]
    bool data_ready;      ///< Data ready flag
} lsm6dsr_mag_data_t;

/**
 * @brief LSM6DSR driver handle
 */
typedef struct {
    stmdev_ctx_t ctx;                    ///< STM driver context
    lsm6dsr_platform_config_t config;   ///< Platform configuration
    lsm6dsr_accel_fs_t accel_fs;        ///< Current accelerometer full scale
    lsm6dsr_gyro_fs_t gyro_fs;          ///< Current gyroscope full scale
    float accel_scale_factor;            ///< Accelerometer scale factor (mg/LSB)
    float gyro_scale_factor;             ///< Gyroscope scale factor (mdps/LSB)
    bool sensor_hub_enabled;             ///< Sensor hub status
} lsm6dsr_handle_t;

/**
 * @brief Initialize LSM6DSR driver
 *
 * @param handle Driver handle to initialize
 * @param config Platform configuration
 * @return ESP_OK on success, error code otherwise
 */
esp_err_t lsm6dsr_init(lsm6dsr_handle_t *handle, const lsm6dsr_platform_config_t *config);

/**
 * @brief Deinitialize LSM6DSR driver
 *
 * @param handle Driver handle
 * @return ESP_OK on success, error code otherwise
 */
esp_err_t lsm6dsr_deinit(lsm6dsr_handle_t *handle);

/**
 * @brief Configure accelerometer
 *
 * @param handle Driver handle
 * @param fs Full scale setting
 * @param odr Output data rate
 * @return ESP_OK on success, error code otherwise
 */
esp_err_t lsm6dsr_config_accel(lsm6dsr_handle_t *handle, lsm6dsr_accel_fs_t fs, lsm6dsr_odr_t odr);

/**
 * @brief Configure gyroscope
 *
 * @param handle Driver handle
 * @param fs Full scale setting
 * @param odr Output data rate
 * @return ESP_OK on success, error code otherwise
 */
esp_err_t lsm6dsr_config_gyro(lsm6dsr_handle_t *handle, lsm6dsr_gyro_fs_t fs, lsm6dsr_odr_t odr);

/**
 * @brief Check if IMU data is ready
 *
 * @param handle Driver handle
 * @param accel_ready Accelerometer data ready flag (output)
 * @param gyro_ready Gyroscope data ready flag (output)
 * @return ESP_OK on success, error code otherwise
 */
esp_err_t lsm6dsr_data_ready(lsm6dsr_handle_t *handle, bool *accel_ready, bool *gyro_ready);

/**
 * @brief Read IMU data
 *
 * @param handle Driver handle
 * @param data IMU data structure (output)
 * @return ESP_OK on success, error code otherwise
 */
esp_err_t lsm6dsr_read_imu(lsm6dsr_handle_t *handle, lsm6dsr_imu_data_t *data);

/**
 * @brief Initialize sensor hub for external magnetometer
 *
 * This function automatically detects the LIS3MDLTR magnetometer at either
 * I2C address 0x1C or 0x1E by reading the WHO_AM_I register via sensor hub.
 *
 * @param handle Driver handle
 * @return ESP_OK on success, error code otherwise
 */
esp_err_t lsm6dsr_sensor_hub_init(lsm6dsr_handle_t *handle);

/**
 * @brief Read magnetometer data from sensor hub
 *
 * @param handle Driver handle
 * @param mag_data Magnetometer data structure (output)
 * @return ESP_OK on success, error code otherwise
 */
esp_err_t lsm6dsr_read_magnetometer(lsm6dsr_handle_t *handle, lsm6dsr_mag_data_t *mag_data);

/**
 * @brief Get device ID
 *
 * @param handle Driver handle
 * @param device_id Device ID (output)
 * @return ESP_OK on success, error code otherwise
 */
esp_err_t lsm6dsr_get_device_id(lsm6dsr_handle_t *handle, uint8_t *device_id);

/**
 * @brief Perform software reset
 *
 * @param handle Driver handle
 * @return ESP_OK on success, error code otherwise
 */
esp_err_t lsm6dsr_software_reset(lsm6dsr_handle_t *handle);

#ifdef __cplusplus
}
#endif

#endif // LSM6DSR_DRIVER_H