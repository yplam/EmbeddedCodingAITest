idf_component_register(SRCS "src/lsm6dsr_reg.c"
                              "src/lsm6dsr_platform.c"
                              "src/lsm6dsr_driver.c"
                       INCLUDE_DIRS "include"
                       REQUIRES driver)