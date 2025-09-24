# LSM6DSR Driver for ESP32-C3

A complete and robust driver library for the LSM6DSR IMU sensor with advanced sensor hub functionality for the ESP32-C3 microcontroller using the ESP-IDF framework.

## Features

- **Complete IMU Support**: Full accelerometer and gyroscope functionality
- **Sensor Hub Integration**: Built-in support for external LIS3MDLTR magnetometer via I2C sensor hub
- **SPI Communication**: High-speed SPI interface for LSM6DSR communication
- **ESP-IDF Component**: Fully integrated ESP-IDF component with proper CMake configuration
- **USB Serial Output**: Clean data output via USB Serial JTAG with configurable frequency
- **STMicroelectronics Driver**: Based on official STMicroelectronics C driver for maximum compatibility
- **Platform Abstraction**: Clean separation between platform-specific and sensor-specific code

## Hardware Requirements

### Components
- ESP32-C3 development board
- LSM6DSR IMU sensor
- LIS3MDLTR magnetometer (optional, for sensor hub functionality)
- Appropriate wiring and pull-up resistors

### Pinout Configuration

#### ESP32-C3 to LSM6DSR (SPI)
- **SCLK**: GPIO8
- **MISO (SDO)**: GPIO9
- **MOSI (SDA/SDI)**: GPIO10
- **CS (Chip Select)**: GPIO4

#### LSM6DSR to LIS3MDLTR (I2C - Internal Sensor Hub)
The LSM6DSR acts as an I2C master to communicate with the LIS3MDLTR magnetometer through its built-in sensor hub feature. No additional ESP32-C3 pins are required.

## Project Structure

```
├── components/
│   └── lsm6dsr_driver/           # Driver component
│       ├── include/
│       │   ├── lsm6dsr_driver.h  # High-level API
│       │   ├── lsm6dsr_platform.h # Platform abstraction
│       │   └── lsm6dsr_reg.h     # STM register definitions
│       ├── src/
│       │   ├── lsm6dsr_driver.c  # High-level implementation
│       │   ├── lsm6dsr_platform.c # ESP32-C3 platform code
│       │   └── lsm6dsr_reg.c     # STM driver implementation
│       └── CMakeLists.txt        # Component configuration
├── main/
│   ├── main.c                    # Example application
│   └── CMakeLists.txt
├── datasheet/                    # Sensor datasheets
├── examples/                     # ESP-IDF examples
└── README.md
```

## Driver Architecture

### High-Level API (`lsm6dsr_driver.h`)
- **Driver Handle**: `lsm6dsr_handle_t` - Main driver context
- **Initialization**: Platform-independent sensor setup and configuration
- **IMU Functions**: Accelerometer and gyroscope data reading with automatic scaling
- **Sensor Hub**: Magnetometer integration through LSM6DSR's built-in I2C master
- **Configuration**: Full-scale range and output data rate settings

### Platform Layer (`lsm6dsr_platform.h`)
- **SPI Implementation**: ESP32-C3 optimized SPI communication
- **GPIO Configuration**: Automatic pin setup and management
- **Timing Functions**: FreeRTOS-based delay implementation
- **Error Handling**: ESP-IDF error code integration

### STMicroelectronics Driver (`lsm6dsr_reg.h/c`)
- **Register Access**: Complete register map and bit-field definitions
- **Sensor Functions**: All LSM6DSR features including advanced functions
- **Sensor Hub**: Full sensor hub master functionality for external sensors
- **MISRA Compliance**: Industry-standard C code quality

## API Reference

### Initialization
```c
// Configure platform
lsm6dsr_platform_config_t config = LSM6DSR_DEFAULT_CONFIG();

// Initialize driver
lsm6dsr_handle_t sensor;
esp_err_t ret = lsm6dsr_init(&sensor, &config);
```

### IMU Configuration
```c
// Configure accelerometer: ±2g, 104Hz
lsm6dsr_config_accel(&sensor, LSM6DSR_ACCEL_FS_2G, LSM6DSR_ODR_104Hz);

// Configure gyroscope: ±250dps, 104Hz
lsm6dsr_config_gyro(&sensor, LSM6DSR_GYRO_FS_250DPS, LSM6DSR_ODR_104Hz);
```

### Data Reading
```c
// Read IMU data
lsm6dsr_imu_data_t imu_data;
lsm6dsr_read_imu(&sensor, &imu_data);

// Access data (automatically scaled)
float acc_x = imu_data.accel_mg[0];     // Acceleration in mg
float gyro_x = imu_data.gyro_mdps[0];   // Angular rate in mdps
float temp = imu_data.temp_celsius;      // Temperature in °C
```

### Sensor Hub (Magnetometer)
```c
// Initialize sensor hub for LIS3MDLTR (auto-detects I2C address)
lsm6dsr_sensor_hub_init(&sensor);

// Read magnetometer data
lsm6dsr_mag_data_t mag_data;
lsm6dsr_read_magnetometer(&sensor, &mag_data);
float mag_x = mag_data.mag_mgauss[0];    // Magnetic field in mGauss
```

## Configuration Options

### Accelerometer Full Scale Ranges
- `LSM6DSR_ACCEL_FS_2G`: ±2g (0.061 mg/LSB)
- `LSM6DSR_ACCEL_FS_4G`: ±4g (0.122 mg/LSB)
- `LSM6DSR_ACCEL_FS_8G`: ±8g (0.244 mg/LSB)
- `LSM6DSR_ACCEL_FS_16G`: ±16g (0.488 mg/LSB)

### Gyroscope Full Scale Ranges
- `LSM6DSR_GYRO_FS_125DPS`: ±125 dps (4.375 mdps/LSB)
- `LSM6DSR_GYRO_FS_250DPS`: ±250 dps (8.75 mdps/LSB)
- `LSM6DSR_GYRO_FS_500DPS`: ±500 dps (17.5 mdps/LSB)
- `LSM6DSR_GYRO_FS_1000DPS`: ±1000 dps (35.0 mdps/LSB)
- `LSM6DSR_GYRO_FS_2000DPS`: ±2000 dps (70.0 mdps/LSB)

### Output Data Rates
- `LSM6DSR_ODR_OFF`: Power down
- `LSM6DSR_ODR_12_5Hz`: 12.5 Hz
- `LSM6DSR_ODR_26Hz`: 26 Hz
- `LSM6DSR_ODR_52Hz`: 52 Hz
- `LSM6DSR_ODR_104Hz`: 104 Hz (recommended)
- `LSM6DSR_ODR_208Hz`: 208 Hz
- Higher rates available up to 6.67 kHz

## Building and Running

### Prerequisites
- ESP-IDF v5.0 or later
- ESP32-C3 development environment set up

### Build Commands
```bash
# Set up ESP-IDF environment
. $IDF_PATH/export.sh

# Configure for ESP32-C3
idf.py set-target esp32c3

# Build the project
idf.py build

# Flash and monitor
idf.py flash monitor
```

### Expected Output
The example application outputs sensor data via USB Serial JTAG in the following format:
```
acc_x_value acc_y_value acc_z_value,gyro_x_value gyro_y_value gyro_z_value,mag_x_value mag_y_value mag_z_value
```

Example:
```
-45.776 123.456 1012.345,12.345 -67.890 234.567,156.789 -234.567 890.123
```

## Customization

### Changing Output Frequency
Modify `OUTPUT_FREQUENCY_HZ` in `main/main.c`:
```c
#define OUTPUT_FREQUENCY_HZ     50    // Change to desired frequency
```

### Modifying Pin Configuration
Update the platform configuration:
```c
lsm6dsr_platform_config_t config = {
    .spi_host = SPI2_HOST,
    .sclk_pin = 8,     // Change pins as needed
    .mosi_pin = 10,
    .miso_pin = 9,
    .cs_pin = 4,
    .spi_freq_hz = 1000000
};
```

### Adding Custom Processing
Extend the `sensor_task` function in `main/main.c` to add filtering, calibration, or other processing.

## Advanced Features

### Sensor Hub Implementation Details

The sensor hub functionality has been carefully implemented according to the LSM6DSR and LIS3MDLTR datasheets:

#### Key Implementation Features:
1. **Automatic Address Detection**: Automatically detects LIS3MDLTR at either I2C address 0x1C or 0x1E
2. **WHO_AM_I Validation**: Verifies device identity by reading WHO_AM_I register (0x3D) via sensor hub
3. **Register Access**: Correctly enables access to sensor hub registers via FUNC_CFG_ACCESS
4. **Pull-up Management**: Automatically enables internal pull-ups on sensor hub I2C pins (pins 2 and 3)
5. **Magnetometer Configuration**:
   - High-performance mode for optimal accuracy
   - 80Hz output data rate (matches typical IMU rates)
   - ±4 gauss full-scale range (6842 LSB/gauss sensitivity)
   - Continuous conversion mode
6. **Data Scaling**: Correct conversion factor (0.146 mGauss/LSB) for ±4 gauss range
7. **Slave Configuration**: Properly configures sensor hub slave 0 for 6-byte magnetometer reads

#### Sensor Hub Protocol:
1. Enable access to embedded function registers
2. Configure I2C pull-ups for pins 2 and 3
3. Enable sensor hub master mode
4. **Auto-detect magnetometer**: Test both 0x1C and 0x1E addresses via WHO_AM_I read
5. Configure LIS3MDLTR via sensor hub write operations using detected address
6. Set up continuous reading from magnetometer output registers
7. Enable sensor hub slave data collection
8. Perform test read to verify functionality

### Sensor Hub Capabilities
- Support for up to 4 external I2C sensors
- Automatic data collection from external sensors
- Synchronization with IMU data
- Configurable external sensor settings

### Additional LSM6DSR Features
The driver provides access to advanced LSM6DSR features including:
- FIFO buffer management
- Interrupt configuration
- Self-test functionality
- Power management modes
- Advanced filtering options

## Troubleshooting

### Common Issues
1. **SPI Communication Errors**
   - Check wiring connections
   - Verify power supply (3.3V)
   - Ensure proper ground connections

2. **Sensor Hub Issues**
   - Verify LIS3MDLTR is properly connected to LSM6DSR I2C pins (pins 2 and 3)
   - **Address Detection**: Driver automatically detects at both 0x1C and 0x1E addresses
   - Check WHO_AM_I detection logs - should show successful detection at one address
   - Internal pull-ups are automatically enabled by the driver
   - Check magnetometer configuration: High-performance mode, 80Hz ODR, ±4 gauss range
   - Verify sensor hub master mode is enabled
   - Look for test read logs showing actual data values (not all zeros)

3. **Build Errors**
   - Ensure ESP-IDF environment is properly set up
   - Check component dependencies in CMakeLists.txt
   - Verify ESP32-C3 target is selected

### Debug Options
Enable debug logging by modifying log levels in `main/main.c`:
```c
esp_log_level_set("LSM6DSR_Driver", ESP_LOG_DEBUG);
esp_log_level_set("LSM6DSR_Platform", ESP_LOG_DEBUG);
```

## License

This project incorporates the STMicroelectronics LSM6DSR driver, which is provided under STMicroelectronics' software license terms. The ESP32-C3 platform adaptation and high-level API are provided as-is for educational and development purposes.

## Contributing

Contributions are welcome! Please ensure any modifications maintain compatibility with the STMicroelectronics driver and follow ESP-IDF coding conventions.