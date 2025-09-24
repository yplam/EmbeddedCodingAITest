## 4 Module specifications

## 4.1 Mechanical characteristics

@ Vdd = 1.8 V, T = 25 °C, unless otherwise noted.

Table 3. Mechanical characteristics

| Symbol   | Parameter                                                        | Test conditions     | Min.   | Typ. (1)   | Max.   | Unit     |
|----------|------------------------------------------------------------------|---------------------|--------|------------|--------|----------|
| LA_FS    | Linear acceleration measurement  range                           |                     |        | ±2         |        | g        |
| LA_FS    | Linear acceleration measurement  range                           |                     |        | ±4         |        | g        |
| LA_FS    | Linear acceleration measurement  range                           |                     |        | ±8         |        | g        |
| LA_FS    | Linear acceleration measurement  range                           |                     |        | ±16        |        | g        |
| G_FS     | Angular rate measurement range                                   |                     |        | ±125       |        | dps      |
| G_FS     | Angular rate measurement range                                   |                     |        | ±250       |        | dps      |
| G_FS     | Angular rate measurement range                                   |                     |        | ±500       |        | dps      |
| G_FS     | Angular rate measurement range                                   |                     |        | ±1000      |        | dps      |
| G_FS     | Angular rate measurement range                                   |                     |        | ±2000      |        | dps      |
| G_FS     | Angular rate measurement range                                   |                     |        | ±4000      |        | dps      |
| LA_So    | Linear acceleration sensitivity (2)                              | FS = ±2             |        | 0.061      |        | m g /LSB |
| LA_So    | Linear acceleration sensitivity (2)                              | FS = ±4             |        | 0.122      |        | m g /LSB |
| LA_So    | Linear acceleration sensitivity (2)                              | FS = ±8             |        | 0.244      |        | m g /LSB |
| LA_So    | Linear acceleration sensitivity (2)                              | FS = ±16            |        | 0.488      |        | m g /LSB |
| G_So     | Angular rate sensitivity (2)                                     | FS = ±125           |        | 4.375      |        | mdps/LSB |
| G_So     | Angular rate sensitivity (2)                                     | FS = ±250           |        | 8.75       |        | mdps/LSB |
| G_So     | Angular rate sensitivity (2)                                     | FS = ±500           |        | 17.50      |        | mdps/LSB |
| G_So     | Angular rate sensitivity (2)                                     | FS = ±1000          |        | 35         |        | mdps/LSB |
| G_So     | Angular rate sensitivity (2)                                     | FS = ±2000          |        | 70         |        | mdps/LSB |
| G_So     | Angular rate sensitivity (2)                                     | FS = ±4000          |        | 140        |        | mdps/LSB |
| G_So%    | Sensitivity tolerance (3)                                        | at component  level |        | ±1         |        | %        |
| LA_SoDr  | Linear acceleration sensitivity  change vs. temperature (4)      | from -40° to +85°   |        | ±0.01      |        | %/°C     |
| G_SoDr   | Angular rate sensitivity change vs.  temperature (4)             | from -40° to +85°   |        | ±0.007     |        | %/°C     |
| LA_TyOff | Linear acceleration zero- g  level  offset accuracy (5)          |                     |        | ±10        |        | m g      |
| G_TyOff  | Angular rate zero-rate level (5)                                 |                     |        | ±1         |        | dps      |
| LA_OffDr | Linear acceleration zero- g  level  change vs. temperature (4)   |                     |        | ±0.1       |        | m g/  °C |
| G_OffDr  | Angular rate typical zero-rate level  change vs. temperature (4) |                     |        | ±0.005     |        | dps/°C   |

![Image](datasheet/LSM6DSR_artifacts/image_000030_0bbc370ceb2600108a2c3bb4257f49ad8049f437b9096ba8ada24e1c1904a3f5.png)

Table 3. Mechanical characteristics  (continued)

| Symbol   | Parameter                                                 | Test conditions   | Min.   | Typ. (1)                                      | Max.   | Unit       |
|----------|-----------------------------------------------------------|-------------------|--------|-----------------------------------------------|--------|------------|
| Rn       | Rate noise density   in high-performance mode (6)         |                   |        | 5                                             |        | mdps/  Hz |
| RnRMS    | Gyroscope RMS noise   in low-power mode (7)               |                   |        | 90                                            |        | mdps       |
| An       | Acceleration noise density   in high-performance mode (8) |                   |        | 60                                            |        | μ g / √ Hz |
| RMS      | Acceleration RMS noise   in low-power mode (9)(10)        |                   |        | 1.8                                           |        | m g (RMS)  |
| LA_ODR   | Linear acceleration output data rate                      |                   |        | 1.6 (11) 12.5 26 52 104 208 416 833 1666 3332 |        | Hz         |
| G_ODR    | Angular rate output data rate                             |                   |        | 12.5 26 52 104 208 416 833 1666 3332 6667     |        | Hz         |
| Vst      | Linear acceleration self-test output change (12)(13)(14)  |                   | 90     |                                               | 1700   | m g        |
| Vst      | Angular rate                                              | FS = 250 dps      | 20     |                                               | 80     | dps        |
| Vst      | self-test output change (15)(16)                          | FS = 2000 dps     | 150    |                                               | 700    | dps        |
| Top      | Operating temperature range                               |                   | -40    |                                               | +85    | °C         |

1. Typical specifications are not guaranteed.
2. Sensitivity values after factory calibration test and trimming.
3. Subject to change.
4. Measurements are performed in a uniform temperature setup and they are based on characterization data in a limited number of samples. Not measured during final test for production.
5. Values after factory calibration test and trimming.
6. Gyroscope rate noise density in high-performance mode is independent of the ODR and FS setting.
7. Gyroscope RMS noise in low-power mode is independent of the ODR and FS setting.
8. Accelerometer noise density in high-performance mode is independent of the ODR and full scale.
9. Accelerometer RMS noise in low-power mode is independent of the ODR.

![Image](datasheet/LSM6DSR_artifacts/image_000031_cd49de0fc5f3044a0220a099a30c28cc7310e52fc968317e0649c935bb05fd92.png)

166

10. Noise RMS related to BW = ODR/2.
11. This ODR is available when accelerometer is in low-power mode.
12. The sign of the linear acceleration self-test output change is defined by the STx\_XL bits in a dedicated register for all axes.
13. The linear acceleration self-test output change is defined with the device in stationary condition as the absolute value of: OUTPUT[LSb] (self-test enabled) - OUTPUT[LSb] (self-test disabled). 1LSb = 0.061 m g at ±2 g full scale.
14. Accelerometer self-test limits are full-scale independent.
15. The sign of the angular rate self-test output change is defined by the STx\_G bits in a dedicated register for all axes.
16. The angular rate self-test output change is defined with the device in stationary condition as the absolute value of: OUTPUT[LSb] (self-test enabled) - OUTPUT[LSb] (self-test disabled). 1LSb = 70 mdps at ±2000 dps full scale.

![Image](datasheet/LSM6DSR_artifacts/image_000032_10f8bafe388b00350753fc96447d0756b350682017034ee364747d0f9d77aa52.png)

## 4.2 Electrical characteristics

- @ Vdd = 1.8 V, T = 25 °C, unless otherwise noted.

Table 4. Electrical characteristics

| Symbol   | Parameter                                                                   | Test conditions                        | Min.          | Typ. (1)   | Max.         | Unit   |
|----------|-----------------------------------------------------------------------------|----------------------------------------|---------------|------------|--------------|--------|
| Vdd      | Supply voltage                                                              |                                        | 1.71          | 1.8        | 3.6          | V      |
| Vdd_IO   | Power supply for I/O                                                        |                                        | 1.62          |            | 3.6          | V      |
| IddHP    | Gyroscope and accelerometer  current consumption   in high-performance mode |                                        |               | 1.2        |              | mA     |
| IddNM    | Gyroscope and accelerometer  current consumption   in normal mode           | ODR = 208 Hz                           |               | 0.7        |              | mA     |
| LA_IddHP | Accelerometer current  consumption   in high-performance mode               |                                        |               | 360        |              | μ A    |
| LA_IddLM | Accelerometer current  consumption in low-power mode                        | ODR = 52 Hz ODR = 12.5 Hz ODR = 1.6 Hz |               | 32 11 5.5  |              | μ A    |
| IddPD    | Gyroscope and accelerometer  current consumption during  power-down         |                                        |               | 3          |              | μ A    |
| Ton      | Turn-on time                                                                |                                        |               | 35         |              | ms     |
| VIH      | Digital high-level input voltage                                            |                                        | 0.7 * VDD_IO  |            |              | V      |
| VIL      | Digital low-level input voltage                                             |                                        |               |            | 0.3 * VDD_IO | V      |
| VOH      | High-level output voltage                                                   | I OH  = 4 mA  (2)                      | VDD_IO -  0.2 |            |              | V      |
| VOL      | Low-level output voltage                                                    | I OL  = 4 mA  (2)                      |               |            | 0.2          | V      |
| Top      | Operating temperature range                                                 |                                        | -40           |            | +85          | °C     |

1. Typical specifications are not guaranteed.

2. 4 mA is the minimum driving capability, i.e. the minimum DC current that can be sourced/sunk by the digital pad in order to guarantee the correct digital output voltage levels V OH  and V OL .

![Image](datasheet/LSM6DSR_artifacts/image_000033_8691f77bbd3f1b3faa3689f65b4be119724affb01aa09999892edd21e48c061b.png)

166

## 4.3 Temperature sensor characteristics

- @ Vdd = 1.8 V, T = 25 °C unless otherwise noted.
2. When the accelerometer is in Low-Power mode and the gyroscope part is turned off, the TODR value is equal to the accelerometer ODR.
3. The output of the temperature sensor is 0 LSB (typ.) at 25 °C.
4. Time from power ON to valid data based on characterization data.

Table 5. Temperature sensor characteristics

| Symbol    | Parameter                           | Test condition   | Min.   | Typ. (1)   | Max.   | Unit   |
|-----------|-------------------------------------|------------------|--------|------------|--------|--------|
| TODR (2)  | Temperature refresh rate            |                  |        | 52         |        | Hz     |
| Toff      | Temperature offset (3)              |                  | -15    |            | +15    | °C     |
| TSen      | Temperature sensitivity             |                  |        | 256        |        | LSB/°C |
| TST       | Temperature stabilization  time (4) |                  |        |            | 500    | μ s    |
| T_ADC_res | Temperature ADC resolution          |                  |        | 16         |        | bit    |
| Top       | Operating temperature range         |                  | -40    |            | +85    | °C     |

1. Typical specifications are not guaranteed.

![Image](datasheet/LSM6DSR_artifacts/image_000034_17e718dabbd2b6b559d66abec2c19f69ee416f7cdf4ed16b3413a516b2cebe86.png)

## 4.4 Communication interface characteristics

## 4.4.1 SPI - serial peripheral interface

Subject to general operating conditions for Vdd and Top.

Table 6. SPI slave timing values (in mode 3)

| Symbol    | Parameter               | Value (1)   | Value (1)   | Unit   |
|-----------|-------------------------|-------------|-------------|--------|
|           |                         | Min         | Max         |        |
| t c(SPC)  | SPI clock cycle         | 100         |             | ns     |
| f c(SPC)  | SPI clock frequency     |             | 10          | MHz    |
| t su(CS)  | CS setup time           | 5           |             | ns     |
| t h(CS)   | CS hold time            | 20          |             | ns     |
| t su(SI)  | SDI input setup time    | 5           |             | ns     |
| t h(SI)   | SDI input hold time     | 15          |             | ns     |
| t v(SO)   | SDO valid output time   |             | 50          | ns     |
| t h(SO)   | SDO output hold time    | 5           |             | ns     |
| t dis(SO) | SDO output disable time |             | 50          | ns     |

1. Values are guaranteed at 10 MHz clock frequency for SPI with both 4 and 3 wires, based on characterization results, not tested in production

Figure 5. SPI slave timing diagram (in mode 3)

![Image](datasheet/LSM6DSR_artifacts/image_000035_790494f4afcdc6889f87f5621cb46d3aea0be881aa9b3daf42c941da5f9d064f.png)

Note:

Measurement points are done at 0.2·Vdd\_IO and 0.8·Vdd\_IO, for both input and output ports.

![Image](datasheet/LSM6DSR_artifacts/image_000036_820e04c09ff3e2ad1bda2ac9690c2059877db511187c2b811ac2bfec2a00e17f.png)

166

## 4.4.2 I ² C - inter-IC control interface

Subject to general operating conditions for Vdd and Top.

Table 7. I ² C slave timing values

| Symbol     | Parameter                                       | I 2 C standard mode (1)   | I 2 C standard mode (1)   | I 2 C fast mode  (1)   | I 2 C fast mode  (1)   | Unit   |
|------------|-------------------------------------------------|---------------------------|---------------------------|------------------------|------------------------|--------|
| Symbol     | Parameter                                       | Min                       | Max                       | Min                    | Max                    | Unit   |
| f (SCL)    | SCL clock frequency                             | 0                         | 100                       | 0                      | 400                    | kHz    |
| t w(SCLL)  | SCL clock low time                              | 4.7                       |                           | 1.3                    |                        | μ s    |
| t w(SCLH)  | SCL clock high time                             | 4.0                       |                           | 0.6                    |                        | μ s    |
| t su(SDA)  | SDA setup time                                  | 250                       |                           | 100                    |                        | ns     |
| t h(SDA)   | SDA data hold time                              | 0                         | 3.45                      | 0                      | 0.9                    | μ s    |
| t h(ST)    | START condition hold time                       | 4                         |                           | 0.6                    |                        | μ s    |
| t su(SR)   | Repeated START condition  setup time            | 4.7                       |                           | 0.6                    |                        | μ s    |
| t su(SP)   | STOP condition setup time                       | 4                         |                           | 0.6                    |                        | μ s    |
| t w(SP:SR) | Bus free time between STOP  and START condition | 4.7                       |                           | 1.3                    |                        | μ s    |

1. Data based on standard I 2 C protocol requirement, not tested in production.

Figure 6. I ² C slave timing diagram

![Image](datasheet/LSM6DSR_artifacts/image_000037_e798b9bf9bfef996e4df43bbed524325295ecd6bb3673cffd19b99e865eb26fa.png)

Note:

Measurement points are done at 0.2·Vdd\_IO and 0.8·Vdd\_IO, for both ports.

![Image](datasheet/LSM6DSR_artifacts/image_000038_10f8bafe388b00350753fc96447d0756b350682017034ee364747d0f9d77aa52.png)

## 4.5 Absolute maximum ratings

Stresses above those listed as 'Absolute maximum ratings' may cause permanent damage to the device. This is a stress rating only and functional operation of the device under these conditions is not implied. Exposure to maximum rating conditions for extended periods may affect device reliability.

Table 8. Absolute maximum ratings

| Symbol   | Ratings                                                                        | Maximum value       | Unit   |
|----------|--------------------------------------------------------------------------------|---------------------|--------|
| Vdd      | Supply voltage                                                                 | -0.3 to 4.8         | V      |
| T STG    | Storage temperature range                                                      | -40 to +125         | °C     |
| Sg       | Acceleration  g  for 0.2 ms                                                    | 20,000              | g      |
| ESD      | Electrostatic discharge protection (HBM)                                       | 2                   | kV     |
| Vin      | Input voltage on any control pin (including CS, SCL/SPC, SDA/SDI/SDO, SDO/SA0) | -0.3 to Vdd_IO +0.3 | V      |

Supply voltage on any pin should never exceed 4.8 V.

![Image](datasheet/LSM6DSR_artifacts/image_000039_7271603a844e62365940da90251700292ec0ec34e83492e0f77d745fcee6e8bf.png)

This device is sensitive to mechanical shock, improper handling can cause permanent damage to the part.

![Image](datasheet/LSM6DSR_artifacts/image_000040_1f62c52a7db1935805d0cbac4b6dc50254d7111e6d56b88d0412db47d926b30a.png)

This device is sensitive to electrostatic discharge (ESD), improper handling can cause permanent damage to the part.

Note:

![Image](datasheet/LSM6DSR_artifacts/image_000041_8691f77bbd3f1b3faa3689f65b4be119724affb01aa09999892edd21e48c061b.png)

166

## 4.6 Terminology

## 4.6.1 Sensitivity

Linear acceleration sensitivity can be determined, for example, by applying 1 g acceleration to the device. Because the sensor can measure DC accelerations, this can be done easily by pointing the selected axis towards the ground, noting the output value, rotating the sensor 180 degrees (pointing towards the sky) and noting the output value again. By doing so, ±1 g acceleration is applied to the sensor. Subtracting the larger output value from the smaller one, and dividing the result by 2, leads to the actual sensitivity of the sensor. This value changes very little over temperature and over time. The sensitivity tolerance describes the range of sensitivities of a large number of sensors (see Table 2 ).

An angular rate gyroscope is a device that produces a positive-going digital output for counterclockwise rotation around the axis considered. Sensitivity describes the gain of the sensor and can be determined by applying a defined angular velocity to it. This value changes very little over temperature and time (see Table 2 ).

## 4.6.2 Zerog and zero-rate level

Linear acceleration zerog level offset (TyOff) describes the deviation of an actual output signal from the ideal output signal if no acceleration is present. A sensor in a steady state on a horizontal surface will measure 0 g on both the X-axis and Y-axis, whereas the Z-axis will measure 1 g . Ideally, the output is in the middle of the dynamic range of the sensor (content of OUT registers 00h, data expressed as 2's complement number). A deviation from the ideal value in this case is called zerog offset.

Offset is to some extent a result of stress to MEMS sensor and therefore the offset can slightly change after mounting the sensor onto a printed circuit board or exposing it to extensive mechanical stress. Offset changes little over temperature, see 'Linear acceleration zerog level change vs. temperature' in Table 2 . The zerog level tolerance (TyOff) describes the standard deviation of the range of zerog levels of a group of sensors.

Zero-rate level describes the actual output signal if there is no angular rate present. The zero-rate level of precise MEMS sensors is, to some extent, a result of stress to the sensor and therefore the zero-rate level can slightly change after mounting the sensor onto a printed circuit board or after exposing it to extensive mechanical stress. This value changes very little over temperature and time (see Table 2 ).

![Image](datasheet/LSM6DSR_artifacts/image_000042_b942b9efc2888a8de3fde62e84b5c36ce01334d201606e110563c966663c7aae.png)

