## 7 Registers description

## 7.1 WHO\_AM\_I (0Fh)

## Table 17. WHO\_AM\_I register

| 0   | 0   | 1   | 1   | 1   | 1   | 0   | 1   |
|-----|-----|-----|-----|-----|-----|-----|-----|

Device identification register.

## 7.2 CTRL\_REG1 (20h)

## Table 18. CTRL\_REG1 register

| TEMP_EN   | OM1   | OM0   | DO2   | DO1   | DO0   | FAST_ODR   | ST   |
|-----------|-------|-------|-------|-------|-------|------------|------|

## Table 19. CTRL\_REG1 description

| TEMP_EN   | Temperature sensor enable. Default value: 0 (0: temperature sensor disabled; 1: temperature sensor enabled)                         |
|-----------|-------------------------------------------------------------------------------------------------------------------------------------|
| OM[1:0]   | X and Y axes operative mode selection. Default value: 00 (Refer to  Table 21 )                                                      |
| DO[2:0]   | Output data rate selection. Default value: 100 (Refer to  Table 22 )                                                                |
| FAST_ODR  | FAST_ODR enables data rates higher than 80 Hz (refer to  Table 20 ).  Default value: 0  (0: Fast_ODR disabled; 1: FAST_ODR enabled) |
| ST        | Self-test enable. Default value: 0 (0: self-test disabled; 1: self-test enabled)                                                    |

## Table 20. Data rate configuration

| DO2   | DO1   | DO0   |   FAST_ODR |   ODR [Hz] | OM   |
|-------|-------|-------|------------|------------|------|
| X     | X     | X     |          1 |       1000 | LP   |
| X     | X     | X     |          1 |        560 | MP   |
| X     | X     | X     |          1 |        300 | HP   |
| X     | X     | X     |          1 |        155 | UHP  |

![Image](datasheet/LIS3MDLTR_artifacts/image_000037_e53074fb76633149855574e8f2739e00ee31e88c92392a20fcc99fa7485895bc.png)

![Image](datasheet/LIS3MDLTR_artifacts/image_000038_4e7cf03fb14cc71caef00b294cd74bbadeabbb6fc356620092d7c176ffb762a0.png)

Table 21. X and Y axes operating mode selection

|   OM1 |   OM0 | Operating mode for X and Y axes   |
|-------|-------|-----------------------------------|
|     0 |     0 | Low-power mode                    |
|     0 |     1 | Medium-performance mode           |
|     1 |     0 | High-performance mode             |
|     1 |     1 | Ultra-high-performance mode       |

Table 22. Output data rate configuration

|   DO2 |   DO1 |   DO0 |   ODR [Hz] |
|-------|-------|-------|------------|
|     0 |     0 |     0 |      0.625 |
|     0 |     0 |     1 |      1.25  |
|     0 |     1 |     0 |      2.5   |
|     0 |     1 |     1 |      5     |
|     1 |     0 |     0 |     10     |
|     1 |     0 |     1 |     20     |
|     1 |     1 |     0 |     40     |
|     1 |     1 |     1 |     80     |

## 7.3 CTRL\_REG2 (21h)

## Table 23. CTRL\_REG2 register

| 0 (1)   | FS1   | FS0   | 0 (1)   | REBOOT   | SOFT_RST   | 0 (1)   | 0 (1)   |
|---------|-------|-------|---------|----------|------------|---------|---------|

1. These bits must be set to '0' for correct functioning of the device

Table 24. CTRL\_REG2 description

| FS[1:0]   | Full-scale configuration. Default value: 00 Refer to  Table 25                                   |
|-----------|--------------------------------------------------------------------------------------------------|
| REBOOT    | Reboot memory content. Default value: 0  (0: normal mode; 1: reboot memory content)              |
| SOFT_RST  | Configuration registers and user register reset function. (0: Default value; 1: Reset operation) |

Table 25. Full-scale selection

|   FS1 |   FS0 | Full-scale   |
|-------|-------|--------------|
|     0 |     0 | ±4 gauss     |
|     0 |     1 | ±8 gauss     |
|     1 |     0 | ±12 gauss    |
|     1 |     1 | ±16 gauss    |

## 7.4 CTRL\_REG3 (22h)

## Table 26. CTRL\_REG3 register

| 0 (1)   | 0 (1)   | LP   | 0 (1)   | 0 (1)   | SIM   | MD1   | MD0   |
|---------|---------|------|---------|---------|-------|-------|-------|

1. These bits must be set to '0' for correct functioning of the device

## Table 27. CTRL\_REG3 description

| LP      | Low-power mode configuration. Default value: 0 If this bit is '1', DO[2:0] is set to 0.625 Hz and the system performs, for each  channel, the minimum number of averages. Once the bit is set to '0', the mag- netic data rate is configured by the DO bits in  CTRL_REG1 (20h)  register.   |
|---------|----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| SIM     | SPI serial interface mode selection. Default value: 0 (0: 4-wire interface; 1: 3-wire interface).                                                                                                                                                                                            |
| MD[1:0] | Operating mode selection. Default value: 11 Refer to  Table 28.                                                                                                                                                                                                                              |

Table 28. System operating mode selection

|   MD1 |   MD0 | Mode                                                                                                         |
|-------|-------|--------------------------------------------------------------------------------------------------------------|
|     0 |     0 | Continuous-conversion mode                                                                                   |
|     0 |     1 | Single-conversion mode Single-conversion mode has to be used with sampling frequency from 0.625 Hz  to 80Hz. |
|     1 |     0 | Power-down mode                                                                                              |
|     1 |     1 | Power-down mode                                                                                              |

## 7.5 CTRL\_REG4 (23h)

## Table 29. CTRL\_REG4 register

| 0 (1)   | 0 (1)   | 0 (1)   | 0 (1)   | OMZ1   | OMZ0   | BLE   | 0 (1)   |
|---------|---------|---------|---------|--------|--------|-------|---------|

1. These bits must be set to '0' for correct functioning of the device

## Table 30. CTRL\_REG4 description

| OMZ[1:0]   | Z-axis operative mode selection.  Default value: 00. Refer to  Table 31 .                                        |
|------------|------------------------------------------------------------------------------------------------------------------|
| BLE        | Big/Little Endian data selection. Default value: 0  (0: data LSb at lower address; 1: data MSb at lower address) |

![Image](datasheet/LIS3MDLTR_artifacts/image_000039_80c79a47b0b4507ff9d4fdf3fc76971e80257ec08ce6c4f302c803034db9e360.png)

![Image](datasheet/LIS3MDLTR_artifacts/image_000040_f42305ad313e0649cca601072f00cf17120bfa5940f8c75e24c10c5d4e56ce6e.png)

Table 31. Z-axis operating mode selection

|   OMZ1 |   OMZ0 | Operating mode for Z-axis   |
|--------|--------|-----------------------------|
|      0 |      0 | Low-power mode              |
|      0 |      1 | Medium-performance mode     |
|      1 |      0 | High-performance mode       |
|      1 |      1 | Ultra-high-performance mode |

## 7.6 CTRL\_REG5 (24h)

## Table 32. CTRL\_REG5 register

| FAST_READ   | BDU   | 0 (1)   | 0 (1)   | 0 (1)   | 0 (1)   | 0 (1)   | 0 (1)   |
|-------------|-------|---------|---------|---------|---------|---------|---------|

1. These bits must be set to '0' for correct functioning of the device

## Table 33. CTRL\_REG5 description

| FAST_READ   | FAST READ allows reading the high part of DATA OUT only in order to increase  reading efficiency. Default value: 0  (0: FAST_READ disabled; 1: FAST_READ enabled)   |
|-------------|---------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| BDU         | Block data update for magnetic data. Default value: 0 (0: continuous update;  1: output registers not updated until MSb and LSb have been read)                     |

## 7.7 STATUS\_REG (27h)

## Table 34. STATUS\_REG register

| ZYXOR   | ZOR   | YOR   | XOR   | ZYXDA   | ZDA   | YDA   | XDA   |
|---------|-------|-------|-------|---------|-------|-------|-------|

## Table 35. STATUS\_REG description

| ZYXOR   | X-, Y- and Z-axis data overrun. Default value: 0 (0: no overrun has occurred;  1: a new set of data has overwritten the previous set)   |
|---------|-----------------------------------------------------------------------------------------------------------------------------------------|
| ZOR     | Z-axis data overrun. Default value: 0 (0: no overrun has occurred;  1: new data for the Z-axis has overwritten the previous data)       |
| YOR     | Y-axis data overrun. Default value: 0 (0: no overrun has occurred;  1: new data for the Y-axis has overwritten the previous data)       |
| XOR     | X-axis data overrun. Default value: 0 (0: no overrun has occurred;  1: new data for the X-axis has overwritten the previous data)       |
| ZYXDA   | X-, Y- and Z-axis new data available. Default value: 0 (0: a new set of data is not yet available;  1: a new set of data is available)  |
| ZDA     | Z-axis new data available. Default value: 0 (0: new data for the Z-axis is not yet available;  1: new data for the Z-axis is available) |
| YDA     | Y-axis new data available. Default value: 0 (0: new data for the Y-axis is not yet available;  1: new data for the Y-axis is available) |
| XDA     | X-axis new data available. Default value: 0 (0: new data for the X-axis is not yet available;  1: new data for the X-axis is available) |

## 7.8 OUT\_X\_L (28h), OUT\_X\_H(29h)

X-axis data output. The value of magnetic field is expressed as two's complement.

## 7.9 OUT\_Y\_L (2Ah), OUT\_Y\_H (2Bh)

Y-axis data output. The value of magnetic field is expressed as two's complement.

## 7.10 OUT\_Z\_L (2Ch), OUT\_Z\_H (2Dh)

Z-axis data output. The value of magnetic field is expressed as two's complement.

## 7.11 TEMP\_OUT\_L (2Eh), TEMP\_OUT\_H (2Fh)

Temperature sensor data. The value of temperature is expressed as two's complement.

![Image](datasheet/LIS3MDLTR_artifacts/image_000041_80c79a47b0b4507ff9d4fdf3fc76971e80257ec08ce6c4f302c803034db9e360.png)

## 7.12 INT\_CFG (30h)

![Image](datasheet/LIS3MDLTR_artifacts/image_000042_4e7cf03fb14cc71caef00b294cd74bbadeabbb6fc356620092d7c176ffb762a0.png)

## Table 36. INT\_CFG register

| XIEN   | YIEN   | ZIEN   | 0 (1)   | 1   | IEA   | LIR   | IEN   |
|--------|--------|--------|---------|-----|-------|-------|-------|

1. This bit must be set to '0' for correct functioning of the device.

## Table 37. INT\_CFG description

| XIEN   | Enable interrupt generation on X-axis. Default value: 1 (0: disable interrupt request; 1: enable interrupt request)                                                                           |
|--------|-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| YIEN   | Enable interrupt generation on Y-axis. Default value: 1 (0: disable interrupt request; 1: enable interrupt request)                                                                           |
| ZIEN   | Enable interrupt generation on Z-axis. Default value: 1 (0: disable interrupt request; 1: enable interrupt request)                                                                           |
| IEA    | Interrupt active configuration on INT. Default value: 0 (0: low; 1: high)                                                                                                                     |
| LIR    | Latch interrupt request. Default value: 0 (0: interrupt request latched; 1: interrupt request not latched) Once latched, the INT pin remains in the same state until  INT_SRC (31h)  is read. |
| IEN    | Interrupt enable on INT pin. Default value: 0  (0: disabled; 1: enabled)                                                                                                                      |

## 7.13 INT\_SRC (31h)

## Table 38. INT\_SRC register

| PTH_X   | PTH_Y   | PTH_Z   | NTH_X   | NTH_Y   | NTH_Z   | MROI   | INT   |
|---------|---------|---------|---------|---------|---------|--------|-------|

## Table 39. INT\_SRC description

| PTH_X   | Value on X-axis exceeds the threshold on the positive side.  Default value: 0   |
|---------|---------------------------------------------------------------------------------|
| PTH_Y   | Value on Y-axis exceeds the threshold on the positive side.  Default value: 0   |
| PTH_Z   | Value on Z-axis exceeds the threshold on the positive side.  Default value: 0   |
| NTH_X   | Value on X-axis exceeds the threshold on the negative side.  Default value: 0   |
| NTH_Y   | Value on Y-axis exceeds the threshold on the negative side.  Default value: 0   |
| NTH_Z   | Value on Z-axis exceeds the threshold on the negative side.  Default value: 0   |
| MROI    | Internal measurement range overflow on magnetic value.  Default value: 0        |
| INT     | This bit signals when an interrupt event occurs.                                |

## 7.14 INT\_THS\_L(32h), INT\_THS\_H(33h)

Interrupt threshold. Default value: 0.

The value is expressed in 16-bit unsigned.

Even if the threshold is expressed in absolute value, the device detects both positive and negative thresholds.

## Table 40. INT\_THS\_L\_M

| THS7   | THS6   | THS5   | THS4   | THS3   | THS2   | THS1   | THS0   |
|--------|--------|--------|--------|--------|--------|--------|--------|

## Table 41. INT\_THS\_H\_M

| 0 (1)   | THS14   | THS13   | THS12   | THS11   | THS10   | THS9   | THS8   |
|---------|---------|---------|---------|---------|---------|--------|--------|

1. These bits must be set to '0' for correct functioning of the device

![Image](datasheet/LIS3MDLTR_artifacts/image_000043_004dc5aec97f16d6da82107dd5fc19db1014b7cae34b598480718d82b0e6c63a.png)

