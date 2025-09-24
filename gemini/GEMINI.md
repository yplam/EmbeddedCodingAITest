# Project Overview

This project is an ESP-IDF application for the STMicroelectronics LSM6DSR 6-axis inertial measurement unit (IMU). It includes the official ST driver for the LSM6DSR, example code, and datasheets for both the LSM6DSR and the LIS3MDL magnetometer.

The goal of this project is to provide a starting point for developing applications that use the LSM6DSR sensor on the ESP32 platform.

## Key Technologies

*   **MCU:** ESP32
*   **Framework:** ESP-IDF
*   **Sensor:** STMicroelectronics LSM6DSR (and LIS3MDL)
*   **Language:** C

# Building and Running

This is an ESP-IDF project. To build and run it, you will need to have the ESP-IDF development environment set up.

1.  **Configure the project:**
    ```bash
    idf.py set-target esp32
    idf.py menuconfig
    ```
2.  **Build the project:**
    ```bash
    idf.py build
    ```
3.  **Flash the project to the device:**
    ```bash
    idf.py -p /dev/ttyUSB0 flash
    ```
4.  **Monitor the output:**
    ```bash
    idf.py -p /dev/ttyUSB0 monitor
    ```

**Note:** You may need to change the serial port (`/dev/ttyUSB0`) to match your device.

# Development Conventions

*   The sensor driver code is located in the `driver_example` directory. This code is provided by STMicroelectronics and should not be modified.
*   The main application code is located in the `main` directory.
*   The `datasheet` directory contains the datasheets for the LSM6DSR and LIS3MDL sensors. These should be consulted for information about the sensors' registers and functionality.
*   The project is configured as an ESP-IDF project, so all development should follow the ESP-IDF conventions.
