idf_component_register(
    SRCS "lsm6dsr_driver.c" "lsm6dsr_reg.c"
    INCLUDE_DIRS "include"
    REQUIRES driver freertos log
)
