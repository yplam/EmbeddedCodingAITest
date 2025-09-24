#include <stdio.h>
#include <string.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_err.h"
#include "esp_log.h"
#include "esp_timer.h"
#include "lsm6dsr_driver.h"
#include "sdkconfig.h"

#define STREAM_BUFFER_SIZE 160

#if CONFIG_LSM6DSR_STREAM_HZ <= 0
#error "CONFIG_LSM6DSR_STREAM_HZ must be greater than zero"
#endif

static void stream_samples(lsm6dsr_device_t *imu)
{
    const int64_t period_us = 1000000LL / CONFIG_LSM6DSR_STREAM_HZ;
    const int64_t tick_us = 1000000LL / configTICK_RATE_HZ;
    int64_t next_sample = esp_timer_get_time();
    char line[STREAM_BUFFER_SIZE];

    while (true) {
        lsm6dsr_sample_t sample;
        if (lsm6dsr_read_sample(imu, &sample) == ESP_OK) {
            int len = snprintf(line, sizeof(line),
                               "%.3f %.3f %.3f,%.3f %.3f %.3f,%.1f %.1f %.1f\n",
                               sample.accel_mg[0] / 1000.0f,
                               sample.accel_mg[1] / 1000.0f,
                               sample.accel_mg[2] / 1000.0f,
                               sample.gyro_mdps[0] / 1000.0f,
                               sample.gyro_mdps[1] / 1000.0f,
                               sample.gyro_mdps[2] / 1000.0f,
                               sample.mag_mgauss[0],
                               sample.mag_mgauss[1],
                               sample.mag_mgauss[2]);
            if (len > 0) {
                printf("%s", line);
            }
        }

        next_sample += period_us;
        const int64_t now = esp_timer_get_time();
        int64_t delay_us = next_sample - now;
        if (delay_us > 0) {
            TickType_t delay_ticks = (TickType_t)(delay_us / tick_us);
            if (delay_ticks == 0) {
                delay_ticks = 1;
            }
            vTaskDelay(delay_ticks);
        } else {
            taskYIELD();
            next_sample = now;
        }
    }
}

void app_main(void)
{
    esp_log_level_set("*", ESP_LOG_NONE);

    lsm6dsr_device_t imu;
    const lsm6dsr_config_t imu_cfg = {
        .spi = {
            .host = SPI2_HOST,
            .clock_speed_hz = LSM6DSR_SPI_DEFAULT_CLOCK_HZ,
            .sclk_io_num = GPIO_NUM_8,
            .mosi_io_num = GPIO_NUM_10,
            .miso_io_num = GPIO_NUM_9,
            .cs_io_num = GPIO_NUM_4,
            .dma_channel = SPI_DMA_CH_AUTO,
        },
        .accel_range = LSM6DSR_2g,
        .accel_odr = LSM6DSR_XL_ODR_104Hz,
        .gyro_range = LSM6DSR_250dps,
        .gyro_odr = LSM6DSR_GY_ODR_104Hz,
        .sensorhub = {
            .enable = true,
            .use_internal_pullups = true,
            .i2c_address = LIS3MDLTR_DEFAULT_I2C_ADDR,
            .update_rate = LSM6DSR_SH_ODR_104Hz,
        },
    };

    ESP_ERROR_CHECK(lsm6dsr_init(&imu, &imu_cfg));

    stream_samples(&imu);
}
