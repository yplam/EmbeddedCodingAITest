/**
 * @file lsm6dsr_platform.c
 * @brief ESP32-C3 platform implementation for LSM6DSR driver
 */

#include "lsm6dsr_platform.h"
#include "driver/spi_master.h"
#include "driver/gpio.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"

static const char *TAG = "LSM6DSR_Platform";

#define LSM6DSR_SPI_READ_FLAG   0x80
#define LSM6DSR_SPI_WRITE_FLAG  0x00

static spi_device_handle_t spi_handle = NULL;

esp_err_t lsm6dsr_platform_init(const lsm6dsr_platform_config_t *config)
{
    esp_err_t ret;

    // Configure SPI bus
    spi_bus_config_t buscfg = {
        .miso_io_num = config->miso_pin,
        .mosi_io_num = config->mosi_pin,
        .sclk_io_num = config->sclk_pin,
        .quadwp_io_num = -1,
        .quadhd_io_num = -1,
        .max_transfer_sz = 32
    };

    ret = spi_bus_initialize(config->spi_host, &buscfg, SPI_DMA_CH_AUTO);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "Failed to initialize SPI bus: %s", esp_err_to_name(ret));
        return ret;
    }

    // Configure SPI device
    spi_device_interface_config_t devcfg = {
        .clock_speed_hz = config->spi_freq_hz,
        .mode = 3, // LSM6DSR uses SPI mode 3 (CPOL=1, CPHA=1)
        .spics_io_num = config->cs_pin,
        .queue_size = 1,
        .flags = 0
    };

    ret = spi_bus_add_device(config->spi_host, &devcfg, &spi_handle);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "Failed to add SPI device: %s", esp_err_to_name(ret));
        spi_bus_free(config->spi_host);
        return ret;
    }

    ESP_LOGI(TAG, "LSM6DSR platform initialized successfully");
    return ESP_OK;
}

int32_t lsm6dsr_platform_write(void *handle, uint8_t reg, const uint8_t *bufp, uint16_t len)
{
    if (spi_handle == NULL) {
        ESP_LOGE(TAG, "SPI not initialized");
        return -1;
    }

    spi_transaction_t trans = {0};
    uint8_t tx_buffer[len + 1];

    // Prepare transaction
    tx_buffer[0] = reg & ~LSM6DSR_SPI_READ_FLAG; // Write command
    memcpy(&tx_buffer[1], bufp, len);

    trans.length = (len + 1) * 8; // Total length in bits
    trans.tx_buffer = tx_buffer;
    trans.rx_buffer = NULL;

    esp_err_t ret = spi_device_transmit(spi_handle, &trans);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "SPI write failed: %s", esp_err_to_name(ret));
        return -1;
    }

    return 0;
}

int32_t lsm6dsr_platform_read(void *handle, uint8_t reg, uint8_t *bufp, uint16_t len)
{
    if (spi_handle == NULL) {
        ESP_LOGE(TAG, "SPI not initialized");
        return -1;
    }

    spi_transaction_t trans = {0};
    uint8_t tx_buffer[len + 1];
    uint8_t rx_buffer[len + 1];

    // Prepare transaction
    tx_buffer[0] = reg | LSM6DSR_SPI_READ_FLAG; // Read command
    memset(&tx_buffer[1], 0, len); // Don't care data

    trans.length = (len + 1) * 8; // Total length in bits
    trans.tx_buffer = tx_buffer;
    trans.rx_buffer = rx_buffer;

    esp_err_t ret = spi_device_transmit(spi_handle, &trans);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "SPI read failed: %s", esp_err_to_name(ret));
        return -1;
    }

    // Copy received data (skip first byte which is dummy)
    memcpy(bufp, &rx_buffer[1], len);

    return 0;
}

void lsm6dsr_platform_delay(uint32_t ms)
{
    vTaskDelay(pdMS_TO_TICKS(ms));
}

esp_err_t lsm6dsr_platform_deinit(spi_host_device_t spi_host)
{
    if (spi_handle != NULL) {
        spi_bus_remove_device(spi_handle);
        spi_handle = NULL;
    }

    return spi_bus_free(spi_host);
}