## 6 Functionality

## 6.1 Operating modes

In the LSM6DSR, the accelerometer and the gyroscope can be turned on/off independently of each other and are allowed to have different ODRs and power modes.

The LSM6DSR has three operating modes available:

-  only accelerometer active and gyroscope in power-down or sleep mode
-  only gyroscope active and accelerometer in power-down
-  both accelerometer and gyroscope sensors active with independent ODR

The accelerometer is activated from power-down by writing ODR\_XL[3:0] in CTRL1\_XL (10h) while the gyroscope is activated from power-down by writing ODR\_G[3:0] in CTRL2\_G (11h) . For combo-mode the ODRs are totally independent.

## 6.2 Gyroscope power modes

In the LSM6DSR, the gyroscope can be configured in four different operating modes: power-down, low-power, normal mode and high-performance mode. The operating mode selected depends on the value of the G\_HM\_MODE bit in CTRL7\_G (16h) . If G\_HM\_MODE is set to '0', high-performance mode is valid for all ODRs (from 12.5 Hz up to 6.66 kHz).

To enable the low-power and normal mode, the G\_HM\_MODE bit has to be set to '1'. Lowpower mode is available for lower ODRs (12.5, 26, 52 Hz) while normal mode is available for ODRs equal to 104 and 208 Hz.

## 6.3 Accelerometer power modes

In the LSM6DSR, the accelerometer can be configured in four different operating modes: power-down, low-power, normal mode and high-performance mode. The operating mode selected depends on the value of the XL\_HM\_MODE bit in CTRL6\_C (15h) . If XL\_HM\_MODE is set to '0', high-performance mode is valid for all ODRs (from 12.5 Hz up to 6.66 kHz).

To enable the low-power and normal mode, the XL\_HM\_MODE bit has to be set to '1'. Lowpower mode is available for lower ODRs (1.6, 12.5, 26, 52 Hz) while normal mode is available for ODRs equal to 104 and 208 Hz.

![Image](datasheet/LSM6DSR_artifacts/image_000062_b942b9efc2888a8de3fde62e84b5c36ce01334d201606e110563c966663c7aae.png)

## 6.4 Block diagram of filters

Figure 15. Block diagram of filters

![Image](datasheet/LSM6DSR_artifacts/image_000063_2fb594641c63769e2f1de9b6c0d4cec1208efc3b44306ba547a0d85cf2d72e22.png)

## 6.4.1 Block diagrams of the accelerometer filters

In the LSM6DSR, the filtering chain for the accelerometer part is composed of the following:

-  Digital filter (LPF1)
-  Composite filter

Details of the block diagram appear in the following figure.

Figure 16. Accelerometer UI chain

![Image](datasheet/LSM6DSR_artifacts/image_000064_b291c501ac28233c73d2e758ef41cbbddc80c7791ea63c1bb30f6eeb81b2a67c.png)

![Image](datasheet/LSM6DSR_artifacts/image_000065_81b1fdb2ba39ec033d9f12ea0ba1fac2ddaf325812aa64320c1a69cb77f98c32.png)

166

Figure 17. Accelerometer composite filter

![Image](datasheet/LSM6DSR_artifacts/image_000066_cd510d8d70f4ba7fcd7d57b4e5a96424cae7e800485c6437e7217e7a35ebf4db.png)

Note: Advanced functions include pedometer, step detector and step counter, significant motion detection, and tilt functions.

![Image](datasheet/LSM6DSR_artifacts/image_000067_b942b9efc2888a8de3fde62e84b5c36ce01334d201606e110563c966663c7aae.png)

![Image](datasheet/LSM6DSR_artifacts/image_000068_8691f77bbd3f1b3faa3689f65b4be119724affb01aa09999892edd21e48c061b.png)

The accelerometer filtering chain when Mode 4 is enabled is illustrated in the following figure.

Figure 18. Accelerometer chain with Mode 4 enabled

![Image](datasheet/LSM6DSR_artifacts/image_000069_f23ae2251e29b0372eae0c2be6b72de15ca27f230523d8dcef4fa713ed2be070.png)

Note:

Mode 4 is enabled when Mode4\_EN = 1 and OIS\_EN\_SPI2 = 1 in CTRL1\_OIS (70h).

The configuration of the accelerometer UI chain is not affected by enabling Mode 4.

Accelerometer output values are in registers OUTX\_L\_A (28h) and OUTX\_H\_A (29h) through  and ODR at 6.66 kHz.

## 6.4.2 Block diagrams of the gyroscope filters

In the LSM6DSR, the gyroscope filtering chain depends on the mode configuration:

-  Mode 1 (for User Interface (UI) and Electronic Image Stabilization (EIS) functionality through primary interface) and Mode 2

Figure 19. Gyroscope digital chain - Mode 1 (UI/EIS) and Mode 2

![Image](datasheet/LSM6DSR_artifacts/image_000070_d829dd688790ee2255adf5915f8554c4a8af8135f3b8a73e8303c2626c547840.png)

In this configuration, the gyroscope ODR is selectable from 12.5 Hz up to 6.66 kHz. A lowpass filter (LPF1) is available if the auxiliary SPI is disabled, for more details about the filter characteristics see Table 65: Gyroscope LPF1 bandwidth selection .

The digital LPF2 filter cannot be configured by the user and its cutoff frequency depends on the selected gyroscope ODR, as indicated in the following table.

166

Table 19. Gyroscope LPF2 bandwidth selection

|   Gyroscope ODR [Hz] |   LPF2 cutoff [Hz] |
|----------------------|--------------------|
|                 12.5 |                4.3 |
|                 26   |                8.3 |
|                 52   |               16.7 |
|                104   |               33   |
|                208   |               67   |
|                417   |              133   |
|                833   |              267   |
|               1667   |              539   |
|               3333   |             1137   |
|               6667   |             3333   |

Data can be acquired from the output registers and FIFO over the primary I²C/I³C/SPI interface.

![Image](datasheet/LSM6DSR_artifacts/image_000071_10f8bafe388b00350753fc96447d0756b350682017034ee364747d0f9d77aa52.png)

![Image](datasheet/LSM6DSR_artifacts/image_000072_81b1fdb2ba39ec033d9f12ea0ba1fac2ddaf325812aa64320c1a69cb77f98c32.png)

-  Mode 3 / Mode 4 (for OIS and EIS functionality)
1. When Mode3/4 is enabled, the LPF1 filter is not available in the gyroscope UI chain.
2. It is recommended to avoid using the LPF1 filter in Mode1/2 when Mode3/4 is intended to be used.
3. HP\_EN\_OIS can be used to select the HPF on the OIS path only if the HPF is not used in the UI chain. If both the HP\_EN\_G bit and HP\_EN\_OIS bit are set to 1, the HP filter is applied to the UI chain only.

Figure 20. Gyroscope digital chain - Mode 3 / Mode 4 (OIS/EIS)

![Image](datasheet/LSM6DSR_artifacts/image_000073_a86d99fe77ba06f16f270330fec0011c039fc59cf85a7f2703bab75a02540bd2.png)

Note: When S4S is enabled in the UI chain, the HPF is not available in the OIS chain.

The auxiliary interface needs to be enabled in CTRL1\_OIS (70h) .

In Mode 3/4 configuration, there are two paths:

-  the chain for User Interface (UI) where the ODR is selectable from 12.5 Hz up to 6.66 kHz
-  the chain for OIS/EIS where the ODR is at 6.66 kHz and the LPF1 is available. The LPF1 configuration depends on the setting of the FTYPE\_[1;0] \_OIS bit in register CTRL2\_OIS (71h) ; for more details about the filter characteristics see Table 160: Gyroscope OIS chain digital LPF1 filter bandwidth selection . Gyroscope output values are in registers 22h to 27h with the selected full scale (FS[1:0]\_G\_OIS bit in CTRL1\_OIS (70h) ).

166

## 6.5 OIS

This paragraph describes OIS functionality and the dedicated accelerometer-gyroscope DSP chain.

There is a dedicated gyroscope and accelerometer DSP for OIS.

Other features can be configured:

-  Self-test on OIS side
-  DEN on OIS side

The camera module is completely independent from the application processor as shown in Figure 21 .

The Auxiliary SPI can configure OIS functionality through INT\_OIS (6Fh) , CTRL1\_OIS (70h) , CTRL2\_OIS (71h) , CTRL3\_OIS (72h) .

Reading from the Auxiliary SPI is enabled only when the OIS\_EN\_SPI2 bit in the CTRL1\_OIS (70h) register is set to '1'. This bit also turns on the gyroscope OIS chain.

The Primary Interface can access the OIS control registers ( INT\_OIS (6Fh) , CTRL1\_OIS (70h) , CTRL2\_OIS (71h) , CTRL3\_OIS (72h) ) in read mode.

Figure 21. Auxiliary SPI full control (a) and enabling primary interface (b)

![Image](datasheet/LSM6DSR_artifacts/image_000074_de1aa0aa03d48f65ee5dd00af15fef6ea6e8865ef0a1063c1f63df634b176c36.png)

![Image](datasheet/LSM6DSR_artifacts/image_000075_10f8bafe388b00350753fc96447d0756b350682017034ee364747d0f9d77aa52.png)

## 6.6 FIFO

The presence of a FIFO allows consistent power saving for the system since the host processor does not need continuously poll data from the sensor, but It can wake up only when needed and burst the significant data out from the FIFO.

The LSM6DSR embeds 3 kbytes of data (up to 9 kbytes with the compression feature enabled) in FIFO to store the following data:

-  Gyroscope
-  Accelerometer
-  External sensors (up to 4)
-  Step counter
-  Timestamp
-  Temperature

Writing data in the FIFO can be configured to be triggered by the:

-  Accelerometer / gyroscope data-ready signal
-  Sensor hub data-ready signal
-  Step detection signal

The applications have maximum flexibility in choosing the rate of batching for physical sensors with FIFO-dedicated configurations: accelerometer, gyroscope and temperature sensor batching rates can be selected by the user. External sensor writing in FIFO can be triggered by the accelerometer data-ready signal or by an external sensor interrupt. The step counter can be stored in FIFO with associated timestamp each time a step is detected. It is possible to select decimation for timestamp batching in FIFO with a factor of 1, 8, or 32.

The reconstruction of a FIFO stream is a simple task thanks to the FIFO\_DATA\_OUT\_TAG byte that allows recognizing the meaning of a word in FIFO.

FIFO allows correct reconstruction of the timestamp information for each sensor stored in FIFO. If a change in the ODR or BDR (Batching Data Rate) configuration is performed, the application can correctly reconstruct the timestamp and know exactly when the change was applied without disabling FIFO batching. FIFO stores information of the new configuration and timestamp in which the change was applied in the device.

Finally, FIFO embeds a compression algorithm that the user can enable in order to have up to 9 kbyte data stored in FIFO and take advantage of interface communication length for FIFO flushing and communication power consumption.

The programmable FIFO watermark threshold can be set in FIFO\_CTRL1 (07h) and FIFO\_CTRL2 (08h) using the WTM[8:0] bits. To monitor the FIFO status, dedicated registers ( FIFO\_STATUS1 (3Ah) , FIFO\_STATUS2 (3Bh) ) can be read to detect FIFO overrun events, FIFO full status, FIFO empty status, FIFO watermark status and the number of unread samples stored in the FIFO. To generate dedicated interrupts on the INT1 and INT2 pins of these status events, the configuration can be set in INT1\_CTRL (0Dh) and INT2\_CTRL (0Eh) .

![Image](datasheet/LSM6DSR_artifacts/image_000076_3bbea3e17ad4875260e13a1b44a807bb7982511740804b9429ac361c77b42f18.png)

166

The FIFO buffer can be configured according to six different modes:

-  Bypass mode
-  FIFO mode
-  Continuous mode
-  Continuous-to-FIFO mode
-  Bypass-to-continuous mode
-  Bypass-to-FIFO mode

Each mode is selected by the FIFO\_MODE\_[2:0] bits in the FIFO\_CTRL4 (0Ah) register.

## 6.6.1 Bypass mode

In Bypass mode ( FIFO\_CTRL4 (0Ah) (FIFO\_MODE\_[2:0] = 000), the FIFO is not operational and it remains empty. Bypass mode is also used to reset the FIFO when in FIFO mode.

## 6.6.2 FIFO mode

In FIFO mode ( FIFO\_CTRL4 (0Ah) (FIFO\_MODE\_[2:0] = 001) data from the output channels are stored in the FIFO until it is full.

To reset FIFO content, Bypass mode should be selected by writing FIFO\_CTRL4 (0Ah) (FIFO\_MODE\_[2:0]) to '000'. After this reset command, it is possible to restart FIFO mode by writing FIFO\_CTRL4 (0Ah) (FIFO\_MODE\_[2:0]) to '001'.

The FIFO buffer memorizes up to 9 kbytes of data (with compression enabled) but the depth of the FIFO can be resized by setting the WTM [8:0] bits in FIFO\_CTRL1 (07h) and FIFO\_CTRL2 (08h) . If the STOP\_ON\_WTM bit in FIFO\_CTRL2 (08h) is set to '1', FIFO depth is limited up to the WTM [8:0] bits in FIFO\_CTRL1 (07h) and FIFO\_CTRL2 (08h) .

## 6.6.3 Continuous mode

Continuous mode ( FIFO\_CTRL4 (0Ah) (FIFO\_MODE\_[2:0] = 110) provides a continuous FIFO update: as new data arrives, the older data is discarded.

A FIFO threshold flag FIFO\_STATUS2 (3Bh) (FIFO\_WTM\_IA) is asserted when the number of unread samples in FIFO is greater than or equal to FIFO\_CTRL1 (07h) and FIFO\_CTRL2 (08h) (WTM [8:0]).

It is possible to route the FIFO\_WTM\_IA flag to FIFO\_CTRL2 (08h) to the INT1 pin by writing in register INT1\_CTRL (0Dh) (INT1\_FIFO\_TH) = '1' or to the INT2 pin by writing in register INT2\_CTRL (0Eh) (INT2\_FIFO\_TH) = '1'.

A full-flag interrupt can be enabled, INT1\_CTRL (0Dh) (INT1\_FIFO\_FULL) = '1' or INT2\_CTRL (0Eh) (INT2\_FIFO\_FULL) = '1', in order to indicate FIFO saturation and eventually read its content all at once.

If an overrun occurs, at least one of the oldest samples in FIFO has been overwritten and the FIFO\_OVR\_IA flag in FIFO\_STATUS2 (3Bh) is asserted.

In order to empty the FIFO before it is full, it is also possible to pull from FIFO the number of unread samples available in FIFO\_STATUS1 (3Ah) and FIFO\_STATUS2 (3Bh) (DIFF\_FIFO\_[9:0]).

![Image](datasheet/LSM6DSR_artifacts/image_000077_d32b609c209c34fdc9d75dfc4cc936a250869397faa55e191bc0a224255a3721.png)

## 6.6.4 Continuous-to-FIFO mode

In Continuous-to-FIFO mode ( FIFO\_CTRL4 (0Ah) (FIFO\_MODE\_[2:0] = 011), FIFO behavior changes according to the trigger event detected in one of the following interrupt events:

-  Single tap
-  Double tap
-  Wake-up
-  Free-fall
-  D6D

When the selected trigger bit is equal to '1', FIFO operates in FIFO mode.

When the selected trigger bit is equal to '0', FIFO operates in Continuous mode.

## 6.6.5 Bypass-to-Continuous mode

In Bypass-to-Continuous mode ( FIFO\_CTRL4 (0Ah) (FIFO\_MODE\_[2:0] = '100'), data measurement storage inside FIFO operates in Continuous mode when selected triggers are equal to '1', otherwise FIFO content is reset (Bypass mode).

FIFO behavior changes according to the trigger event detected in one of the following interrupt events:

-  Single tap
-  Double tap
-  Wake-up
-  Free-fall
-  D6D

## 6.6.6 Bypass-to-FIFO mode

In Bypass-to-FIFO mode ( FIFO\_CTRL4 (0Ah) (FIFO\_MODE\_[2:0] = '111'), data measurement storage inside FIFO operates in FIFO mode when selected triggers are equal to '1', otherwise FIFO content is reset (Bypass mode).

FIFO behavior changes according to the trigger event detected in one of the following interrupt events:

-  Single tap
-  Double tap
-  Wake-up
-  Free-fall
-  D6D

![Image](datasheet/LSM6DSR_artifacts/image_000078_81b1fdb2ba39ec033d9f12ea0ba1fac2ddaf325812aa64320c1a69cb77f98c32.png)

166

## 6.6.7 FIFO reading procedure

The data stored in FIFO are accessible from dedicated registers and each FIFO word is composed of 7 bytes: one tag byte ( FIFO\_DATA\_OUT\_TAG (78h) , in order to identify the sensor, and 6 bytes of fixed data (FIFO\_DATA\_OUT registers from (79h) to (7Eh)).

The DIFF\_FIFO\_[9:0] field in the FIFO\_STATUS1 (3Ah) and FIFO\_STATUS2 (3Bh) registers contains the number of words (1 byte TAG + 6 bytes DATA) collected in FIFO.

In addition, it is possible to configure a counter of the batch events of accelerometer or gyroscope sensors. The flag COUNTER\_BDR\_IA in FIFO\_STATUS2 (3Bh) alerts that the counter reaches a selectable threshold (CNT\_BDR\_TH\_[10:0] field in COUNTER\_BDR\_REG1 (0Bh) and COUNTER\_BDR\_REG2 (0Ch) ). This allows triggering the reading of FIFO with the desired latency of one single sensor. The sensor is selectable using the TRIG\_COUNTER\_BDR bit in COUNTER\_BDR\_REG1 (0Bh) . As for the other FIFO status events, the flag COUNTER\_BDR\_IA can be routed on the INT1 or INT2 pins by asserting the corresponding bits (INT1\_CNT\_BDR of INT1\_CTRL (0Dh) and INT2\_CNT\_BDR of INT2\_CTRL (0Eh) ).

In order to maximize the amount of accelerometer and gyroscope data in FIFO, the user can enable the compression algorithm by setting to 1 both the FIFO\_COMPR\_EN bit in EMB\_FUNC\_EN\_B (05h) (embedded functions registers bank) and the FIFO\_COMPR\_RT\_EN bit in FIFO\_CTRL2 (08h) . When compression is enabled, it is also possible to force writing non-compressed data at a selectable rate using the UNCOPTR\_RATE\_[1:0] field in FIFO\_CTRL2 (08h) .

Meta information about accelerometer and gyroscope sensor configuration changes can be managed by enabling the ODR\_CHG\_EN bit in FIFO\_CTRL2 (08h) .

![Image](datasheet/LSM6DSR_artifacts/image_000079_10f8bafe388b00350753fc96447d0756b350682017034ee364747d0f9d77aa52.png)

