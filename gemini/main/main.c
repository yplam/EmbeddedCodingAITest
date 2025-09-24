#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "driver/usb_serial_jtag.h"
#include "lsm6dsr_driver.h"
#include "lsm6dsr_reg.h"

static const char *TAG = "lsm6dsr_app";

static spi_device_handle_t spi;

void sensor_task(void *pvParameters) {
    sensor_data_t acc_data;
    sensor_data_t gyro_data;
    sensor_data_t mag_data;

    while (1) {
        if (lsm6dsr_read_acc(spi, &acc_data) == ESP_OK &&
            lsm6dsr_read_gyro(spi, &gyro_data) == ESP_OK &&
            lsm6dsr_read_mag(spi, &mag_data) == ESP_OK) {
            printf("%d %d %d,%d %d %d,%d %d %d\n",
                   acc_data.x, acc_data.y, acc_data.z,
                   gyro_data.x, gyro_data.y, gyro_data.z,
                   mag_data.x, mag_data.y, mag_data.z);
        }
        vTaskDelay(100 / portTICK_PERIOD_MS);
    }
}

void app_main(void)
{
    // Disable default logging
    // esp_log_level_set("*", ESP_LOG_NONE);

    // Initialize USB Serial JTAG
    usb_serial_jtag_driver_config_t usb_serial_jtag_config = {
        .tx_buffer_size = 256,
        .rx_buffer_size = 256,
    };
    ESP_ERROR_CHECK(usb_serial_jtag_driver_install(&usb_serial_jtag_config));

    // Initialize LSM6DSR
    ESP_ERROR_CHECK(lsm6dsr_init(&spi));
    printf("LSM6DSR initialized\n");

    // Initialize Sensor Hub
    ESP_ERROR_CHECK(lsm6dsr_sensor_hub_init(spi));
    printf("Sensor Hub initialized\n");

    xTaskCreate(sensor_task, "sensor_task", 4096, NULL, 5, NULL);
}
