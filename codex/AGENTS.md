# Repository Guidelines

## Project Structure & Module Organization
- Root `CMakeLists.txt` wraps the ESP-IDF project (`project(lsm6dsr_driver)`), so keep custom components under `main/` or new `components/` directories.
- `main/main.c` is the primary application entry-point; extend it with sensor tasks, logging, and FreeRTOS primitives.
- `driver_example/` carries the upstream ST LSM6DSR driver reference—treat it as read-only and mirror changes into ESP-IDF components when needed.
- `examples/` houses runnable sketches (`get-started/`, `peripherals/`); clone these when adding feature demos. Datasheets live in `datasheet/` for quick hardware reference.

## Build, Test, and Development Commands
- `idf.py set-target esp32` — run once per checkout to lock the target MCU.
- `idf.py build` — configures CMake, checks component dependencies, and compiles firmware.
- `idf.py flash monitor -p /dev/ttyUSB0` — flashes over the default USB serial port, then tails logs; adjust the port flag to match your setup.
- `idf.py menuconfig` — tweak sensor GPIOs, I2C/SPI bus settings, and FreeRTOS parameters before rebuilding.

## Coding Style & Naming Conventions
- Follow ESP-IDF C style: 4-space indentation, opening braces on the same line, and `snake_case` for functions/variables (`sensor_task`, `i2c_handle`).
- Keep `static const char *TAG` names short and descriptive per module (`"lsm6dsr"`, `"imu_init"`).
- Prefer ESP-IDF helpers (`ESP_LOGI/W/E`, `ESP_ERROR_CHECK`) for logging and error handling; wrap register-level calls with lightweight abstractions for clarity.

## Testing Guidelines
- Use `idf.py build` as the first regression gate; treat warnings as failures.
- Exercise new features with an integration demo placed in `examples/` and document expected console output.
- When adding logic-heavy code, create Unity-based component tests (`components/<name>/test/`) and wire them into `idf.py build` using `TEST_COMPONENTS`.

## Commit & Pull Request Guidelines
- Repository history is sparse; adopt Conventional Commits (`feat: add fifo parser`, `fix: guard null handle`) to keep logs searchable.
- Keep commits scoped; include rationale in the body when touching vendor driver files.
- Pull requests should describe the change, list test commands executed (`idf.py build`, flashes), and attach scope-specific artifacts (e.g., monitor logs, oscilloscope captures) when relevant.
