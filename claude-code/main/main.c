#include <stdio.h>
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "esp_system.h"
#include "lsm6dsr_driver.h"

static const char *TAG = "lsm6dsr_example";

// Configuration parameters
#define OUTPUT_FREQUENCY_HZ     10    // Data output frequency
#define SAMPLE_PERIOD_MS        (1000 / OUTPUT_FREQUENCY_HZ)

static lsm6dsr_handle_t sensor_handle;
static bool sensor_initialized = false;

/**
 * @brief Send data via printf (UART)
 */
static void send_data(const char *data, size_t len)
{
    printf("%.*s", (int)len, data);
    fflush(stdout);
}

/**
 * @brief Initialize LSM6DSR sensor
 */
static esp_err_t init_sensor(void)
{
    esp_err_t ret;

    // Platform configuration
    lsm6dsr_platform_config_t platform_config = LSM6DSR_DEFAULT_CONFIG();

    // Initialize the sensor
    ret = lsm6dsr_init(&sensor_handle, &platform_config);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "Failed to initialize LSM6DSR: %s", esp_err_to_name(ret));
        return ret;
    }

    // Configure accelerometer: ±2g, 104Hz
    ret = lsm6dsr_config_accel(&sensor_handle, LSM6DSR_ACCEL_FS_2G, LSM6DSR_ODR_104Hz);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "Failed to configure accelerometer: %s", esp_err_to_name(ret));
        return ret;
    }

    // Configure gyroscope: ±250dps, 104Hz
    ret = lsm6dsr_config_gyro(&sensor_handle, LSM6DSR_GYRO_FS_250DPS, LSM6DSR_ODR_104Hz);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "Failed to configure gyroscope: %s", esp_err_to_name(ret));
        return ret;
    }

    // Initialize sensor hub for magnetometer (auto-detects I2C address)
    ret = lsm6dsr_sensor_hub_init(&sensor_handle);
    if (ret != ESP_OK) {
        ESP_LOGW(TAG, "Failed to initialize sensor hub for magnetometer: %s", esp_err_to_name(ret));
        ESP_LOGW(TAG, "Continuing without magnetometer data");
    }

    sensor_initialized = true;
    ESP_LOGI(TAG, "LSM6DSR sensor initialized successfully");

    return ESP_OK;
}

/**
 * @brief Main data collection and output task
 */
static void sensor_task(void *pvParameters)
{
    TickType_t last_wake_time = xTaskGetTickCount();
    lsm6dsr_imu_data_t imu_data;
    lsm6dsr_mag_data_t mag_data;
    char output_buffer[256];

    ESP_LOGI(TAG, "Starting sensor data collection");
    ESP_LOGI(TAG, "Output format: acc_x acc_y acc_z,gyro_x gyro_y gyro_z,mag_x mag_y mag_z");
    ESP_LOGI(TAG, "Frequency: %d Hz", OUTPUT_FREQUENCY_HZ);

    while (1) {
        // Wait for the next sample period
        vTaskDelayUntil(&last_wake_time, pdMS_TO_TICKS(SAMPLE_PERIOD_MS));

        if (!sensor_initialized) {
            continue;
        }

        // Read IMU data
        esp_err_t ret = lsm6dsr_read_imu(&sensor_handle, &imu_data);
        if (ret != ESP_OK) {
            ESP_LOGE(TAG, "Failed to read IMU data: %s", esp_err_to_name(ret));
            continue;
        }

        // Read magnetometer data if sensor hub is enabled
        bool mag_valid = false;
        if (sensor_handle.sensor_hub_enabled) {
            ret = lsm6dsr_read_magnetometer(&sensor_handle, &mag_data);
            if (ret == ESP_OK && mag_data.data_ready) {
                mag_valid = true;
            }
        }

        // Format output data
        if (mag_valid) {
            snprintf(output_buffer, sizeof(output_buffer),
                     "%.3f %.3f %.3f,%.3f %.3f %.3f,%.3f %.3f %.3f\n",
                     imu_data.accel_mg[0], imu_data.accel_mg[1], imu_data.accel_mg[2],
                     imu_data.gyro_mdps[0], imu_data.gyro_mdps[1], imu_data.gyro_mdps[2],
                     mag_data.mag_mgauss[0], mag_data.mag_mgauss[1], mag_data.mag_mgauss[2]);
        } else {
            // Output without magnetometer data
            snprintf(output_buffer, sizeof(output_buffer),
                     "%.3f %.3f %.3f,%.3f %.3f %.3f,0.000 0.000 0.000\n",
                     imu_data.accel_mg[0], imu_data.accel_mg[1], imu_data.accel_mg[2],
                     imu_data.gyro_mdps[0], imu_data.gyro_mdps[1], imu_data.gyro_mdps[2]);
        }

        // Send data via USB Serial JTAG
        send_data(output_buffer, strlen(output_buffer));
    }
}

void app_main(void)
{
    ESP_LOGI(TAG, "LSM6DSR Driver Example Starting");

    // Disable default ESP-IDF logging to avoid interference with data output
    esp_log_level_set("*", ESP_LOG_WARN); // Show only warnings and errors
    esp_log_level_set(TAG, ESP_LOG_INFO); // Keep our own logs at INFO level initially

    // Initialize sensor
    esp_err_t ret = init_sensor();
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "Failed to initialize sensor");
        return;
    }

    // Reduce logging after initialization to ensure cleaner data output
    esp_log_level_set("*", ESP_LOG_ERROR); // Show only errors
    esp_log_level_set(TAG, ESP_LOG_WARN);  // Show warnings for our component

    // Create sensor task
    xTaskCreate(sensor_task, "sensor_task", 4096, NULL, 5, NULL);

    ESP_LOGI(TAG, "Application initialized successfully");
}
