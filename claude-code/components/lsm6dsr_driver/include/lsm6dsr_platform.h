/**
 * @file lsm6dsr_platform.h
 * @brief ESP32-C3 platform definitions for LSM6DSR driver
 */

#ifndef LSM6DSR_PLATFORM_H
#define LSM6DSR_PLATFORM_H

#include <stdint.h>
#include <string.h>
#include "esp_err.h"
#include "driver/spi_master.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Platform configuration structure
 */
typedef struct {
    spi_host_device_t spi_host;    ///< SPI host device (SPI2_HOST recommended for ESP32-C3)
    int sclk_pin;                  ///< SPI clock pin
    int mosi_pin;                  ///< SPI MOSI pin
    int miso_pin;                  ///< SPI MISO pin
    int cs_pin;                    ///< SPI chip select pin
    uint32_t spi_freq_hz;          ///< SPI frequency in Hz (max 10MHz for LSM6DSR)
} lsm6dsr_platform_config_t;

/**
 * @brief Default platform configuration for ESP32-C3
 */
#define LSM6DSR_DEFAULT_CONFIG() {         \
    .spi_host = SPI2_HOST,                 \
    .sclk_pin = 8,                         \
    .mosi_pin = 10,                        \
    .miso_pin = 9,                         \
    .cs_pin = 4,                           \
    .spi_freq_hz = 1000000                 \
}

/**
 * @brief Initialize the platform-specific SPI interface
 *
 * @param config Platform configuration
 * @return ESP_OK on success, error code otherwise
 */
esp_err_t lsm6dsr_platform_init(const lsm6dsr_platform_config_t *config);

/**
 * @brief Deinitialize the platform interface
 *
 * @param spi_host SPI host to deinitialize
 * @return ESP_OK on success, error code otherwise
 */
esp_err_t lsm6dsr_platform_deinit(spi_host_device_t spi_host);

/**
 * @brief Write data to LSM6DSR register via SPI
 *
 * @param handle Platform handle (not used in this implementation)
 * @param reg Register address
 * @param bufp Data buffer to write
 * @param len Number of bytes to write
 * @return 0 on success, -1 on error
 */
int32_t lsm6dsr_platform_write(void *handle, uint8_t reg, const uint8_t *bufp, uint16_t len);

/**
 * @brief Read data from LSM6DSR register via SPI
 *
 * @param handle Platform handle (not used in this implementation)
 * @param reg Register address
 * @param bufp Data buffer to store read data
 * @param len Number of bytes to read
 * @return 0 on success, -1 on error
 */
int32_t lsm6dsr_platform_read(void *handle, uint8_t reg, uint8_t *bufp, uint16_t len);

/**
 * @brief Platform-specific delay function
 *
 * @param ms Delay in milliseconds
 */
void lsm6dsr_platform_delay(uint32_t ms);

#ifdef __cplusplus
}
#endif

#endif // LSM6DSR_PLATFORM_H