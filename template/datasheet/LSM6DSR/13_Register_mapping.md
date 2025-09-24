## 8 Register mapping

The table given below provides a list of the 8/16-bit registers embedded in the device and the corresponding addresses.

Table 21. Registers address map

| Name             | Type   | Register address   | Register address   | Default   | Comment   |
|------------------|--------|--------------------|--------------------|-----------|-----------|
|                  |        | Hex                | Binary             |           |           |
| FUNC_CFG_ACCESS  | RW     | 01                 | 00000001           | 00000000  |           |
| PIN_CTRL         | RW     | 02                 | 00000010           | 00111111  |           |
| RESERVED         | -      | 03                 |                    |           |           |
| S4S_TPH_L        | RW     | 04                 | 00000100           | 00000000  |           |
| S4S_TPH_H        | RW     | 05                 | 00000101           | 00000000  |           |
| S4S_RR           | RW     | 06                 | 00000110           | 00000000  |           |
| FIFO_CTRL1       | RW     | 07                 | 00000111           | 00000000  |           |
| FIFO_CTRL2       | RW     | 08                 | 00001000           | 00000000  |           |
| FIFO_CTRL3       | RW     | 09                 | 00001001           | 00000000  |           |
| FIFO_CTRL4       | RW     | 0A                 | 00001010           | 00000000  |           |
| COUNTER_BDR_REG1 | RW     | 0B                 | 00001011           | 00000000  |           |
| COUNTER_BDR_REG2 | RW     | 0C                 | 00001100           | 00000000  |           |
| INT1_CTRL        | RW     | 0D                 | 00001101           | 00000000  |           |
| INT2_CTRL        | RW     | 0E                 | 00001110           | 00000000  |           |
| WHO_AM_I         | R      | 0F                 | 00001111           | 01101011  | R (SPI2)  |
| CTRL1_XL         | RW     | 10                 | 00010000           | 00000000  | R (SPI2)  |
| CTRL2_G          | RW     | 11                 | 00010001           | 00000000  | R (SPI2)  |
| CTRL3_C          | RW     | 12                 | 00010010           | 00000100  | R (SPI2)  |
| CTRL4_C          | RW     | 13                 | 00010011           | 00000000  | R (SPI2)  |
| CTRL5_C          | RW     | 14                 | 00010100           | 00000000  | R (SPI2)  |
| CTRL6_C          | RW     | 15                 | 00010101           | 00000000  | R (SPI2)  |
| CTRL7_G          | RW     | 16                 | 00010110           | 00000000  | R (SPI2)  |
| CTRL8_XL         | RW     | 17                 | 0001 0111          | 00000000  | R (SPI2)  |
| CTRL9_XL         | RW     | 18                 | 00011000           | 11100000  | R (SPI2)  |
| CTRL10_C         | RW     | 19                 | 00011001           | 00000000  | R (SPI2)  |
| ALL_INT_SRC      | R      | 1A                 | 00011010           | output    |           |
| WAKE_UP_SRC      | R      | 1B                 | 00011011           | output    |           |
| TAP_SRC          | R      | 1C                 | 00011100           | output    |           |
| D6D_SRC          | R      | 1D                 | 00011101           | output    |           |

![Image](datasheet/LSM6DSR_artifacts/image_000089_b08ba2550b9f692909e547fd74bdb67b3221b83286ab1b026581e885991e5e17.png)

166

Table 21. Registers address map (continued)

| Name                                | Type   | Register address   | Register address   | Default   | Comment   |
|-------------------------------------|--------|--------------------|--------------------|-----------|-----------|
| Name                                | Type   | Hex                | Binary             | Default   | Comment   |
| STATUS_REG (1) /  STATUS_SPIAux (2) | R      | 1E                 | 00011110           | output    |           |
| RESERVED                            | -      | 1F                 | 00011111           |           |           |
| OUT_TEMP_L                          | R      | 20                 | 00100000           | output    |           |
| OUT_TEMP_H                          | R      | 21                 | 00100001           | output    |           |
| OUTX_L_G                            | R      | 22                 | 00100010           | output    |           |
| OUTX_H_G                            | R      | 23                 | 00100011           | output    |           |
| OUTY_L_G                            | R      | 24                 | 00100100           | output    |           |
| OUTY_H_G                            | R      | 25                 | 00100101           | output    |           |
| OUTZ_L_G                            | R      | 26                 | 00100110           | output    |           |
| OUTZ_H_G                            | R      | 27                 | 00100111           | output    |           |
| OUTX_L_A                            | R      | 28                 | 00101000           | output    |           |
| OUTX_H_A                            | R      | 29                 | 00101001           | output    |           |
| OUTY_L_A                            | R      | 2A                 | 00101010           | output    |           |
| OUTY_H_A                            | R      | 2B                 | 00101011           | output    |           |
| OUTZ_L_A                            | R      | 2C                 | 00101100           | output    |           |
| OUTZ_H_A                            | R      | 2D                 | 00101101           | output    |           |
| RESERVED                            | -      | 2E-34              |                    |           |           |
| EMB_FUNC_STATUS_  MAINPAGE          | R      | 35                 | 00110101           | output    |           |
| FSM_STATUS_A_  MAINPAGE             | R      | 36                 | 00110110           | output    |           |
| FSM_STATUS_B_  MAINPAGE             | R      | 37                 | 00110111           | output    |           |
| RESERVED                            | -      | 38                 |                    |           |           |
| STATUS_MASTER_  MAINPAGE            | R      | 39                 | 00111001           | output    |           |
| FIFO_STATUS1                        | R      | 3A                 | 00111010           | output    |           |
| FIFO_STATUS2                        | R      | 3B                 | 00111011           | output    |           |
| RESERVED                            | -      | 3C-3F              |                    |           |           |
| TIMESTAMP0                          | R      | 40                 | 01000000           | output    | R (SPI2)  |
| TIMESTAMP1                          | R      | 41                 | 01000001           | output    | R (SPI2)  |
| TIMESTAMP2                          | R      | 42                 | 01000010           | output    | R (SPI2)  |
| TIMESTAMP3                          | R      | 43                 | 01000011           | output    | R (SPI2)  |
| RESERVED                            | -      | 44-55              |                    |           |           |
| TAP_CFG0                            | RW     | 56                 | 01010110           | 00000000  |           |

![Image](datasheet/LSM6DSR_artifacts/image_000090_0bbc370ceb2600108a2c3bb4257f49ad8049f437b9096ba8ada24e1c1904a3f5.png)

Table 21. Registers address map (continued)

| Name               | Type   | Register address   | Register address   | Default   | Comment   |
|--------------------|--------|--------------------|--------------------|-----------|-----------|
|                    |        | Hex                | Binary             |           |           |
| TAP_CFG1           | RW     | 57                 | 01010111           | 00000000  |           |
| TAP_CFG2           | RW     | 58                 | 01011000           | 00000000  |           |
| TAP_THS_6D         | RW     | 59                 | 01011001           | 00000000  |           |
| INT_DUR2           | RW     | 5A                 | 01011010           | 00000000  |           |
| WAKE_UP_THS        | RW     | 5B                 | 01011011           | 00000000  |           |
| WAKE_UP_DUR        | RW     | 5C                 | 01011100           | 00000000  |           |
| FREE_FALL          | RW     | 5D                 | 01011101           | 00000000  |           |
| MD1_CFG            | RW     | 5E                 | 01011110           | 00000000  |           |
| MD2_CFG            | RW     | 5F                 | 01011111           | 00000000  |           |
| S4S_ST_CMD_CODE    | RW     | 60                 | 01100000           | 00000000  |           |
| S4S_DT_REG         | RW     | 61                 | 01100001           | 00000000  |           |
| I3C_BUS_AVB        | RW     | 62                 | 01100010           | 00000000  |           |
| INTERNAL_FREQ_FINE | R      | 63                 | 01100011           | output    |           |
| RESERVED           | -      | 64-6E              |                    |           |           |
| INT_OIS            | R      | 6F                 | 01101111           | 00000000  | RW (SPI2) |
| CTRL1_OIS          | R      | 70                 | 01110000           | 00000000  | RW (SPI2) |
| CTRL2_OIS          | R      | 71                 | 01110001           | 00000000  | RW (SPI2) |
| CTRL3_OIS          | R      | 72                 | 01110010           | 00000000  | RW (SPI2) |
| X_OFS_USR          | RW     | 73                 | 01110011           | 00000000  |           |
| Y_OFS_USR          | RW     | 74                 | 01110100           | 00000000  |           |
| Z_OFS_USR          | RW     | 75                 | 01110101           | 00000000  |           |
| RESERVED           | -      | 76-77              |                    |           |           |
| FIFO_DATA_OUT_TAG  | R      | 78                 | 01111000           | output    |           |
| FIFO_DATA_OUT_X_L  | R      | 79                 | 01111001           | output    |           |
| FIFO_DATA_OUT_X_H  | R      | 7A                 | 01111010           | output    |           |
| FIFO_DATA_OUT_Y_L  | R      | 7B                 | 01111011           | output    |           |
| FIFO_DATA_OUT_Y_H  | R      | 7C                 | 01111100           | output    |           |
| FIFO_DATA_OUT_Z_L  | R      | 7D                 | 01111101           | output    |           |
| FIFO_DATA_OUT_X_H  | R      | 7E                 | 01111110           | output    |           |

1. This register status is read using the primary interface for user interface data.

2. This register status is read using the auxiliary SPI for OIS data.

![Image](datasheet/LSM6DSR_artifacts/image_000091_820e04c09ff3e2ad1bda2ac9690c2059877db511187c2b811ac2bfec2a00e17f.png)

166

