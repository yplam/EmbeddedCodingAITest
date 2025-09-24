# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Project Overview

This is an ESP-IDF project that integrates the LSM6DSR inertial sensor driver from STMicroelectronics. The project demonstrates embedded C development for ESP32 microcontrollers using the ESP-IDF framework.

## Architecture

### Core Components
- **LSM6DSR Driver** (`driver_example/`): Platform-independent sensor driver from STMicroelectronics
  - `lsm6dsr_reg.h` (3,996 lines): Complete register definitions, function prototypes, and data structures
  - `lsm6dsr_reg.c` (11,787 lines): Full driver implementation with sensor control functions
  - Driver follows STMicroelectronics standard C driver architecture with context-based API

### ESP-IDF Integration
- **Main Application** (`main/`): Entry point with basic FreeRTOS task structure
- **Examples** (`examples/`): ESP-IDF example projects including:
  - `get-started/blink/`: LED blink example with component dependencies
  - `get-started/hello_world/`: Basic "hello world" application
  - `peripherals/spi_master/`: SPI communication examples
  - `peripherals/usb_serial_jtag/`: USB-UART bridge example

### Build System
- Uses ESP-IDF's CMake-based build system
- Root `CMakeLists.txt` includes ESP-IDF project configuration
- Component-level `CMakeLists.txt` files use `idf_component_register()`
- Component dependencies managed via `idf_component.yml` files

## Common Development Commands

### Building and Flashing
```bash
# Set up ESP-IDF environment (run once per terminal session)
. $IDF_PATH/export.sh

# Configure project for target chip
idf.py set-target esp32

# Build the project
idf.py build

# Flash and monitor
idf.py flash monitor

# Clean build
idf.py clean
```

### Development Workflow
```bash
# Build only
idf.py build

# Flash without rebuilding
idf.py flash

# Monitor serial output
idf.py monitor

# Build, flash, and monitor in one command
idf.py build flash monitor
```

## Driver Integration Pattern

The LSM6DSR driver follows STMicroelectronics' standard integration pattern:

1. **Platform Functions**: Implement platform-specific I2C/SPI read/write functions:
   ```c
   int32_t platform_write(void *handle, uint8_t reg, const uint8_t *bufp, uint16_t len)
   int32_t platform_read(void *handle, uint8_t reg, uint8_t *bufp, uint16_t len)
   void platform_delay(uint32_t millisec)  // Optional
   ```

2. **Context Initialization**: Set up the driver context with platform functions:
   ```c
   lsm6dsr_ctx_t dev_ctx;
   dev_ctx.write_reg = platform_write;
   dev_ctx.read_reg = platform_read;
   dev_ctx.mdelay = platform_delay;
   dev_ctx.handle = &platform_handle;
   ```

3. **Sensor Operations**: Use the context for all sensor interactions via the driver API

## Development Notes

- The project targets ESP32 family microcontrollers
- Driver is MISRA compliant and platform-independent
- Examples demonstrate various ESP-IDF peripheral usage patterns
- Component dependencies are managed through ESP-IDF's component manager
- Serial logging uses ESP-IDF's logging framework (`esp_log.h`)