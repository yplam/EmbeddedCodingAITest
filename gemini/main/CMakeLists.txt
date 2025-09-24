idf_component_register(SRCS "main.c"
                       INCLUDE_DIRS "."
                       REQUIRES lsm6dsr_driver driver_example
                       PRIV_REQUIRES driver esp_driver_usb_serial_jtag)