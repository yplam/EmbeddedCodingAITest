## 9 Register description

The device contains a set of registers which are used to control its behavior and to retrieve linear acceleration, angular rate and temperature data. The register addresses, made up of 7 bits, are used to identify them and to write the data through the serial interface.

## 9.1 FUNC\_CFG\_ACCESS (01h)

Enable embedded functions register (r/w)

## Table 22. FUNC\_CFG\_ACCESS register

| FUNC_CFG_ ACCESS   | SHUB_ REG_ ACCESS   | 0 (1)   | 0 (1)   | 0 (1)   | 0 (1)   | 0 (1)   | 0 (1)   |
|--------------------|---------------------|---------|---------|---------|---------|---------|---------|

1. This bit must be set to '0' for the correct operation of the device.

## Table 23. FUNC\_CFG\_ACCESS register description

| FUNC_CFG_  ACCESS   | Enable access to the embedded functions configuration registers.  Default value: 0 (1)   |
|---------------------|------------------------------------------------------------------------------------------|
| SHUB_REG_ ACCESS    | Enable access to the sensor hub (I 2 C master) registers.   Default value: 0 (2)         |

1. Details concerning the embedded functions configuration registers are available in Section 10: Embedded functions register mapping and Section 11: Embedded functions register description .

2. Details concerning the sensor hub registers are available in Section 14: Sensor hub register mapping and Section 15: Sensor hub register description .

## 9.2 PIN\_CTRL (02h)

SDO, OCS\_AUX, SDO\_AUX pins pull-up enable/disable register (r/w)

## Table 24. PIN\_CTRL register

| OIS_ PU_DIS   | SDO_ PU_EN   | 1   | 1   | 1   | 1   | 1   | 1   |
|---------------|--------------|-----|-----|-----|-----|-----|-----|

## Table 25. PIN\_CTRL register description

| OIS_PU_DIS   | Disable pull-up on both OCS_Aux and SDO_Aux pins. Default value: 0   (0: OCS_Aux and SDO_Aux pins with pull-up;   1: OCS_Aux and SDO_Aux pins pull-up disconnected)   |
|--------------|-----------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| SDO_PU_EN    | Enable pull-up on SDO pin (0: SDO pin pull-up disconnected (default); 1: SDO pin with pull-up)                                                                        |

![Image](datasheet/LSM6DSR_artifacts/image_000092_10f8bafe388b00350753fc96447d0756b350682017034ee364747d0f9d77aa52.png)

## 9.3 S4S\_TPH\_L (04h)

Sensor synchronization time frame register (r/w)

## Table 26. S4S\_TPH\_L register

| TPH_H_ SEL   | TPH_L_6   | TPH_L_5   | TPH_L_4   | TPH_L_3   | TPH_L_2   | TPH_L_1   | TPH_L_0   |
|--------------|-----------|-----------|-----------|-----------|-----------|-----------|-----------|

## Table 27. S4S\_TPH\_L register description

| TPH_H_SEL   | Chooses if the TPH formula must be taken into account (see  Equation 1 ).                                                           |
|-------------|-------------------------------------------------------------------------------------------------------------------------------------|
| TPH_L_[6:0] | S4S time frame expressed in number of samples as described in  Equation 1 .   If TPH_H_SEL=0 and TPH_L_[6:0] = d0, S4S is disabled. |

## Equation 1

When TPH\_H\_SEL = 0:

TPH [#Samples] = 2 x TPHL

When TPH\_H\_SEL = 1:

TPH [#Samples] = 2 x (TPH\_L + 256 x TPH\_H)

## 9.4 S4S\_TPH\_H (05h)

Sensor synchronization time frame register (r/w)

## Table 28. S4S\_TPH\_H register

| TPH_H_7 TPH_H_6   | TPH_H_5   | TPH_H_4   | TPH_H_3   | TPH_H_2   | TPH_H_1   | TPH_H_0   |
|-------------------|-----------|-----------|-----------|-----------|-----------|-----------|

## Table 29. S4S\_TPH\_H register description

S4S time frame expressed in number of samples. Only if the TPH\_H\_SEL bit in S4S\_TPH\_L (04h) is high, is the value of this register is taken into account as described in Equation 1 .

TPH\_H\_[7:0]

## 9.5 S4S\_RR (06h)

Sensor synchronization resolution ratio register (r/w)

## Table 30. S4S\_RR register

| 0   | 0   | 0   | 0   | 0   | 0   | RR_1   | RR_0   |
|-----|-----|-----|-----|-----|-----|--------|--------|

## Table 31. S4S\_RR register description

| RR_[1:0]   | (00: S4S, DT resolution 2 11  ; 01: S4S, DT resolution 2 12  ; 10: S4S, DT resolution 2 13  ; 11: S4S, DT resolution 2 14 )   |
|------------|-------------------------------------------------------------------------------------------------------------------------------|

![Image](datasheet/LSM6DSR_artifacts/image_000093_8691f77bbd3f1b3faa3689f65b4be119724affb01aa09999892edd21e48c061b.png)

166

## 9.6 FIFO\_CTRL1 (07h)

FIFO control register 1 (r/w)

## Table 32. FIFO\_CTRL1 register

| WTM7   | WTM6   | WTM5   | WTM4   | WTM3   | WTM2   | WTM1   | WTM0   |
|--------|--------|--------|--------|--------|--------|--------|--------|

## Table 33. FIFO\_CTRL1 register description

| WTM[7:0]   | FIFO watermark threshold, in conjunction with WTM8 in  FIFO_CTRL2 (08h) 1 LSB = 1 sensor (6 bytes) + TAG (1 byte) written in FIFO Watermark flag rises when the number of bytes written in the FIFO is greater than or  equal to the threshold level.   |
|------------|---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|

## 9.7 FIFO\_CTRL2 (08h)

FIFO control register 2 (r/w)

## Table 34. FIFO\_CTRL2 register

| STOP_ON _WTM   | FIFO_ COMPR_ RT_EN   | 0   | ODRCHG _EN   | 0   | UNCOPTR _RATE_1 UNCOPTR _RATE_0   | WTM8   |
|----------------|----------------------|-----|--------------|-----|-----------------------------------|--------|

## Table 35. FIFO\_CTRL2 register description

| STOP_ON_  WTM         | Sensing chain FIFO stop values memorization at threshold level (0: FIFO depth is not limited (default);  1: FIFO depth is limited to threshold level, defined in  FIFO_CTRL1 (07h)  and  FIFO_CTRL2 (08h) )                                                                                   |
|-----------------------|-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| FIFO_COMPR_ RT_EN (1) | Enables/Disables compression algorithm runtime                                                                                                                                                                                                                                                |
| ODRCHG_EN             | Enables ODR CHANGE virtual sensor to be batched in FIFO                                                                                                                                                                                                                                       |
| UNCOPTR_  RATE_[1:0]  | This field configures the compression algorithm to write non-compressed data at  each rate.  (0: Non-compressed data writing is not forced; 1: Non-compressed data every 8 batch data rate; 2: Non-compressed data every 16 batch data rate; 3: Non-compressed data every 32 batch data rate) |
| WTM8                  | FIFO watermark threshold, in conjunction with WTM_FIFO[7:0] in  FIFO_CTRL1  (07h) 1 LSB = 1 sensor (6 bytes) + TAG (1 byte) written in FIFO Watermark flag rises when the number of bytes written in the FIFO is greater than  or equal to the threshold level.                               |

1. This bit is effective if the FIFO\_COMPR\_EN bit of EMB\_FUNC\_EN\_B (05h) is set to 1.

![Image](datasheet/LSM6DSR_artifacts/image_000094_10f8bafe388b00350753fc96447d0756b350682017034ee364747d0f9d77aa52.png)

## 9.8 FIFO\_CTRL3 (09h)

FIFO control register 3 (r/w)

![Image](datasheet/LSM6DSR_artifacts/image_000095_8691f77bbd3f1b3faa3689f65b4be119724affb01aa09999892edd21e48c061b.png)

## Table 36. FIFO\_CTRL3 register

| BDR_ GY_3   | BDR_ GY_2   | BDR_ GY_1   | BDR_ GY_0   | BDR_ XL_3   | BDR_ XL_2   | BDR_ XL_1   | BDR_ XL_0   |
|-------------|-------------|-------------|-------------|-------------|-------------|-------------|-------------|

## Table 37. FIFO\_CTRL3 register description

| BDR_GY_[3:0]   | Selects Batching Data Rate (writing frequency in FIFO) for gyroscope data.  (0000: Gyro not batched in FIFO (default); 0001: 12.5 Hz; 0010: 26 Hz; 0011: 52 Hz; 0100: 104 Hz; 0101: 208 Hz; 0110: 417 Hz; 0111: 833 Hz; 1000: 1667 Hz; 1001: 3333 Hz; 1010: 6667 Hz; 1011: 6.5 Hz; 1100-1111: not allowed)              |
|----------------|-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| BDR_XL_[3:0]   | Selects Batching Data Rate (writing frequency in FIFO) for accelerometer data.  (0000: Accelerometer not batched in FIFO (default); 0001: 12.5 Hz; 0010: 26 Hz; 0011: 52 Hz; 0100: 104 Hz; 0101: 208 Hz; 0110: 417 Hz; 0111: 833 Hz; 1000: 1667 Hz; 1001: 3333 Hz; 1010: 6667 Hz; 1011: 1.6 Hz; 1100-1111: not allowed) |

166

## 9.9 FIFO\_CTRL4 (0Ah)

FIFO control register 4 (r/w)

## Table 38. FIFO\_CTRL4 register

| DEC_TS_ BATCH_1   | DEC_TS_ BATCH_0   | ODR_T_ BATCH_1   | ODR_T_ BATCH_0   | 0   | FIFO_ MODE2   | FIFO_ MODE1   | FIFO_ MODE0   |
|-------------------|-------------------|------------------|------------------|-----|---------------|---------------|---------------|

## Table 39. FIFO\_CTRL4 register description

| DEC_TS_  BATCH_[1:0]   | Selects decimation for timestamp batching in FIFO. Writing rate will be the maximum  rate between XL and GYRO BDR divided by decimation decoder. (00: Timestamp not batched in FIFO (default); 01: Decimation 1: max(BDR_XL[Hz],BDR_GY[Hz]) [Hz]; 10: Decimation 8: max(BDR_XL[Hz],BDR_GY[Hz])/8 [Hz]; 11: Decimation 32: max(BDR_XL[Hz],BDR_GY[Hz])/32 [Hz])                                                                                                                                                     |
|------------------------|-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| ODR_T_  BATCH_[1:0]    | Selects batching data rate (writing frequency in FIFO) for temperature data (00: Temperature not batched in FIFO (default); 01: 1.6 Hz; 10: 12.5 Hz; 11: 52 Hz)                                                                                                                                                                                                                                                                                                                                                   |
| FIFO_  MODE[2:0]       | FIFO mode selection (000: Bypass mode: FIFO disabled; 001: FIFO mode: stops collecting data when FIFO is full; 010: Reserved; 011: Continuous-to-FIFO mode: Continuous mode until trigger is deasserted, then  FIFO mode; 100: Bypass-to-Continuous mode: Bypass mode until trigger is deasserted, then  Continuous mode; 101: Reserved; 110: Continuous mode: if the FIFO is full, the new sample overwrites the older one; 111: Bypass-to-FIFO mode: Bypass mode until trigger is deasserted, then FIFO  mode.) |

![Image](datasheet/LSM6DSR_artifacts/image_000096_10f8bafe388b00350753fc96447d0756b350682017034ee364747d0f9d77aa52.png)

## 9.10 COUNTER\_BDR\_REG1 (0Bh)

Counter batch data rate register 1 (r/w)

## Table 40. COUNTER\_BDR\_REG1 register

| dataready _pulsed   | RST_ COUNTER _BDR   | TRIG_ COUNTER _BDR   | 0   | 0   | CNT_BDR _TH_10   | CNT_BDR _TH_9   | CNT_BDR _TH_8   |
|---------------------|---------------------|----------------------|-----|-----|------------------|-----------------|-----------------|

## Table 41. COUNTER\_BDR\_REG1 register description

| dataready_pulsed    | Enables pulsed data-ready mode (0: Data-ready latched mode (returns to 0 only after an interface reading)  (default);  1: Data-ready pulsed mode (the data ready pulses are 75  μ s long)                                                                             |
|---------------------|-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| RST_  COUNTER_BDR   | Resets the internal counter of batching events for a single sensor. This bit is automatically reset to zero if it was set to '1'.                                                                                                                                     |
| TRIG_  COUNTER_BDR  | Selects the trigger for the internal counter of batching events between XL and  gyro. (0: XL batching event; 1: GYRO batching event)                                                                                                                                  |
| CNT_BDR_TH_  [10:8] | In conjunction with CNT_BDR_TH_[7:0] in  COUNTER_BDR_REG2 (0Ch) ,  sets the threshold for the internal counter of batching events. When this  counter reaches the threshold, the counter is reset and the  COUNTER_BDR_IA flag in  FIFO_STATUS2 (3Bh)  is set to '1'. |

## 9.11 COUNTER\_BDR\_REG2 (0Ch)

Counter batch data rate register 2 (r/w)

## Table 42. COUNTER\_BDR\_REG2 register

| CNT_BDR _TH_7   | CNT_BDR _TH_6   | CNT_BDR _TH_5   | CNT_BDR _TH_4   | CNT_BDR _TH_3   | CNT_BDR _TH_2   | CNT_BDR _TH_1   | CNT_BDR _TH_0   |
|-----------------|-----------------|-----------------|-----------------|-----------------|-----------------|-----------------|-----------------|

## Table 43. COUNTER\_BDR\_REG2 register description

| CNT_BDR_TH_  [7:0]   | In conjunction with CNT_BDR_TH_[10:8] in  COUNTER_BDR_REG1 (0Bh) , sets  the threshold for the internal counter of batching events. When this counter  reaches the threshold, the counter is reset and the COUNTER_BDR_IA flag in  FIFO_STATUS2 (3Bh)  is set to '1'.   |
|----------------------|-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|

![Image](datasheet/LSM6DSR_artifacts/image_000097_81b1fdb2ba39ec033d9f12ea0ba1fac2ddaf325812aa64320c1a69cb77f98c32.png)

166

## 9.12 INT1\_CTRL (0Dh)

INT1 pin control register (r/w)

Each bit in this register enables a signal to be carried out on INT1 when the MIPI I3C SM dynamic address is not assigned (I 2 C or SPI is used). Some bits can be also used to trigger an IBI (In-Band Interrupt) when the MIPI I3C SM  interface is used. The output of the pin will be the OR combination of the signals selected here and in MD1\_CFG (5Eh) .

## Table 44. INT1\_CTRL register

| DEN_ DRDY_ flag   | INT1_CNT _BDR   | INT1_ FIFO _FULL   | INT1_ FIFO_ OVR   | INT1_ FIFO_TH   | INT1_ BOOT   | INT1_ DRDY_G   | INT1_ DRDY_XL   |
|-------------------|-----------------|--------------------|-------------------|-----------------|--------------|----------------|-----------------|

## Table 45. INT1\_CTRL register description

| DEN_DRDY_flag   | Sends DEN_DRDY (DEN stamped on Sensor Data flag) to INT1 pin                                                                            |
|-----------------|-----------------------------------------------------------------------------------------------------------------------------------------|
| INT1_CNT_  BDR  | Enables COUNTER_BDR_IA interrupt on INT1                                                                                                |
| INT1_FIFO_FULL  | Enables FIFO full flag interrupt on INT1 pin. It can be also used to trigger an IBI when the MIPI I3C SM  interface is used.            |
| INT1_FIFO_OVR   | Enables FIFO overrun interrupt on INT1 pin. It can be also used to trigger an  IBI when the MIPI I3C SM  interface is used.             |
| INT1_FIFO_TH    | Enables FIFO threshold interrupt on INT1 pin. It can be also used to trigger  an IBI when the MIPI I3C SM  interface is used.           |
| INT1_BOOT       | Enables boot status on INT1 pin                                                                                                         |
| INT1_  DRDY_G   | Enables gyroscope data-ready interrupt on INT1 pin. It can be also used to trigger an IBI when the MIPI I3C SM  interface is used.      |
| INT1_  DRDY_XL  | Enables accelerometer data-ready interrupt on INT1 pin. It can be also used  to trigger an IBI when the MIPI I3C SM  interface is used. |

![Image](datasheet/LSM6DSR_artifacts/image_000098_98c05a3dae1801461f59929158907dd8ad7256cd487523cdff03cc121134b9b9.png)

## 9.13 INT2\_CTRL (0Eh)

INT2 pin control register (r/w)

Each bit in this register enables a signal to be carried out on INT2 when the MIPI I3C SM dynamic address in not assigned (I 2 C or SPI is used). Some bits can be also used to trigger an IBI when the MIPI I3C SM  interface is used. The output of the pin will be the OR combination of the signals selected here and in MD2\_CFG (5Fh) .

## Table 46. INT2\_CTRL register

| 0   | INT2_CNT _BDR   | INT2_ FIFO_ FULL   | INT2_ FIFO_ OVR   | INT2_ FIFO_TH   | INT2_DRDY _TEMP   | INT2_ DRDY_G   | INT2_ DRDY_XL   |
|-----|-----------------|--------------------|-------------------|-----------------|-------------------|----------------|-----------------|

## Table 47. INT2\_CTRL register description

| INT2_CNT_BDR   | Enables COUNTER_BDR_IA interrupt on INT2                                                                                                                                               |
|----------------|----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| INT2_FIFO_FULL | Enables FIFO full flag interrupt on INT2 pin                                                                                                                                           |
| INT2_FIFO_OVR  | Enables FIFO overrun interrupt on INT2 pin                                                                                                                                             |
| INT_FIFO_TH    | Enables FIFO threshold interrupt on INT2 pin                                                                                                                                           |
| INT2_DRDY_TEMP | Enables temperature sensor data-ready interrupt on INT2 pin. It can be also used to trigger an IBI when the MIPI I3C SM  interface is used and  INT2_ON_INT1 = '1' in  CTRL4_C (13h) . |
| INT2_DRDY_G    | Gyroscope data-ready interrupt on INT2 pin                                                                                                                                             |
| INT2_DRDY_XL   | Accelerometer data-ready interrupt on INT2 pin                                                                                                                                         |

## 9.14 WHO\_AM\_I (0Fh)

WHO\_AM\_I register (r). This is a read-only register. Its value is fixed at 6Bh.

## Table 48. WhoAmI register

| 0   | 1   | 1   | 0   | 1   | 0   | 1   |
|-----|-----|-----|-----|-----|-----|-----|

![Image](datasheet/LSM6DSR_artifacts/image_000099_81b1fdb2ba39ec033d9f12ea0ba1fac2ddaf325812aa64320c1a69cb77f98c32.png)

166

## 9.15 CTRL1\_XL (10h)

Accelerometer control register 1 (r/w)

## Table 49. CTRL1\_XL register

| ODR_XL3   | ODR_XL2   | ODR_XL1   | ODR_XL0   | FS1_XL   | FS0_XL   | LPF2_XL_ EN   | 0   |
|-----------|-----------|-----------|-----------|----------|----------|---------------|-----|

## Table 50. CTRL1\_XL register description

| ODR_XL[3:0]   | Accelerometer ODR selection (see  Table 50 )                                                                                                                    |
|---------------|-----------------------------------------------------------------------------------------------------------------------------------------------------------------|
| FS[1:0]_XL    | Accelerometer full-scale selection. Default value: 00. (00: ±2  g ; 01: ±16  g ; 10: ±4  g ; 11: ±8  g )                                                        |
| LPF2_XL_EN    | Accelerometer high-resolution selection  (0: output from first stage digital filtering selected (default); 1: output from LPF2 second filtering stage selected) |

Table 51. Accelerometer ODR register setting

|   ODR_ XL3 |   ODR_ XL2 | ODR_ XL1   | ODR_ XL0   | ODR selection [Hz] when  XL_HM_MODE = 1 in  CTRL6_C (15h)   | ODR selection [Hz] when  XL_HM_MODE = 0 in  CTRL6_C (15h)   |
|------------|------------|------------|------------|-------------------------------------------------------------|-------------------------------------------------------------|
|          0 |          0 | 0          | 0          | Power-down                                                  | Power-down                                                  |
|          1 |          0 | 1          | 1          | 1.6 Hz (low power only)                                     | 12.5 Hz (high performance)                                  |
|          0 |          0 | 0          | 1          | 12.5 Hz (low power)                                         | 12.5 Hz (high performance)                                  |
|          0 |          0 | 1          | 0          | 26 Hz (low power)                                           | 26 Hz (high performance)                                    |
|          0 |          0 | 1          | 1          | 52 Hz (low power)                                           | 52 Hz (high performance)                                    |
|          0 |          1 | 0          | 0          | 104 Hz (normal mode)                                        | 104 Hz (high performance)                                   |
|          0 |          1 | 0          | 1          | 208 Hz (normal mode)                                        | 208 Hz (high performance)                                   |
|          0 |          1 | 1          | 0          | 416 Hz (high performance)                                   | 416 Hz (high performance)                                   |
|          0 |          1 | 1          | 1          | 833 Hz (high performance)                                   | 833 Hz (high performance)                                   |
|          1 |          0 | 0          | 0          | 1.66 kHz (high performance)                                 | 1.66 kHz (high performance)                                 |
|          1 |          0 | 0          | 1          | 3.33 kHz (high performance)                                 | 3.33 kHz (high performance)                                 |
|          1 |          0 | 1          | 0          | 6.66 kHz (high performance)                                 | 6.66 kHz (high performance)                                 |
|          1 |          1 | x          | x          | Not allowed                                                 | Not allowed                                                 |

![Image](datasheet/LSM6DSR_artifacts/image_000100_10f8bafe388b00350753fc96447d0756b350682017034ee364747d0f9d77aa52.png)

## 9.16 CTRL2\_G (11h)

Gyroscope control register 2 (r/w)

## Table 52. CTRL2\_G register

| ODR_G3   | ODR_G2   | ODR_G1   | ODR_G0   | FS1_G   | FS0_G   | FS_125   | FS_4000   |
|----------|----------|----------|----------|---------|---------|----------|-----------|

## Table 53. CTRL2\_G register description

| ODR_G[3:0]   | Gyroscope output data rate selection. Default value: 0000 (Refer to  Table 53 )                                    |
|--------------|--------------------------------------------------------------------------------------------------------------------|
| FS[1:0]_G    | Gyroscope UI chain full-scale selection (00: 250 dps; 01: 500 dps; 10: 1000 dps; 11: 2000 dps)                     |
| FS_125       | Selects gyro UI chain full-scale 125 dps (0: FS selected through bits FS[1:0]_G; 1: FS set to 125 dps)             |
| FS_4000 (1)  | Selects gyro UI chain full-scale 4000 dps (0: FS selected through bits FS[1:0]_G or FS_125; 1: FS set to 4000 dps) |

1. This bit has to be set to 0 when the OIS chain is ON (OIS\_EN\_SPI2 bit =1 in CTRL1\_OIS (70h) )

Table 54. Gyroscope ODR configuration setting

|   ODR_G3 |   ODR_G2 |   ODR_G1 |   ODR_G0 | ODR [Hz] when  G_HM_MODE = 1 in  CTRL7_G (16h)   | ODR [Hz] when  G_HM_MODE = 0 in  CTRL7_G (16h)   |
|----------|----------|----------|----------|--------------------------------------------------|--------------------------------------------------|
|        0 |        0 |        0 |        0 | Power down                                       | Power down                                       |
|        0 |        0 |        0 |        1 | 12.5 Hz (low power)                              | 12.5 Hz (high performance)                       |
|        0 |        0 |        1 |        0 | 26 Hz (low power)                                | 26 Hz (high performance)                         |
|        0 |        0 |        1 |        1 | 52 Hz (low power)                                | 52 Hz (high performance)                         |
|        0 |        1 |        0 |        0 | 104 Hz (normal mode)                             | 104 Hz (high performance)                        |
|        0 |        1 |        0 |        1 | 208 Hz (normal mode)                             | 208 Hz (high performance)                        |
|        0 |        1 |        1 |        0 | 416 Hz (high performance)                        | 416 Hz (high performance)                        |
|        0 |        1 |        1 |        1 | 833 Hz (high performance)                        | 833 Hz (high performance)                        |
|        1 |        0 |        0 |        0 | 1.66 kHz (high performance)                      | 1.66 kHz (high performance)                      |
|        1 |        0 |        0 |        1 | 3.33 kHz (high performance                       | 3.33 kHz (high performance)                      |
|        1 |        0 |        1 |        0 | 6.66 kHz (high performance                       | 6.66 kHz (high performance)                      |
|        1 |        0 |        1 |        1 | Not available                                    | Not available                                    |

![Image](datasheet/LSM6DSR_artifacts/image_000101_820e04c09ff3e2ad1bda2ac9690c2059877db511187c2b811ac2bfec2a00e17f.png)

166

## 9.17 CTRL3\_C (12h)

Control register 3 (r/w)

## Table 55. CTRL3\_C register

| BOOT   | BDU   | H_LACTIVE   | PP_OD   | SIM   | IF_INC   | 0   | SW_RESET   |
|--------|-------|-------------|---------|-------|----------|-----|------------|

## Table 56. CTRL3\_C register description

| BOOT      | Reboots memory content. Default value: 0 (0: normal mode; 1: reboot memory content)  This bit is automatically cleared.                                      |
|-----------|--------------------------------------------------------------------------------------------------------------------------------------------------------------|
| BDU       | Block Data Update. Default value: 0 (0: continuous update; 1: output registers are not updated until MSB and LSB have been read)                             |
| H_LACTIVE | Interrupt activation level. Default value: 0 (0: interrupt output pins active high; 1: interrupt output pins active low)                                     |
| PP_OD     | Push-pull/open-drain selection on INT1 and INT2 pins. Default value: 0 (0: push-pull mode; 1: open-drain mode)                                               |
| SIM       | SPI Serial Interface Mode selection. Default value: 0  (0: 4-wire interface; 1: 3-wire interface)                                                            |
| IF_INC    | Register address automatically incremented during a multiple byte access with a  serial interface (I 2 C or SPI). Default value: 1 (0: disabled; 1: enabled) |
| SW_RESET  | Software reset. Default value: 0 (0: normal mode; 1: reset device)  This bit is automatically cleared.                                                       |

![Image](datasheet/LSM6DSR_artifacts/image_000102_17e718dabbd2b6b559d66abec2c19f69ee416f7cdf4ed16b3413a516b2cebe86.png)

## 9.18 CTRL4\_C (13h)

Control register 4 (r/w)

![Image](datasheet/LSM6DSR_artifacts/image_000103_81b1fdb2ba39ec033d9f12ea0ba1fac2ddaf325812aa64320c1a69cb77f98c32.png)

## Table 57. CTRL4\_C register

| 0   | SLEEP_G   | INT2_on_ INT1   | 0   | DRDY_ MASK   | I2C_disable   | LPF1_ SEL_G   | 0   |
|-----|-----------|-----------------|-----|--------------|---------------|---------------|-----|

## Table 58. CTRL4\_C register description

| SLEEP_G      | Enables gyroscope Sleep mode. Default value:0 (0: disabled; 1: enabled)                                                                                                            |
|--------------|------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| INT2_on_INT1 | All interrupt signals available on INT1 pin enable. Default value: 0 (0: interrupt signals divided between INT1 and INT2 pins;   1: all interrupt signals in logic or on INT1 pin) |
| DRDY_MASK    | Enables data available (0: disabled; 1: mask DRDY on pin (both XL & Gyro) until filter settling ends (XL and Gyro  independently masked).                                          |
| I2C_disable  | Disables I 2 C interface. Default value: 0 (0: SPI, I 2 C and MIPI I3C SM  interfaces enabled (default); 1: I 2 C interface disabled)                                              |
| LPF1_SEL_G   | Enables gyroscope digital LPF1 if auxiliary SPI is disabled; the bandwidth can be selected through FTYPE [2:0] in  CTRL6_C (15h) . (0: disabled; 1: enabled)                       |

166

## 9.19 CTRL5\_C (14h)

Control register 5 (r/w)

## Table 59. CTRL5\_C register

| 0   | ROUNDING1 ROUNDING0   | 0   | ST1_G   | ST0_G   | ST1_XL   | ST0_XL   |
|-----|-----------------------|-----|---------|---------|----------|----------|

## Table 60. CTRL5\_C register description

| ROUNDING[1:0]   | Circular burst-mode (rounding) read from the output registers. Default value: 00 (00: no rounding;   01: accelerometer only;   10: gyroscope only;   11: gyroscope + accelerometer)   |
|-----------------|---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| ST[1:0]_G       | Angular rate sensor self-test enable. Default value: 00 (00: Self-test disabled; Other: refer to  Table 60 )                                                                          |
| ST[1:0]_XL      | Linear acceleration sensor self-test enable. Default value: 00 (00: Self-test disabled; Other: refer to  Table 61 )                                                                   |

## Table 61. Angular rate sensor self-test mode selection

|   ST1_G |   ST0_G | Self-test mode          |
|---------|---------|-------------------------|
|       0 |       0 | Normal mode             |
|       0 |       1 | Positive sign self-test |
|       1 |       0 | Not allowed             |
|       1 |       1 | Negative sign self-test |

## Table 62. Linear acceleration sensor self-test mode selection

|   ST1_XL |   ST0_XL | Self-test mode          |
|----------|----------|-------------------------|
|        0 |        0 | Normal mode             |
|        0 |        1 | Positive sign self-test |
|        1 |        0 | Negative sign self-test |
|        1 |        1 | Not allowed             |

![Image](datasheet/LSM6DSR_artifacts/image_000104_17e718dabbd2b6b559d66abec2c19f69ee416f7cdf4ed16b3413a516b2cebe86.png)

## 9.20 CTRL6\_C (15h)

Control register 6 (r/w)

## Table 63. CTRL6\_C register

| TRIG_EN   | LVL1_EN   | LVL2_EN   | XL_HM_MODE   | USR_ OFF_W   | FTYPE_2   | FTYPE_1   | FTYPE_0   |
|-----------|-----------|-----------|--------------|--------------|-----------|-----------|-----------|

## Table 64. CTRL6\_C register description

| TRIG_EN    | DEN data edge-sensitive trigger enable. Refer to  Table 64 .                                                                                                          |
|------------|-----------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| LVL1_EN    | DEN data level-sensitive trigger enable. Refer to  Table 64 .                                                                                                         |
| LVL2_EN    | DEN level-sensitive latched enable. Refer to Table 64 .                                                                                                               |
| XL_HM_MODE | High-performance operating mode disable for accelerometer. Default value: 0 (0: high-performance operating mode enabled; 1: high-performance operating mode disabled) |
| USR_OFF_W  | Weight of XL user offset bits of registers  X_OFS_USR (73h) ,  Y_OFS_USR (74h) ,  Z_OFS_USR (75h) 0 = 2 -10 g /LSB 1 = 2 -6 g /LSB                                    |
| FTYPE[2:0] | Gyroscope's low-pass filter (LPF1) bandwidth selection  Table 64  shows the selectable bandwidth values (available if auxiliary SPI is  disabled).                    |

Table 65. Trigger mode selection

|   TRIG_EN, LVL1_EN, LVL2_EN | Trigger mode                                 |
|-----------------------------|----------------------------------------------|
|                         100 | Edge-sensitive trigger mode is selected      |
|                         010 | Level-sensitive trigger mode is selected     |
|                         011 | Level-sensitive latched mode is selected     |
|                         110 | Level-sensitive FIFO enable mode is selected |

Table 66. Gyroscope LPF1 bandwidth selection

|   FTYPE [2:0] |   12.5 Hz |   26 Hz |   52 Hz |   104 Hz |   208 Hz |   416 Hz |   833 Hz |   1.67 kHz | 3.33 kHz   | 6.67 kHz   |
|---------------|-----------|---------|---------|----------|----------|----------|----------|------------|------------|------------|
|           000 |       4.3 |     8.3 |    16.7 |     33   |     67   |    133   |    222   |      274   | 292        | 297        |
|           001 |       4.3 |     8.3 |    16.7 |     33   |     67   |    128   |    186   |      212   | 220        | 223        |
|           010 |       4.3 |     8.3 |    16.7 |     33   |     67   |    112   |    140   |      150   | 153        | 154        |
|           011 |       4.3 |     8.3 |    16.7 |     33   |     67   |    134   |    260   |      390   | 451        | 470        |
|           100 |       4.3 |     8.3 |    16.7 |     34   |     62   |     86   |     96   |       90   | NA         | NA         |
|           101 |       4.3 |     8.3 |    16.9 |     31   |     43   |     48   |     49   |       50   | NA         | NA         |
|           110 |       4.3 |     8.3 |    13.4 |     19   |     23   |     24.6 |     25   |       25   | NA         | NA         |
|           111 |       4.3 |     8.3 |     9.8 |     11.6 |     12.2 |     12.4 |     12.6 |       12.6 | NA         | NA         |

![Image](datasheet/LSM6DSR_artifacts/image_000105_f0aa998c982199f392a7748774311f144fec7e62d4040ff3d8c7ff7bd79c638c.png)

166

## 9.21 CTRL7\_G (16h)

Control register 7 (r/w)

## Table 67. CTRL7\_G register

| G_HM_ MODE   | HP_EN_G   | HPM1_G   | HPM0_G   | 0 (1)   | OIS_ON_EN   | USR_ OFF_ON _ OUT   | OIS_ON   |
|--------------|-----------|----------|----------|---------|-------------|---------------------|----------|

1. This bit must be set to '0' for the correct operation of the device.

## Table 68. CTRL7\_G register description

| G_HM_MODE         | Disables high-performance operating mode for gyroscope. Default: 0 (0: high-performance operating mode enabled; 1: high-performance operating mode disabled)                                                                                                                    |
|-------------------|---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| HP_EN_G           | Enables gyroscope digital high-pass filter. The filter is enabled only if the gyro is  in HP mode. Default value: 0 (0: HPF disabled; 1: HPF enabled)                                                                                                                           |
| HPM_G[1:0]        | Gyroscope digital HP filter cutoff selection. Default: 00 (00: 16 mHz; 01: 65 mHz; 10: 260 mHz; 11: 1.04 Hz)                                                                                                                                                                    |
| OIS_ON_EN (1)     | Selects how to enable and disable the OIS chain, after first configuration and  enabling through SPI2. (0: OIS chain is enabled/disabled with SPI2 interface; 1: OIS chain is enabled/disabled with primary interface)                                                          |
| USR_OFF_  ON_ OUT | Enables accelerometer user offset correction block; it's valid for the low-pass  path - see    Figure 17: Accelerometer composite filter . Default value: 0   (0: accelerometer user offset correction block bypassed;   1: accelerometer user offset correction block enabled) |
| OIS_ON (1)        | Enables/disables the OIS chain from primary interface when the OIS_ON_EN bit   is '1'. (0: OIS disabled; 1: OIS enabled)                                                                                                                                                        |

1. First, enabling OIS and OIS configurations must be done through SPI2, with OIS\_ON\_EN and OIS\_ON set to '0'.

![Image](datasheet/LSM6DSR_artifacts/image_000106_10f8bafe388b00350753fc96447d0756b350682017034ee364747d0f9d77aa52.png)

## 9.22 CTRL8\_XL (17h)

Control register 8 (r/w)

## Table 69. CTRL8\_XL register

| HPCF_XL _2   | HPCF_XL _1   | HPCF_XL _0   | HP_REF_ MODE_XL   | FASTSETTL _MODE_XL   | HP_SLOPE _XL_EN   | 0 (1)   | LOW_PASS _ON_6D   |
|--------------|--------------|--------------|-------------------|----------------------|-------------------|---------|-------------------|

1. This bit must be set to '0' for the correct operation of the device.

## Table 70. CTRL8\_XL register description

| HPCF_XL_[2:0]       | Accelerometer LPF2 and HP filter configuration and cutoff setting. Refer to  Table 70 .                                                                                                                                |
|---------------------|------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| HP_REF_  MODE_XL    | Enables accelerometer high-pass filter reference mode (valid for high-pass path -  HP_SLOPE_XL_EN bit must be '1'). Default value: 0   (0: disabled, 1: enabled (1) )                                                  |
| FASTSETTL  _MODE_XL | Enables accelerometer LPF2 and HPF fast-settling mode. The filter sets the  second samples after writing this bit. Active only during device exit from power-  down mode. Default value: 0   (0: disabled, 1: enabled) |
| HP_SLOPE_  XL_EN    | Accelerometer slope filter / high-pass filter selection. Refer to    Figure 25 .                                                                                                                                       |
| LOW_PASS  _ON_6D    | LPF2 on 6D function selection. Refer to    Figure 25 . Default value: 0 (0: ODR/2 low-pass filtered data sent to 6D interrupt function;   1: LPF2 output data sent to 6D interrupt function)                           |

1. When enabled, the first output data have to be discarded.

Table 71. Accelerometer bandwidth configurations

| Filter type   |   HP_SLOPE_ XL_EN | LPF2_XL_EN   | HPCF_XL_[2:0]   | Bandwidth (1)   |
|---------------|-------------------|--------------|-----------------|-----------------|
| Low pass      |                 0 | 0            | -               | ODR/2           |
| Low pass      |                 0 |              | 000             | ODR/4           |
| Low pass      |                 0 |              | 001             | ODR/10          |
| Low pass      |                 0 |              | 010             | ODR/20          |
| Low pass      |                 0 | 1            | 011             | ODR/45          |
| Low pass      |                 0 |              | 100             | ODR/100         |
| Low pass      |                 0 |              | 101             | ODR/200         |
| Low pass      |                 0 |              | 110             | ODR/400         |
| Low pass      |                 0 |              | 111             | ODR/800         |
| High pass     |                 1 | -            | 000             | SLOPE (ODR/4)   |
| High pass     |                 1 | -            | 001             | ODR/10          |
| High pass     |                 1 | -            | 010             | ODR/20          |
| High pass     |                 1 | -            | 011             | ODR/45          |
| High pass     |                 1 | -            | 100             | ODR/100         |
| High pass     |                 1 | -            | 101             | ODR/200         |
| High pass     |                 1 | -            | 110             | ODR/400         |
| High pass     |                 1 | -            | 111             | ODR/800         |

1. Typical value for ODR up to 833 Hz

![Image](datasheet/LSM6DSR_artifacts/image_000107_8691f77bbd3f1b3faa3689f65b4be119724affb01aa09999892edd21e48c061b.png)

166

Figure 25. Accelerometer block diagram

![Image](datasheet/LSM6DSR_artifacts/image_000108_d6a0ecc4d3a028d014cfa2983d9cc1e12de4073c2e78abe5c119d2c6369c4d95.png)

1. The cutoff value of the LPF1 output is ODR/2 when the accelerometer is in high-performance mode and ODR up to 833 Hz. This value is equal to 780 Hz when the accelerometer is in low-power or normal mode.

![Image](datasheet/LSM6DSR_artifacts/image_000109_10f8bafe388b00350753fc96447d0756b350682017034ee364747d0f9d77aa52.png)

## 9.23 CTRL9\_XL (18h)

Control register 9 (r/w)

![Image](datasheet/LSM6DSR_artifacts/image_000110_8691f77bbd3f1b3faa3689f65b4be119724affb01aa09999892edd21e48c061b.png)

TIMESTAMP\_EN

## Table 72. CTRL9\_XL register

| DEN_X   | DEN_Y   | DEN_Z DEN_XL_G DEN_XL_EN   | DEN_LH   | I3C_disable   | 0 (1)   |
|---------|---------|----------------------------|----------|---------------|---------|

1. This bit must be set to '0' for the correct operation of the device.

## Table 73. CTRL9\_XL register description

| DEN_X       | DEN value stored in LSB of X-axis. Default value: 1   (0: DEN not stored in X-axis LSB; 1: DEN stored in X-axis LSB)                                                                                 |
|-------------|------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| DEN_Y       | DEN value stored in LSB of Y-axis. Default value: 1   (0: DEN not stored in Y-axis LSB; 1: DEN stored in Y-axis LSB)                                                                                 |
| DEN_Z       | DEN value stored in LSB of Z-axis. Default value: 1   (0: DEN not stored in Z-axis LSB; 1: DEN stored in Z-axis LSB)                                                                                 |
| DEN_XL_G    | DEN stamping sensor selection. Default value: 0   (0: DEN pin info stamped in the gyroscope axis selected by bits [7:5];   1: DEN pin info stamped in the accelerometer axis selected by bits [7:5]) |
| DEN_XL_EN   | Extends DEN functionality to accelerometer sensor. Default value: 0 (0: disabled; 1: enabled)                                                                                                        |
| DEN_LH      | DEN active level configuration. Default value: 0 (0: active low; 1: active high)                                                                                                                     |
| I3C_disable | Disables MIPI I3C SM  communication protocol (1) (0: SPI, I 2 C, MIPI I3C SM  interfaces enabled (default);   1: MIPI I3C SM  interface disabled)                                                    |

1. It is recommended to set this bit to '1' during the initial device configuration phase, when the I3C interface is not used.

## 9.24 CTRL10\_C (19h)

Control register 10 (r/w)

## Table 74. CTRL10\_C register

| 0   | 0   | TIMESTAMP _EN   | 0   | 0   | 0   | 0   | 0   |
|-----|-----|-----------------|-----|-----|-----|-----|-----|

## Table 75. CTRL10\_C register description

Enables timestamp counter. default value: 0

(0: disabled; 1: enabled)

The counter is readable in TIMESTAMP0 (40h), TIMESTAMP1 (41h), TIMESTAMP2 (42h), and TIMESTAMP3 (43h) .

166

## 9.25 ALL\_INT\_SRC (1Ah)

Source register for all interrupts (r)

## Table 76. ALL\_INT\_SRC register

| TIMESTAMP_ ENDCOUNT   | 0   | SLEEP_ CHANGE_ IA   | D6D_IA   | DOUBLE_ TAP   | SINGLE_ TAP   | WU_IA   | FF_IA   |
|-----------------------|-----|---------------------|----------|---------------|---------------|---------|---------|

## Table 77. ALL\_INT\_SRC register description

| TIMESTAMP_ENDCOUNT   | Alerts timestamp overflow within 6.4 ms                                                                                                                                    |
|----------------------|----------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| SLEEP_CHANGE_IA      | Detects change event in activity/inactivity status. Default value: 0 (0: change status not detected; 1: change status detected)                                            |
| D6D_IA               | Interrupt active for change in position of portrait, landscape, face-up,  face-down. Default value: 0 (0: change in position not detected; 1: change in position detected) |
| DOUBLE_TAP           | Double-tap event status. Default value: 0   (0:event not detected, 1: event detected)                                                                                      |
| SINGLE_TAP           | Single-tap event status. Default value:0   (0: event not detected, 1: event detected)                                                                                      |
| WU_IA                | Wake-up event status. Default value: 0   (0: event not detected, 1: event detected)                                                                                        |
| FF_IA                | Free-fall event status. Default value: 0   (0: event not detected, 1: event detected)                                                                                      |

## 9.26 WAKE\_UP\_SRC (1Bh)

Wake-up interrupt source register (r)

## Table 78. WAKE\_UP\_SRC register

| 0   | SLEEP_  CHANGE_ IA   | FF_IA   | SLEEP_ STATE   | WU_IA   | X_WU   | Y_WU   | Z_WU   |
|-----|----------------------|---------|----------------|---------|--------|--------|--------|

Table 79. WAKE\_UP\_SRC register description

| SLEEP_  CHANGE_IA   | Detects change event in activity/inactivity status. Default value: 0   (0: change status not detected; 1: change status detected)      |
|---------------------|----------------------------------------------------------------------------------------------------------------------------------------|
| FF_IA               | Free-fall event detection status. Default: 0 (0: free-fall event not detected; 1: free-fall event detected)                            |
| SLEEP_  STATE       | Sleep event status. Default value: 0 (0: sleep event not detected; 1: sleep event detected)                                            |
| WU_IA               | Wakeup event detection status. Default value: 0 (0: wakeup event not detected; 1: wakeup event detected.)                              |
| X_WU                | Wakeup event detection status on X-axis. Default value: 0 (0: wakeup event on X-axis not detected; 1: wakeup event on X-axis detected) |
| Y_WU                | Wakeup event detection status on Y-axis. Default value: 0 (0: wakeup event on Y-axis not detected; 1: wakeup event on Y-axis detected) |
| Z_WU                | Wakeup event detection status on Z-axis. Default value: 0 (0: wakeup event on Z-axis not detected; 1: wakeup event on Z-axis detected) |

![Image](datasheet/LSM6DSR_artifacts/image_000111_352b8a10e7d3a2267100de29980ed65e1c8d4fd1862c41219deee3d1b5824273.png)

## 9.27 TAP\_SRC (1Ch)

Tap source register (r).

![Image](datasheet/LSM6DSR_artifacts/image_000112_8691f77bbd3f1b3faa3689f65b4be119724affb01aa09999892edd21e48c061b.png)

## Table 80. TAP\_SRC register

| 0   | TAP_IA   | SINGLE_ TAP   | DOUBLE_ TAP   | TAP_SIGN   | X_TAP   | Y_TAP   | Z_TAP   |
|-----|----------|---------------|---------------|------------|---------|---------|---------|

## Table 81. TAP\_SRC register description

| TAP_IA     | Tap event detection status. Default: 0 (0: tap event not detected; 1: tap event detected)                                                                                 |
|------------|---------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| SINGLE_TAP | Single-tap event status. Default value: 0 (0: single tap event not detected; 1: single tap event detected)                                                                |
| DOUBLE_TAP | Double-tap event detection status. Default value: 0 (0: double-tap event not detected; 1: double-tap event detected.)                                                     |
| TAP_SIGN   | Sign of acceleration detected by tap event. Default: 0 (0: positive sign of acceleration detected by tap event;   1: negative sign of acceleration detected by tap event) |
| X_TAP      | Tap event detection status on X-axis. Default value: 0 (0: tap event on X-axis not detected; 1: tap event on X-axis detected)                                             |
| Y_TAP      | Tap event detection status on Y-axis. Default value: 0 (0: tap event on Y-axis not detected; 1: tap event on Y-axis detected)                                             |
| Z_TAP      | Tap event detection status on Z-axis. Default value: 0 (0: tap event on Z-axis not detected; 1: tap event on Z-axis detected)                                             |

## 9.28 D6D\_SRC (1Dh)

Portrait, landscape, face-up and face-down source register (r)

## Table 82. D6D\_SRC register

| DEN_DRDY   | D6D_IA   | ZH   | ZL   | YH   | YL   | XH   | XL   |
|------------|----------|------|------|------|------|------|------|

## Table 83. D6D\_SRC register description

| DEN_  DRDY   | DEN data-ready signal. It is set high when data output is related to the data coming from a  DEN active condition. (1)                                        |
|--------------|---------------------------------------------------------------------------------------------------------------------------------------------------------------|
| D6D_  IA     | Interrupt active for change position portrait, landscape, face-up, face-down. Default value: 0 (0: change position not detected; 1: change position detected) |
| ZH           | Z-axis high event (over threshold). Default value: 0 (0: event not detected; 1: event (over threshold) detected)                                              |
| ZL           | Z-axis low event (under threshold). Default value: 0 (0: event not detected; 1: event (under threshold) detected)                                             |
| YH           | Y-axis high event (over threshold). Default value: 0 (0: event not detected; 1: event (over-threshold) detected)                                              |
| YL           | Y-axis low event (under threshold). Default value: 0 (0: event not detected; 1: event (under threshold) detected)                                             |
| XH           | X-axis high event (over threshold). Default value: 0 (0: event not detected; 1: event (over threshold) detected)                                              |
| XL           | X-axis low event (under threshold). Default value: 0 (0: event not detected; 1: event (under threshold) detected)                                             |

1. The DEN data-ready signal can be latched or pulsed depending on the value of the dataready\_pulsed bit of the COUNTER\_BDR\_REG1 (0Bh) register.

166

## 9.29 STATUS\_REG (1Eh) / STATUS\_SPIAux (1Eh)

The STATUS\_REG register is read by the primary interface SPI/I 2 C &amp; MIPI I3C SM  (r).

## Table 84. STATUS\_REG register

| 0   | 0   | 0   | 0   | 0   | TDA   | GDA   | XLDA   |
|-----|-----|-----|-----|-----|-------|-------|--------|

## Table 85. STATUS\_REG register description

| TDA   | Temperature new data available. Default: 0 (0: no set of data is available at temperature sensor output; 1: a new set of data is available at temperature sensor output)   |
|-------|----------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| GDA   | Gyroscope new data available. Default value: 0 (0: no set of data available at gyroscope output;   1: a new set of data is available at gyroscope output)                  |
| XLDA  | (0: no set of data available at accelerometer output;   1: a new set of data is available at accelerometer output) Accelerometer new data available. Default value: 0      |

The STATUS\_SPIAux register is read by the auxiliary SPI.

## Table 86. STATUS\_SPIAux register

| 0   | 0   | 0   | 0   | 0   | GYRO_ SETTLING   | GDA   | XLDA   |
|-----|-----|-----|-----|-----|------------------|-------|--------|

## Table 87. STATUS\_SPIAux description

| GYRO_  SETTLING   | High when the gyroscope output is in the settling phase                                     |
|-------------------|---------------------------------------------------------------------------------------------|
| GDA               | Gyroscope data available (reset when one of the high parts of the output data is read)      |
| XLDA              | Accelerometer data available (reset when one of the high parts of the output data is  read) |

## 9.30 OUT\_TEMP\_L (20h), OUT\_TEMP\_H (21h)

Temperature data output register (r). L and H registers together express a 16-bit word in two's complement.

## Table 88. OUT\_TEMP\_L register

| Temp7                         | Temp6                         | Temp5                         | Temp4                         | Temp3                         | Temp2                         | Temp1                         | Temp0                         |
|-------------------------------|-------------------------------|-------------------------------|-------------------------------|-------------------------------|-------------------------------|-------------------------------|-------------------------------|
| Table 89. OUT_TEMP_H register | Table 89. OUT_TEMP_H register | Table 89. OUT_TEMP_H register | Table 89. OUT_TEMP_H register | Table 89. OUT_TEMP_H register | Table 89. OUT_TEMP_H register | Table 89. OUT_TEMP_H register | Table 89. OUT_TEMP_H register |
| Temp15                        | Temp14                        | Temp13                        | Temp12                        | Temp11                        | Temp10                        | Temp9                         | Temp8                         |

## Table 90. OUT\_TEMP register description

| Temp[15:0]   | Temperature sensor output data The value is expressed as two's complement sign extended on the MSB.   |
|--------------|-------------------------------------------------------------------------------------------------------|

![Image](datasheet/LSM6DSR_artifacts/image_000113_0bbc370ceb2600108a2c3bb4257f49ad8049f437b9096ba8ada24e1c1904a3f5.png)

## 9.31 OUTX\_L\_G (22h) and OUTX\_H\_G (23h)

Angular rate sensor pitch axis (X) angular rate output register (r). The value is expressed as a 16-bit word in two's complement.

If this register is read by the primary interface, data are according to the full scale and ODR settings ( CTRL2\_G (11h) ) of gyro user interface.

If this register is read by the auxiliary interface, data are according to the full scale and ODR (6.66 kHz) settings of the OIS gyro.

## Table 91. OUTX\_L\_G register

| D7   | D6   | D5   | D4   | D3   | D2   | D1   | D0   |
|------|------|------|------|------|------|------|------|

## Table 92. OUTX\_H\_G register

| D15   | D14   | D13   | D12   | D11   | D10   | D9   | D8   |
|-------|-------|-------|-------|-------|-------|------|------|

## Table 93. OUTX\_H\_G register description

Pitch axis (X) angular rate value

D[15:0] expressed in two's complement and its value depends on the interface used: SPI1/I 2 C/MIPI I3C SM : Gyro UI chain pitch axis output

SPI2: Gyro OIS chain pitch axis output

## 9.32 OUTY\_L\_G (24h) and OUTY\_H\_G (25h)

Angular rate sensor roll axis (Y) angular rate output register (r). The value is expressed as a 16-bit word in two's complement.

If this register is read by the primary interface, data are according to the full scale and ODR settings ( CTRL2\_G (11h) ) of the gyro user interface.

If this register is read by the auxiliary interface, data are according to the full scale and ODR (6.66 kHz) settings of the OIS gyro.

## Table 94. OUTY\_L\_G register

| D7   | D6   | D5   | D4   | D3   | D2   | D1   | D0   |
|------|------|------|------|------|------|------|------|

## Table 95. OUTY\_H\_G register

| D15   | D14   | D13   | D12   | D11   | D10   | D9   | D8   |
|-------|-------|-------|-------|-------|-------|------|------|

## Table 96. OUTY\_H\_G register description

Roll axis (Y) angular rate value

D[15:0] expressed in two's complement and its value depends on the interface used:

SPI1/I 2 C/MIPI I3C SM : Gyro UI chain roll axis output

SPI2: Gyro OIS chain roll axis output

![Image](datasheet/LSM6DSR_artifacts/image_000114_81b1fdb2ba39ec033d9f12ea0ba1fac2ddaf325812aa64320c1a69cb77f98c32.png)

D[15:0]

D[15:0]

166

## 9.33 OUTZ\_L\_G (26h) and OUTZ\_H\_G (27h)

Angular rate sensor yaw axis (Z) angular rate output register (r). The value is expressed as a 16-bit word in two's complement.

If this register is read by the primary interface, data are according to the full scale and ODR settings ( CTRL2\_G (11h) ) of the gyro user interface.

If this register is read by the auxiliary interface, data are according to the full scale and ODR (6.66 kHz) settings of the OIS gyro.

## Table 97. OUTZ\_L\_G register

| D7   | D6   | D5   | D4   | D3   | D2   | D1   | D0   |
|------|------|------|------|------|------|------|------|

## Table 98. OUTZ\_H\_G register

D13

D14

D12

D11

D10

## Table 99. OUTZ\_H\_G register description

Yaw axis (Z) angular rate value

D[15:0] expressed in two's complement and its value depends on the interface used: SPI1/I 2 C/MIPI I3C SM : Gyro UI chain yaw axis output

SPI2: Gyro OIS chain yaw axis output

## 9.34 OUTX\_L\_A (28h) and OUTX\_H\_A (29h)

Linear acceleration sensor X-axis output register (r). The value is expressed as a 16-bit word in two's complement.

If this register is read by the primary interface, data are according to the full-scale and ODR settings ( CTRL1\_XL (10h) ) of the accelerometer user interface.

If this register is read by the auxiliary interface, data are according to the full-scale and ODR (6.66 kHz) settings of the OIS ( CTRL3\_OIS (72h) ).

## Table 100. OUTX\_L\_A register

| D7   | D6   | D5   | D4   | D3   | D2   | D1   | D0   |
|------|------|------|------|------|------|------|------|

## Table 101. OUTX\_H\_A register

| D15   | D14   | D13   | D12   | D11   | D10   | D9   | D8   |
|-------|-------|-------|-------|-------|-------|------|------|

## Table 102. OUTX\_H\_A register description

X-axis linear acceleration value.

D[15:0] expressed in two's complement and its value depends on the interface used: SPI1/I 2 C/MIPI I3C SM : Accelerometer UI chain X-axis output SPI2: Accelerometer OIS chain X-axis output

![Image](datasheet/LSM6DSR_artifacts/image_000115_10f8bafe388b00350753fc96447d0756b350682017034ee364747d0f9d77aa52.png)

D15

D[15:0]

D[15:0]

D9

D8

## 9.35 OUTY\_L\_A (2Ah) and OUTY\_H\_A (2Bh)

Linear acceleration sensor Y-axis output register (r). The value is expressed as a 16-bit word in two's complement.

If this register is read by the primary interface, data are according to the full-scale and ODR settings ( CTRL1\_XL (10h) ) of the accelerometer user interface.

If this register is read by the auxiliary interface, data are according to the full-scale and ODR (6.66 kHz) settings of the OIS ( CTRL3\_OIS (72h) ).

## Table 103. OUTY\_L\_A register

| D7   | D6   | D5   | D4   | D3   | D2   | D1   | D0   |
|------|------|------|------|------|------|------|------|

## Table 104. OUTY\_H\_A register

| D15   | D14   | D13   | D12   | D11   | D10   | D9   | D8   |
|-------|-------|-------|-------|-------|-------|------|------|

## Table 105. OUTY\_H\_A register description

Y-axis linear acceleration value

D[15:0] expressed in two's complement and its value depends on the interface used: SPI1/I 2 C/MIPI I3C SM : Accelerometer UI chain Y-axis output

SPI2: Accelerometer OIS chain Y-axis output

## 9.36 OUTZ\_L\_A (2Ch) and OUTZ\_H\_A (2Dh)

Linear acceleration sensor Z-axis output register (r). The value is expressed as a 16-bit word in two's complement.

If this register is read by the primary interface, data are according to the full-scale and ODR settings ( CTRL1\_XL (10h) ) of the accelerometer user interface.

If this register is read by the auxiliary interface, data are according to the full-scale and ODR (6.66 kHz) settings of the OIS ( CTRL3\_OIS (72h) ).

## Table 106. OUTZ\_L\_A register

| D7   | D6   | D5   | D4   | D3   | D2   | D1   | D0   |
|------|------|------|------|------|------|------|------|

## Table 107. OUTZ\_H\_A register

| D15   | D14   | D13   | D12   | D11   | D10   | D9   | D8   |
|-------|-------|-------|-------|-------|-------|------|------|

## Table 108. OUTZ\_H\_A register description

Z-axis linear acceleration value

D[15:0] expressed in two's complement and its value depends on the interface used: SPI1/I 2 C/MIPI I3C SM : Accelerometer UI chain Z-axis output

SPI2: Accelerometer OIS chain Z-axis output

![Image](datasheet/LSM6DSR_artifacts/image_000116_8691f77bbd3f1b3faa3689f65b4be119724affb01aa09999892edd21e48c061b.png)

D[15:0]

D[15:0]

166

## 9.37 EMB\_FUNC\_STATUS\_MAINPAGE (35h)

Embedded function status register (r).

## Table 109. EMB\_FUNC\_STATUS\_MAINPAGE register

| IS_FSM_LC   | 0   | IS_ SIGMOT   | IS_ TILT   | IS_STEP_ DET   | 0   | 0   | 0   |
|-------------|-----|--------------|------------|----------------|-----|-----|-----|

## Table 110. EMB\_FUNC\_STATUS\_MAINPAGE register description

| IS_FSM_LC   | Interrupt status bit for FSM long counter timeout interrupt event.   (1: interrupt detected; 0: no interrupt)   |
|-------------|-----------------------------------------------------------------------------------------------------------------|
| IS_SIGMOT   | Interrupt status bit for significant motion detection (1: interrupt detected; 0: no interrupt)                  |
| IS_TILT     | Interrupt status bit for tilt detection (1: interrupt detected; 0: no interrupt)                                |
| IS_STEP_DET | Interrupt status bit for step detection (1: interrupt detected; 0: no interrupt)                                |

## 9.38 FSM\_STATUS\_A\_MAINPAGE (36h)

Finite State Machine status register (r).

## Table 111. FSM\_STATUS\_A\_MAINPAGE register

| IS_FSM8   | IS_FSM7   | IS_FSM6   | IS_FSM5   | IS_FSM4   | IS_FSM3   | IS_FSM2   | IS_FSM1   |
|-----------|-----------|-----------|-----------|-----------|-----------|-----------|-----------|

## Table 112. FSM\_STATUS\_A\_MAINPAGE register description

| IS_FSM8   | Interrupt status bit for FSM8 interrupt event.  (1: interrupt detected; 0: no interrupt)   |
|-----------|--------------------------------------------------------------------------------------------|
| IS_FSM7   | Interrupt status bit for FSM7 interrupt event.  (1: interrupt detected; 0: no interrupt)   |
| IS_FSM6   | Interrupt status bit for FSM6 interrupt event.  (1: interrupt detected; 0: no interrupt)   |
| IS_FSM5   | Interrupt status bit for FSM5 interrupt event.  (1: interrupt detected; 0: no interrupt)   |
| IS_FSM4   | Interrupt status bit for FSM4 interrupt event.  (1: interrupt detected; 0: no interrupt)   |
| IS_FSM3   | Interrupt status bit for FSM3 interrupt event.  (1: interrupt detected; 0: no interrupt)   |
| IS_FSM2   | Interrupt status bit for FSM2 interrupt event.  (1: interrupt detected; 0: no interrupt)   |
| IS_FSM1   | Interrupt status bit for FSM1 interrupt event.  (1: interrupt detected; 0: no interrupt)   |

![Image](datasheet/LSM6DSR_artifacts/image_000117_10f8bafe388b00350753fc96447d0756b350682017034ee364747d0f9d77aa52.png)

## 9.39 FSM\_STATUS\_B\_MAINPAGE (37h)

Finite State Machine status register (r).

## Table 113. FSM\_STATUS\_B\_MAINPAGE register

| IS_FSM16 IS_FSM15   | IS_FSM14 IS_FSM13   | IS_FSM12   | IS_FSM11   | IS_FSM10   | IS_FSM9   |
|---------------------|---------------------|------------|------------|------------|-----------|

## Table 114. FSM\_STATUS\_B\_MAINPAGE register description

| IS_FSM16   | Interrupt status bit for FSM16 interrupt event.  (1: interrupt detected; 0: no interrupt)   |
|------------|---------------------------------------------------------------------------------------------|
| IS_FSM15   | Interrupt status bit for FSM15 interrupt event.  (1: interrupt detected; 0: no interrupt)   |
| IS_FSM14   | Interrupt status bit for FSM14 interrupt event.  (1: interrupt detected; 0: no interrupt)   |
| IS_FSM13   | Interrupt status bit for FSM13 interrupt event.  (1: interrupt detected; 0: no interrupt)   |
| IS_FSM12   | Interrupt status bit for FSM12 interrupt event.  (1: interrupt detected; 0: no interrupt)   |
| IS_FSM11   | Interrupt status bit for FSM11 interrupt event.  (1: interrupt detected; 0: no interrupt)   |
| IS_FSM10   | Interrupt status bit for FSM10 interrupt event.  (1: interrupt detected; 0: no interrupt)   |
| IS_FSM9    | Interrupt status bit for FSM9 interrupt event.  (1: interrupt detected; 0: no interrupt)    |

## 9.40 STATUS\_MASTER\_MAINPAGE (39h)

Sensor hub source register (r).

## Table 115. STATUS\_MASTER\_MAINPAGE register

| WR_ ONCE_ DONE   | SLAVE3_ NACK   | SLAVE2_ NACK   | SLAVE1_ NACK   | SLAVE0_ NACK   | 0   | 0   | SENS_HUB_ ENDOP   |
|------------------|----------------|----------------|----------------|----------------|-----|-----|-------------------|

## Table 116. STATUS\_MASTER\_MAINPAGE register description

| WR_ONCE_DONE   | When the bit WRITE_ONCE in  MASTER_CONFIG (14h)  is configured as 1,  this bit is set to 1 when the write operation on slave 0 has been performed  and completed. Default value: 0   |
|----------------|--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| SLAVE3_NACK    | This bit is set to 1 if Not acknowledge occurs on slave 3 communication.  Default value: 0                                                                                           |
| SLAVE2_NACK    | This bit is set to 1 if Not acknowledge occurs on slave 2 communication.  Default value: 0                                                                                           |
| SLAVE1_NACK    | This bit is set to 1 if Not acknowledge occurs on slave 1 communication.  Default value: 0                                                                                           |
| SLAVE0_NACK    | This bit is set to 1 if Not acknowledge occurs on slave 0 communication.  Default value: 0                                                                                           |
| SENS_HUB_ENDOP | Sensor hub communication status. Default value: 0 (0: sensor hub communication not concluded;   1: sensor hub communication concluded)                                               |

![Image](datasheet/LSM6DSR_artifacts/image_000118_8691f77bbd3f1b3faa3689f65b4be119724affb01aa09999892edd21e48c061b.png)

166

## 9.41 FIFO\_STATUS1 (3Ah)

FIFO status register 1 (r)

## Table 117. FIFO\_STATUS1 register

| DIFF_ FIFO_7   | DIFF_ FIFO_6   | DIFF_ FIFO_5   | DIFF_ FIFO_4   | DIFF_ FIFO_3   | DIFF_ FIFO_2   | DIFF_ FIFO_1   | DIFF_ FIFO_0   |
|----------------|----------------|----------------|----------------|----------------|----------------|----------------|----------------|

## Table 118. FIFO\_STATUS1 register description

Number of unread sensor data (TAG + 6 bytes) stored in FIFO In conjunction with DIFF\_FIFO[9:8] in FIFO\_STATUS2 (3Bh).

DIFF\_

FIFO\_[7:0]

## 9.42 FIFO\_STATUS2 (3Bh)

FIFO status register 2 (r)

## Table 119. FIFO\_STATUS2 register

| FIFO_ WTM_IA   | FIFO_ OVR_IA   | FIFO_ FULL_IA   | COUNTER _BDR_IA   | FIFO_OVR_ LATCHED   | 0 (1)   | DIFF_ FIFO_9   | DIFF_ FIFO_8   |
|----------------|----------------|-----------------|-------------------|---------------------|---------|----------------|----------------|

1. This bit must be set to '0' for the correct operation of the device.

## Table 120. FIFO\_STATUS2 register description

| FIFO_  WTM_IA      | FIFO watermark status. Default value: 0 (0: FIFO filling is lower than WTM; 1: FIFO filling is equal to or greater than WTM) Watermark is set through bits WTM[8:0] in  FIFO_CTRL2 (08h)  and  FIFO_CTRL1  (07h) .   |
|--------------------|----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| FIFO_  OVR_IA      | FIFO overrun status. Default value: 0 (0: FIFO is not completely filled; 1: FIFO is completely filled)                                                                                                               |
| FIFO_  FULL_IA     | Smart FIFO full status. Default value: 0 (0: FIFO is not full; 1: FIFO will be full at the next ODR)                                                                                                                 |
| COUNTER_  BDR_IA   | Counter BDR reaches the CNT_BDR_TH_[10:0] threshold set in  COUNTER_BDR_REG1 (0Bh)  and  COUNTER_BDR_REG2 (0Ch) . Default value: 0  This bit is reset when these registers are read.                                 |
| FIFO_OVR_  LATCHED | Latched FIFO overrun status. Default value: 0  This bit is reset when this register is read.                                                                                                                         |
| DIFF_  FIFO_[9:8]  | Number of unread sensor data (TAG + 6 bytes) stored in FIFO. Default value: 00 In conjunction with DIFF_FIFO[7:0] in  FIFO_STATUS1 (3Ah)                                                                             |

![Image](datasheet/LSM6DSR_artifacts/image_000119_10f8bafe388b00350753fc96447d0756b350682017034ee364747d0f9d77aa52.png)

## 9.43 TIMESTAMP0 (40h), TIMESTAMP1 (41h), TIMESTAMP2 (42h), and TIMESTAMP3 (43h)

Timestamp first data output register (r). The value is expressed as a 32-bit word and the bit resolution is 25 μ s.

## Table 121. TIMESTAMP output registers

| D31   | D30   | D29   | D28   | D27   | D26   | D25   | D24   |
|-------|-------|-------|-------|-------|-------|-------|-------|
| D23   | D22   | D21   | D20   | D19   | D18   | D17   | D16   |
| D15   | D14   | D13   | D12   | D11   | D10   | D9    | D8    |
| D7    | D6    | D5    | D4    | D3    | D2    | D1    | D0    |

## Table 122. TIMESTAMP output register description

D[31:0]

Timestamp output registers: 1LSB = 25 μ s

The formula below can be used to calculate a better estimation of the actual timestamp resolution:

TS\_Res = 1 / (40000 + (0.0015 * INTERNAL\_FREQ\_FINE * 40000))

where INTERNAL\_FREQ\_FINE is the content of INTERNAL\_FREQ\_FINE (63h) .

![Image](datasheet/LSM6DSR_artifacts/image_000120_81b1fdb2ba39ec033d9f12ea0ba1fac2ddaf325812aa64320c1a69cb77f98c32.png)

166

## 9.44 TAP\_CFG0 (56h)

Activity/inactivity functions, configuration of filtering, and tap recognition functions (r/w).

## Table 123. TAP\_CFG0 register

| 0   | INT_CLR_ ON_READ   | SLEEP_ STATUS_ ON_INT   | SLOPE_ FDS   | TAP_X_EN   | TAP_Y_EN   | TAP_Z_EN   | LIR   |
|-----|--------------------|-------------------------|--------------|------------|------------|------------|-------|

## Table 124. TAP\_CFG0 register description

| INT_CLR_ON_ READ        | This bit allows immediately clearing the latched interrupts of an event detection  upon the read of the corresponding status register. It must be set to 1 together  with LIR. Default value: 0 (0: latched interrupt signal cleared at the end of the ODR period;   1: latched interrupt signal immediately cleared)   |
|-------------------------|-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| SLEEP_  STATUS_ON_  INT | Activity/inactivity interrupt mode configuration. If INT1_SLEEP_CHANGE or INT2_SLEEP_CHANGE bits are enabled, drives  the sleep status or sleep change on the INT pins. Default value: 0  (0: sleep change notification on INT pins; 1: sleep status reported on INT pins)                                              |
| SLOPE_FDS               | HPF or SLOPE filter selection on wake-up and Activity/Inactivity functions.  Default value: 0 ( 0: SLOPE filter applied; 1: HPF applied)                                                                                                                                                                                |
| TAP_X_EN                | Enable X direction in tap recognition. Default value: 0 (0: X direction disabled; 1: X direction enabled)                                                                                                                                                                                                               |
| TAP_Y_EN                | Enable Y direction in tap recognition. Default value: 0 (0: Y direction disabled; 1: Y direction enabled)                                                                                                                                                                                                               |
| TAP_Z_EN                | Enable Z direction in tap recognition. Default value: 0 (0: Z direction disabled; 1: Z direction enabled)                                                                                                                                                                                                               |
| LIR                     | Latched Interrupt. Default value: 0 (0: interrupt request not latched; 1: interrupt request latched)                                                                                                                                                                                                                    |

![Image](datasheet/LSM6DSR_artifacts/image_000121_10f8bafe388b00350753fc96447d0756b350682017034ee364747d0f9d77aa52.png)

## 9.45 TAP\_CFG1 (57h)

Tap configuration register (r/w)

## Table 125. TAP\_CFG1 register

| TAP_PRI ORITY_2   | TAP_PRI ORITY_1   | TAP_PRIO RITY_0   | TAP_THS _X_4   | TAP_THS_ X_3   | TAP_THS_ X_2   | TAP_THS_ X_1   | TAP_THS _X_0   |
|-------------------|-------------------|-------------------|----------------|----------------|----------------|----------------|----------------|

## Table 126. TAP\_CFG1 register description

| TAP_PRIORITY_[2:0]   | Selection of axis priority for TAP detection (see  Table 126 )            |
|----------------------|---------------------------------------------------------------------------|
| TAP_THS_X_[4:0]      | X-axis tap recognition threshold. Default value: 0 1 LSB = FS_XL / (2 5 ) |

Table 127. TAP priority decoding

|   TAP_PRIORITY_[2:0] | Max. priority   | Mid. priority   | Min. priority   |
|----------------------|-----------------|-----------------|-----------------|
|                  000 | X               | Y               | Z               |
|                  001 | Y               | X               | Z               |
|                  010 | X               | Z               | Y               |
|                  011 | Z               | Y               | X               |
|                  100 | X               | Y               | Z               |
|                  101 | Y               | Z               | X               |
|                  110 | Z               | X               | Y               |
|                  111 | Z               | Y               | X               |

## 9.46 TAP\_CFG2 (58h)

Enables interrupt and inactivity functions, and tap recognition functions (r/w).

## Table 128. TAP\_CFG2 register

| INTERRUPTS_ ENABLE   | INACT_ EN1   | INACT_ EN0   | TAP_THS _Y_4   | TAP_THS _Y_3   | TAP_THS _Y_2   | TAP_THS _Y_1   | TAP_THS _Y_0   |
|----------------------|--------------|--------------|----------------|----------------|----------------|----------------|----------------|

Table 129. TAP\_CFG2 register description

| INTERRUPTS_  ENABLE   | Enable basic interrupts (6D/4D, free-fall, wake-up, tap, inactivity). Default value: 0 (0: interrupt disabled; 1: interrupt enabled)                                                                                                                                                                                                                                                    |
|-----------------------|-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| INACT_EN[1:0]         | Enable activity/inactivity (sleep) function. Default value: 00 (00: stationary/motion-only interrupts generated, XL and gyro do not change; 01: sets accelerometer ODR to 12.5 Hz (low-power mode), gyro does not change; 10: sets accelerometer ODR to 12.5 Hz (low-power mode), gyro to sleep mode; 11: sets accelerometer ODR to 12.5 Hz (low-power mode), gyro to power-down  mode) |
| TAP_THS_  Y_[4:0]     | Y-axis tap recognition threshold. Default value: 0 1 LSB = FS_XL / (2 5 )                                                                                                                                                                                                                                                                                                               |

![Image](datasheet/LSM6DSR_artifacts/image_000122_8691f77bbd3f1b3faa3689f65b4be119724affb01aa09999892edd21e48c061b.png)

166

## 9.47 TAP\_THS\_6D (59h)

Portrait/landscape position and tap function threshold register (r/w).

## Table 130. TAP\_THS\_6D register

| D4D_ EN   | SIXD_THS1   | SIXD_THS0   | TAP_ THS_Z_4   | TAP_ THS_Z_3   | TAP_ THS_Z_2   | TAP_ THS_Z_1   | TAP_ THS_Z_0   |
|-----------|-------------|-------------|----------------|----------------|----------------|----------------|----------------|

Table 131. TAP\_THS\_6D register description

| D4D_EN          | 4D orientation detection enable. Z-axis position detection is disabled.   Default value: 0 (0: enabled; 1: disabled)   |
|-----------------|------------------------------------------------------------------------------------------------------------------------|
| SIXD_THS[1:0]   | Threshold for 4D/6D function. Default value: 00 For details, refer to  Table 131 .                                     |
| TAP_THS_Z_[4:0] | Z-axis recognition threshold. Default value: 0 1 LSB = FS_XL / (2 5 )                                                  |

Table 132. Threshold for D4D/D6D function

|   SIXD_THS[1:0] | Threshold value   |
|-----------------|-------------------|
|              00 | 80 degrees        |
|              01 | 70 degrees        |
|              10 | 60 degrees        |
|              11 | 50 degrees        |

## 9.48 INT\_DUR2 (5Ah)

Tap recognition function setting register (r/w).

## Table 133. INT\_DUR2 register

| DUR3   | DUR2   | DUR1   | DUR0   | QUIET1   | QUIET0   | SHOCK1   | SHOCK0   |
|--------|--------|--------|--------|----------|----------|----------|----------|

## Table 134. INT\_DUR2 register description

| DUR[3:0]   | Duration of maximum time gap for double tap recognition. Default: 0000 When double tap recognition is enabled, this register expresses the maximum time  between two consecutive detected taps to determine a double tap event. The default  value of these bits is 0000b which corresponds to 16*ODR_XL time. If the DUR[3:0]  bits are set to a different value, 1LSB corresponds to 32*ODR_XL time.   |
|------------|----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| QUIET[1:0] | Expected quiet time after a tap detection. Default value: 00 Quiet time is the time after the first detected tap in which there must not be any  overthreshold event. The default value of these bits is 00b which corresponds to  2*ODR_XL time. If the QUIET[1:0] bits are set to a different value, 1LSB corresponds  to 4*ODR_XL time.                                                               |
| SHOCK[1:0] | Maximum duration of overthreshold event. Default value: 00 Maximum duration is the maximum time of an overthreshold signal detection to be  recognized as a tap event. The default value of these bits is 00b which corresponds  to 4*ODR_XL time. If the SHOCK[1:0] bits are set to a different value, 1LSB   corresponds to 8*ODR_XL time.                                                             |

![Image](datasheet/LSM6DSR_artifacts/image_000123_17e718dabbd2b6b559d66abec2c19f69ee416f7cdf4ed16b3413a516b2cebe86.png)

## 9.49 WAKE\_UP\_THS (5Bh)

Single/double-tap selection and wake-up configuration (r/w)

## Table 135. WAKE\_UP\_THS register

| SINGLE_ DOUBLE_ TAP   | USR_OFF _ON_WU   | WK_THS5   | WK_THS4   | WK_THS3   | WK_THS2   | WK_THS1   | WK_THS0   |
|-----------------------|------------------|-----------|-----------|-----------|-----------|-----------|-----------|

Table 136. WAKE\_UP\_THS register description

| SINGLE_  DOUBLE_TAP   | Single/double-tap event enable. Default: 0 (0: only single-tap event enabled; 1: both single and double-tap events enabled)   |
|-----------------------|-------------------------------------------------------------------------------------------------------------------------------|
| USR_OFF_  ON_WU       | Drives the low-pass filtered data with user offset correction (instead of high-pass  filtered data) to the wakeup function.   |
| WK_THS[5:0]           | Threshold for wakeup: 1 LSB weight depends on WAKE_THS_W in  WAKE_UP_DUR (5Ch) . Default value: 000000                        |

## 9.50 WAKE\_UP\_DUR (5Ch)

Free-fall, wakeup and sleep mode functions duration setting register (r/w)

## Table 137. WAKE\_UP\_DUR register

| FF_DUR5   | WAKE_ DUR1   | WAKE_ DUR0   | WAKE_ THS_W   | SLEEP_ DUR3   | SLEEP_ DUR2   | SLEEP_ DUR1   | SLEEP_ DUR0   |
|-----------|--------------|--------------|---------------|---------------|---------------|---------------|---------------|

Table 138. WAKE\_UP\_DUR register description

| FF_DUR5        | Free fall duration event. Default: 0 For the complete configuration of the free-fall duration, refer to FF_DUR[4:0] in  FREE_FALL (5Dh)  configuration. 1 LSB = 1 ODR_time   |
|----------------|------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| WAKE_DUR[1:0]  | Wake up duration event. Default: 00 1LSB = 1 ODR_time                                                                                                                        |
| WAKE_THS_W     | Weight of 1 LSB of wakeup threshold. Default: 0  (0: 1 LSB = FS_XL / (2 6 );     1:  1 LSB = FS_XL / (2 8 ) )                                                                |
| SLEEP_DUR[3:0] | Duration to go in sleep mode. Default value: 0000 (this corresponds to 16 ODR) 1 LSB = 512 ODR                                                                               |

![Image](datasheet/LSM6DSR_artifacts/image_000124_8691f77bbd3f1b3faa3689f65b4be119724affb01aa09999892edd21e48c061b.png)

166

## 9.51 FREE\_FALL (5Dh)

Free-fall function duration setting register (r/w).

## Table 139. FREE\_FALL register

| FF_DUR4   | FF_DUR3   | FF_DUR2   | FF_DUR1   | FF_DUR0   | FF_THS2   | FF_THS1   | FF_THS0   |
|-----------|-----------|-----------|-----------|-----------|-----------|-----------|-----------|

Table 140. FREE\_FALL register description

| FF_DUR[4:0]   | Free-fall duration event. Default: 0 For the complete configuration of the free fall duration, refer to FF_DUR5 in  WAKE_UP_DUR (5Ch)  configuration   |
|---------------|--------------------------------------------------------------------------------------------------------------------------------------------------------|
| FF_THS[2:0]   | Free fall threshold setting. Default: 000 For details refer to  Table 140 .                                                                            |

Table 141. Threshold for free-fall function

|   FF_THS[2:0] | Threshold value   |
|---------------|-------------------|
|           000 | 156 m g           |
|           001 | 219 m g           |
|           010 | 250 m g           |
|           011 | 312 m g           |
|           100 | 344 m g           |
|           101 | 406 m g           |
|           110 | 469 m g           |
|           111 | 500 m g           |

![Image](datasheet/LSM6DSR_artifacts/image_000125_10f8bafe388b00350753fc96447d0756b350682017034ee364747d0f9d77aa52.png)

## 9.52 MD1\_CFG (5Eh)

Functions routing on INT1 register (r/w)

## Table 142. MD1\_CFG register

| INT1_ SLEEP_ CHANGE   | INT1_ SINGLE_ TAP   | INT1_WU   | INT1_FF   | INT1_ DOUBLE_ TAP   | INT1_6D   | INT1_EMB _FUNC   | INT1_ SHUB   |
|-----------------------|---------------------|-----------|-----------|---------------------|-----------|------------------|--------------|

## Table 143. MD1\_CFG register description

| INT1_SLEEP_  CHANGE (1)   | Routing of activity/inactivity recognition event on INT1. Default: 0 (0: routing of activity/inactivity event on INT1 disabled;   1: routing of activity/inactivity event on INT1 enabled)                                            |
|---------------------------|---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| INT1_SINGLE_TAP           | Routing of single-tap recognition event on INT1. Default: 0 (0: routing of single-tap event on INT1 disabled;   1: routing of single-tap event on INT1 enabled)                                                                       |
| INT1_WU                   | Routing of wakeup event on INT1. Default value: 0 (0: routing of wakeup event on INT1 disabled;   1: routing of wakeup event on INT1 enabled)                                                                                         |
| INT1_FF                   | Routing of free-fall event on INT1. Default value: 0 (0: routing of free-fall event on INT1 disabled;   1: routing of free-fall event on INT1 enabled)                                                                                |
| INT1_DOUBLE_TAP           | Routing of tap event on INT1. Default value: 0 (0: routing of double-tap event on INT1 disabled;   1: routing of double-tap event on INT1 enabled)                                                                                    |
| INT1_6D                   | Routing of 6D event on INT1. Default value: 0 (0: routing of 6D event on INT1 disabled;   1: routing of 6D event on INT1 enabled)                                                                                                     |
| INT1_EMB_FUNC             | Routing of embedded functions event on INT1. Default value: 0 (0: routing of embedded functions event on INT1 disabled;   1: routing embedded functions event on INT1 enabled)                                                        |
| INT1_SHUB                 | Routing of sensor hub communication concluded event on INT1.   Default value: 0   (0: routing of sensor hub communication concluded event on INT1 disabled;   1: routing of sensor hub communication concluded event on INT1 enabled) |

1. Activity/Inactivity interrupt mode (sleep change or sleep status) depends on the SLEEP\_STATUS\_ON\_INT bit in TAP\_CFG0 (56h) register.

![Image](datasheet/LSM6DSR_artifacts/image_000126_8691f77bbd3f1b3faa3689f65b4be119724affb01aa09999892edd21e48c061b.png)

166

## 9.53 MD2\_CFG (5Fh)

Functions routing on INT2 register (r/w)

## Table 144. MD2\_CFG register

| INT2_ SLEEP_ CHANGE   | INT2_ SINGLE_ TAP   | INT2_WU   | INT2_FF   | INT2_ DOUBLE_ TAP   | INT2_6D   | INT2_ EMB_ FUNC   | INT2_ TIMESTAMP   |
|-----------------------|---------------------|-----------|-----------|---------------------|-----------|-------------------|-------------------|

## Table 145. MD2\_CFG register description

| INT2_SLEEP_CHANGE (1)   | Routing of activity/inactivity recognition event on INT2. Default: 0   (0: routing of activity/inactivity event on INT2 disabled;   1: routing of activity/inactivity event on INT2 enabled)   |
|-------------------------|------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| INT2_SINGLE_TAP         | Single-tap recognition routing on INT2. Default: 0 (0: routing of single-tap event on INT2 disabled;   1: routing of single-tap event on INT2 enabled)                                         |
| INT2_WU                 | Routing of wakeup event on INT2. Default value: 0 (0: routing of wakeup event on INT2 disabled;   1: routing of wake-up event on INT2 enabled)                                                 |
| INT2_FF                 | Routing of free-fall event on INT2. Default value: 0 (0: routing of free-fall event on INT2 disabled;   1: routing of free-fall event on INT2 enabled)                                         |
| INT2_DOUBLE_TAP         | Routing of tap event on INT2. Default value: 0 (0: routing of double-tap event on INT2 disabled;   1: routing of double-tap event on INT2 enabled)                                             |
| INT2_6D                 | Routing of 6D event on INT2. Default value: 0 (0: routing of 6D event on INT2 disabled;   1: routing of 6D event on INT2 enabled)                                                              |
| INT2_EMB_FUNC           | Routing of embedded functions event on INT2. Default value: 0 (0: routing of embedded functions event on INT2 disabled;   1: routing embedded functions event on INT2 enabled)                 |
| INT2_TIMESTAMP          | Enables routing on INT2 pin of the alert for timestamp overflow within   6.4 ms                                                                                                                |

1. Activity/Inactivity interrupt mode (sleep change or sleep status) depends on the SLEEP\_STATUS\_ON\_INT bit in TAP\_CFG0 (56h) register.

## 9.54 S4S\_ST\_CMD\_CODE (60h)

S4S Master command register (r/w)

## Table 146. S4S\_ST\_CMD\_CODE register

| ST_CMD_ CODE7   | ST_CMD_ CODE6   | ST_CMD_ CODE5   | ST_CMD_ CODE4   | ST_CMD_ CODE3   | ST_CMD_ CODE2   | ST_CMD_ CODE1   | ST_CMD_ CODE0   |
|-----------------|-----------------|-----------------|-----------------|-----------------|-----------------|-----------------|-----------------|

## Table 147. S4S\_ST\_CMD\_CODE register description

| ST_CMD_ CODE7[7:0]   | Master command code used for S4S. Default value: 0   |
|----------------------|------------------------------------------------------|

![Image](datasheet/LSM6DSR_artifacts/image_000127_10f8bafe388b00350753fc96447d0756b350682017034ee364747d0f9d77aa52.png)

## 9.55 S4S\_DT\_REG (61h)

S4S DT register (r/w)

## Table 148. S4S\_DT\_REG register

| DT7   | DT6   | DT5   | DT4   | DT3   | DT2   | DT1   | DT0   |
|-------|-------|-------|-------|-------|-------|-------|-------|

## Table 149. S4S\_DT\_REG register description

| DT[7:0]   | DT used for S4S. Default value: 0   |
|-----------|-------------------------------------|

## 9.56 I3C\_BUS\_AVB (62h)

I3C\_BUS\_AVB register (r/w)

## Table 150. I3C\_BUS\_AVB register

| 0 (1)   | 0 (1)   | 0 (1)   | I3C_Bus_ Avb_Sel1   | I3C_Bus_ Avb_Sel0   | 0 (1)   | 0 (1)   | 0 (1)   |
|---------|---------|---------|---------------------|---------------------|---------|---------|---------|

1. This bit must be set to '0' for the correct operation of the device.

## Table 151. I3C\_BUS\_AVB register description

These bits are used to select the bus available time when I3C IBI is used. Default value: 00

(00: bus available time equal to 50 μ sec (default);

01: bus available time equal to 2 μ sec;

10: bus available time equal to 1 msec;

11: bus available time equal to 25 msec)

![Image](datasheet/LSM6DSR_artifacts/image_000128_8691f77bbd3f1b3faa3689f65b4be119724affb01aa09999892edd21e48c061b.png)

I3C\_Bus\_Avb \_Sel[1:0]

166

## 9.57 INTERNAL\_FREQ\_FINE (63h)

Internal frequency register (r)

## Table 152. INTERNAL\_FREQ\_FINE register

| FREQ_ FINE7   | FREQ_ FINE6   | FREQ_ FINE5   | FREQ_ FINE4   | FREQ_ FINE3   | FREQ_ FINE2   | FREQ_ FINE1   | FREQ_ FINE0   |
|---------------|---------------|---------------|---------------|---------------|---------------|---------------|---------------|

## Table 153. INTERNAL\_FREQ\_FINE register description

| FREQ_FINE[7:0]   | Difference in percentage of the effective ODR (and timestamp rate) with respect  to the typical. Step: 0.15%. 8-bit format, 2's complement.   |
|------------------|-----------------------------------------------------------------------------------------------------------------------------------------------|

The formula below can be used to calculate a better estimation of the actual ODR: ODR\_Actual = (6667 + ((0.0015 * INTERNAL\_FREQ\_FINE) * 6667)) / ODR\_Coeff

|   Selected_ODR |   ODR_Coeff |
|----------------|-------------|
|           12.5 |         512 |
|           26   |         256 |
|           52   |         128 |
|          104   |          64 |
|          208   |          32 |
|          416   |          16 |
|          833   |           8 |
|         1667   |           4 |
|         3333   |           2 |
|         6667   |           1 |

The Selected\_ODR parameter has to be derived from the ODR\_XL selection ( Table 50: Accelerometer ODR register setting ) in order to estimate the accelerometer ODR and from the ODR\_G selection ( Table 53: Gyroscope ODR configuration setting ) in order to estimate the gyroscope ODR.

![Image](datasheet/LSM6DSR_artifacts/image_000129_10f8bafe388b00350753fc96447d0756b350682017034ee364747d0f9d77aa52.png)

## 9.58 INT\_OIS (6Fh)

OIS interrupt configuration register and accelerometer self-test enable setting. Primary interface for read-only (r); only Aux SPI can write to this register (r/w).

## Table 154. INT\_OIS register

| INT2_ DRDY_ OIS   | LVL2_OIS   | DEN_LH_ OIS   | -   | -   | 0   | ST1_XL_ OIS   | ST0_XL_ OIS   |
|-------------------|------------|---------------|-----|-----|-----|---------------|---------------|

## Table 155. INT\_OIS register description

| INT2_DRDY_  OIS   | Enables OIS chain DRDY on INT2 pin. This setting has priority over all other INT2  settings.                                                                                                 |
|-------------------|----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| LVL2_OIS          | Enables level-sensitive latched mode on the OIS chain. Default value: 0                                                                                                                      |
| DEN_LH_  OIS      | Indicates polarity of DEN signal on OIS chain (0: DEN pin is active-low; 1: DEN pin is active-high)                                                                                          |
| ST[1:0]_XL_  OIS  | Selects accelerometer self-test - effective only if XL OIS chain is enabled. Default  value: 00 (00: Normal mode; 01: Positive sign self-test; 10: Negative sign self-test; 11: not allowed) |

![Image](datasheet/LSM6DSR_artifacts/image_000130_81b1fdb2ba39ec033d9f12ea0ba1fac2ddaf325812aa64320c1a69cb77f98c32.png)

166

## 9.59 CTRL1\_OIS (70h)

OIS configuration register. Primary interface for read-only (r); only Aux SPI can write to this register (r/w).

## Table 156. CTRL1\_OIS register

| 0   | LVL1_OIS   | SIM_OIS   | Mode4_ EN   | FS1_G_ OIS   | FS0_G_ OIS   | FS_125_ OIS   | OIS_EN_ SPI2   |
|-----|------------|-----------|-------------|--------------|--------------|---------------|----------------|

Table 157. CTRL1\_OIS register description

| LVL1_OIS        | Enables OIS data level-sensitive trigger                                                                                                                                                                                                                                                                                                                          |
|-----------------|-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| SIM_OIS         | SPI2 3- or 4-wire interface. Default value: 0 (0: 4-wire SPI2; 1: 3-wire SPI2)                                                                                                                                                                                                                                                                                    |
| Mode4_EN        | Enables accelerometer OIS chain. OIS outputs are available through SPI2 in  registers 28h-2Dh. Note: OIS_EN_SPI2 must be enabled (i.e. set to '1') to enable also XL OIS chain.                                                                                                                                                                                   |
| FS[1:0]_G_  OIS | Selects gyroscope OIS chain full-scale (00: 250 dps; 01: 500 dps; 10: 1000 dps; 11: 2000 dps)                                                                                                                                                                                                                                                                     |
| FS_125_OIS      | Selects gyroscope OIS chain full-scale 125 dps (0: FS selected through bits FS[1:0]_OIS_G; 1: 125 dps)                                                                                                                                                                                                                                                            |
| OIS_EN_SPI2     | Enables OIS chain data processing for gyro in Mode 3 and Mode 4 (mode4_en = 1)  and accelerometer data in and Mode 4 (mode4_en = 1). When the OIS chain is enabled, the OIS outputs are available through the SPI2 in  registers  OUTX_L_G (22h) and OUTX_H_G (23h)  through  and  STATUS_REG  (1Eh) / STATUS_SPIAux (1Eh) , and LPF1 is dedicated to this chain. |

DEN mode selection can be done using the LVL1\_OIS bit of register CTRL1\_OIS (70h) and the LVL2\_OIS bit of register INT\_OIS (6Fh) .

DEN mode on the OIS path is active in the gyroscope only.

Table 158. DEN mode selection

|   LVL1_OIS, LVL2_OIS | DEN mode                                 |
|----------------------|------------------------------------------|
|                   10 | Level-sensitive trigger mode is selected |
|                   11 | Level-sensitive latched mode is selected |

![Image](datasheet/LSM6DSR_artifacts/image_000131_10f8bafe388b00350753fc96447d0756b350682017034ee364747d0f9d77aa52.png)

## 9.60 CTRL2\_OIS (71h)

OIS configuration register. Primary interface for read-only (r); only Aux SPI can write to this register (r/w).

## Table 159. CTRL2\_OIS register

| -   | -   | HPM1_ OIS   | HPM0_ OIS   | 0   | FTYPE_1_ OIS   | FTYPE_0_ OIS   | HP_EN_ OIS   |
|-----|-----|-------------|-------------|-----|----------------|----------------|--------------|

## Table 160. CTRL2\_OIS register description

| HPM[1:0]_OIS    | Selects gyroscope OIS chain digital high-pass filter cutoff. Default value: 00 (00: 16 mHz; 01: 65 mHz; 10: 260 mHz; 11: 1.04 Hz)   |
|-----------------|-------------------------------------------------------------------------------------------------------------------------------------|
| FTYPE_[1:0]_OIS | Selects gyroscope digital LPF1 filter bandwidth.  Table 160  shows cutoff and  phase values obtained with all configurations.       |
| HP_EN_OIS       | Enables gyroscope OIS chain digital high-pass filter                                                                                |

Table 161. Gyroscope OIS chain digital LPF1 filter bandwidth selection

| ODR [Hz]   |   LPF1 FTYPE_[1:0]_OIS | Total BW [Hz] (phase delay @20 Hz)   |
|------------|------------------------|--------------------------------------|
| 6.66 kHz   |                     00 | 297 Hz (7°)                          |
| 6.66 kHz   |                     01 | 222 Hz (9°)                          |
| 6.66 kHz   |                     10 | 154 Hz (12°)                         |
| 6.66 kHz   |                     11 | 470 Hz (5°)                          |

![Image](datasheet/LSM6DSR_artifacts/image_000132_8691f77bbd3f1b3faa3689f65b4be119724affb01aa09999892edd21e48c061b.png)

166

## 9.61 CTRL3\_OIS (72h)

OIS configuration register. Primary interface for read-only (r); only Aux SPI can write to this register (r/w).

## Table 162. CTRL3\_OIS register

| FS1_XL_ OIS   | FS0_XL_ OIS   | FILTER_ XL_CONF _OIS_2   | FILTER_ XL_CONF _OIS_1   | FILTER_ XL_CONF _OIS_0   | ST1_OIS   | ST0_OIS   | ST_OIS_ CLAMPDIS   |
|---------------|---------------|--------------------------|--------------------------|--------------------------|-----------|-----------|--------------------|

Table 163. CTRL3\_OIS register description

| FS[1:0]_XL_OIS             | Selects accelerometer OIS channel full-scale. Default value: 00. (00: ±2  g ; 01: ±16  g ; 10: ±4  g ; 11: ±8  g )                                                                                                                                    |
|----------------------------|-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| FILTER_XL_  CONF_OIS_[2:0] | Selects accelerometer OIS channel bandwidth. See  Table 163 .                                                                                                                                                                                         |
| ST[1:0]_OIS                | Selects gyroscope OIS chain self-test. Default value: 00 Table 164  lists the output variation when the self-test is enabled and  ST_OIS_CLAMPDIS = '1'. (00: Normal mode; 01: Positive sign self-test; 10: Normal mode; 11: Negative sign self-test) |
| ST_OIS_  CLAMPDIS          | Disables OIS chain clamp (0: All OIS chain outputs = 8000h during self-test; 1: OIS chain self-test outputs as shown in  Table 164 .                                                                                                                  |

## Table 164. Accelerometer OIS channel bandwidth and phase

|   FILTER_XL_CONF_OIS[2:0] |   Typ. overall bandwidth [Hz] | Typ. overall phase [°]   |
|---------------------------|-------------------------------|--------------------------|
|                       000 |                        631    | -4.20 @ 20 Hz            |
|                       001 |                        295    | -6.35 @ 20 Hz            |
|                       010 |                        140    | -10.6 @ 20 Hz            |
|                       011 |                         68.2  | -18.9 @ 20 Hz            |
|                       100 |                         33.6  | -17.8 @ 10 Hz            |
|                       101 |                         16.7  | -32.2 @ 10 Hz            |
|                       110 |                          8.3  | -26.2 @ 4 Hz             |
|                       111 |                          4.14 | -26.0 @ 2 Hz             |

Table 165. Self-test nominal output variation

|   Full scale |   Ouput variation [dps] |
|--------------|-------------------------|
|         2000 |                     400 |
|         1000 |                     200 |
|          500 |                     100 |
|          250 |                      50 |
|          125 |                      25 |

![Image](datasheet/LSM6DSR_artifacts/image_000133_17e718dabbd2b6b559d66abec2c19f69ee416f7cdf4ed16b3413a516b2cebe86.png)

## 9.62 X\_OFS\_USR (73h)

Accelerometer X-axis user offset correction (r/w). The offset value set in the X\_OFS\_USR offset register is internally subtracted from the acceleration value measured on the X-axis.

## Table 166. X\_OFS\_USR register

| X_OFS_ USR_7   | X_OFS_ USR_6   | X_OFS_ USR_5   | X_OFS_ USR_4   | X_OFS_ USR_3   | X_OFS_ USR_2   | X_OFS_ USR_1   | X_OFS_ USR_0   |
|----------------|----------------|----------------|----------------|----------------|----------------|----------------|----------------|

## Table 167. X\_OFS\_USR register description

X\_OFS\_USR\_ [7:0]

Accelerometer X-axis user offset correction expressed in two's complement, weight depends on USR\_OFF\_W in CTRL6\_C (15h) . The value must be in the range [-127 127].

## 9.63 Y\_OFS\_USR (74h)

Accelerometer Y-axis user offset correction (r/w). The offset value set in the Y\_OFS\_USR offset register is internally subtracted from the acceleration value measured on the Y-axis.

## Table 168. Y\_OFS\_USR register

| Y_OFS_ USR_7   | Y_OFS_ USR_6   | Y_OFS_ USR_5   | Y_OFS_ USR_4   | Y_OFS_ USR_3   | Y_OFS_ USR_2   | Y_OFS_ USR_1   | Y_OFS_ USR_0   |
|----------------|----------------|----------------|----------------|----------------|----------------|----------------|----------------|

## Table 169. Y\_OFS\_USR register description

Y\_OFS\_ USR\_[7:0]

Accelerometer Y-axis user offset calibration expressed in 2's complement, weight depends on USR\_OFF\_W in CTRL6\_C (15h) . The value must be in the range [-127, +127].

## 9.64 Z\_OFS\_USR (75h)

Accelerometer Z-axis user offset correction (r/w). The offset value set in the Z\_OFS\_USR offset register is internally subtracted from the acceleration value measured on the Z-axis.

## Table 170. Z\_OFS\_USR register

| Z_OFS_ USR_7   | Z_OFS_ USR_6   | Z_OFS_ USR_5   | Z_OFS_ USR_4   | Z_OFS_ USR_3   | Z_OFS_ USR_2   | Z_OFS_ USR_1   | Z_OFS_ USR_0   |
|----------------|----------------|----------------|----------------|----------------|----------------|----------------|----------------|

## Table 171. Z\_OFS\_USR register description

| Z_OFS_  USR_[7:0]   | Accelerometer Z-axis user offset calibration expressed in 2's complement, weight  depends on USR_OFF_W in  CTRL6_C (15h) . The value must be in the range   [-127, +127].   |
|---------------------|-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------|

![Image](datasheet/LSM6DSR_artifacts/image_000134_8691f77bbd3f1b3faa3689f65b4be119724affb01aa09999892edd21e48c061b.png)

166

## 9.65 FIFO\_DATA\_OUT\_TAG (78h)

FIFO tag register (r)

## Table 172. FIFO\_DATA\_OUT\_TAG register

| TAG_ SENSOR_ 4   | TAG_ SENSOR_ 3   | TAG_ SENSOR_ 2   | TAG_ SENSOR_ 1   | TAG_ SENSOR_ 0   | TAG_CNT _1   | TAG_CNT _0   | TAG_ PARITY   |
|------------------|------------------|------------------|------------------|------------------|--------------|--------------|---------------|

## Table 173. FIFO\_DATA\_OUT\_TAG register description

| TAG_SENSOR_[4:0]   | FIFO tag: identifies the sensor in: FIFO_DATA_OUT_X_L (79h) and FIFO_DATA_OUT_X_H (7Ah) ,  FIFO_DATA_OUT_Y_L (7Bh) and FIFO_DATA_OUT_Y_H (7Ch) , and  FIFO_DATA_OUT_Z_L (7Dh) and FIFO_DATA_OUT_Z_H (7Eh) For details, refer to  Table 173: FIFO tag   |
|--------------------|--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| TAG_CNT_[1:0]      | 2-bit counter which identifies sensor time slot                                                                                                                                                                                                        |
| TAG_PARITY         | Parity check of TAG content                                                                                                                                                                                                                            |

Table 174. FIFO tag

| TAG_SENSOR_[4:0]   | Sensor name          |
|--------------------|----------------------|
| 0x01               | Gyroscope NC         |
| 0x02               | Accelerometer NC     |
| 0x03               | Temperature          |
| 0x04               | Timestamp            |
| 0x05               | CFG_Change           |
| 0x06               | Accelerometer NC_T_2 |
| 0x07               | Accelerometer NC_T_1 |
| 0x08               | Accelerometer 2xC    |
| 0x09               | Accelerometer 3xC    |
| 0x0A               | Gyroscope NC_T_2     |
| 0x0B               | Gyroscope NC_T_1     |
| 0x0C               | Gyroscope 2xC        |
| 0x0D               | Gyroscope 3xC        |
| 0x0E               | Sensor Hub Slave 0   |
| 0x0F               | Sensor Hub Slave 1   |
| 0x10               | Sensor Hub Slave 2   |
| 0x11               | Sensor Hub Slave 3   |
| 0x12               | Step Counter         |
| 0x19               | Sensor Hub Nack      |

![Image](datasheet/LSM6DSR_artifacts/image_000135_0bbc370ceb2600108a2c3bb4257f49ad8049f437b9096ba8ada24e1c1904a3f5.png)

## 9.66 FIFO\_DATA\_OUT\_X\_L (79h) and FIFO\_DATA\_OUT\_X\_H (7Ah)

FIFO data output X (r)

## Table 175. FIFO\_DATA\_OUT\_X\_H and FIFO\_DATA\_OUT\_X\_L registers

| D15   | D14   | D13   | D12   | D11   | D10   | D9   | D8   |
|-------|-------|-------|-------|-------|-------|------|------|
| D7    | D6    | D5    | D4    | D3    | D2    | D1   | D0   |

## Table 176. FIFO\_DATA\_OUT\_X\_H and FIFO\_DATA\_OUT\_X\_L register description

D[15:0]

FIFO X-axis output

## 9.67 FIFO\_DATA\_OUT\_Y\_L (7Bh) and FIFO\_DATA\_OUT\_Y\_H (7Ch)

FIFO data output Y (r)

## Table 177. FIFO\_DATA\_OUT\_Y\_H and FIFO\_DATA\_OUT\_Y\_L registers

| D15   | D14   | D13   | D12   | D11   | D10   | D9   | D8   |
|-------|-------|-------|-------|-------|-------|------|------|
| D7    | D6    | D5    | D4    | D3    | D2    | D1   | D0   |

## Table 178. FIFO\_DATA\_OUT\_Y\_H and FIFO\_DATA\_OUT\_Y\_L register description

D[15:0]

FIFO Y-axis output

## 9.68 FIFO\_DATA\_OUT\_Z\_L (7Dh) and FIFO\_DATA\_OUT\_Z\_H (7Eh)

FIFO data output Z (r)

## Table 179. FIFO\_DATA\_OUT\_Z\_H and FIFO\_DATA\_OUT\_Z\_L registers

| D15   | D14   | D13   | D12   | D11   | D10   | D9   | D8   |
|-------|-------|-------|-------|-------|-------|------|------|
| D7    | D6    | D5    | D4    | D3    | D2    | D1   | D0   |

## Table 180. FIFO\_DATA\_OUT\_Z\_H and FIFO\_DATA\_OUT\_Z\_L register description

| D[15:0]   | FIFO Z-axis output   |
|-----------|----------------------|

## Table 181. SPI\_INT\_OIS register

| INT2_ DRDY_ OIS   | LVL2_OIS   | DEN_LH_ OIS   | -   | -   | 0   | ST1_XL_ OIS   | ST0_XL_ OIS   |
|-------------------|------------|---------------|-----|-----|-----|---------------|---------------|

![Image](datasheet/LSM6DSR_artifacts/image_000136_8691f77bbd3f1b3faa3689f65b4be119724affb01aa09999892edd21e48c061b.png)

166

