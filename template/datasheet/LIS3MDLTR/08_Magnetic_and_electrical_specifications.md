## 2 Magnetic and electrical specifications

## 2.1 Magnetic characteristics

@ Vdd = 2.5 V, T = 25 °C unless otherwise noted (a)

Table 3. Mechanical characteristics

| Symbol   | Parameter                    | Test conditions                                    | Min.   | Typ. (1)   | Max.   | Unit   |
|----------|------------------------------|----------------------------------------------------|--------|------------|--------|--------|
|          |                              |                                                    |        | ±4         |        |        |
| FS       | Measurement range            |                                                    |        | ±8         |        | gauss  |
|          |                              |                                                    |        | ±12        |        |        |
|          |                              |                                                    |        | ±16        |        |        |
|          |                              | FS=±4 gauss                                        |        | 6842       |        |        |
| GN       |                              | FS=±8 gauss                                        |        | 3421       |        | LSB/   |
|          | Sensitivity                  | FS=±12 gauss                                       |        | 2281       |        | gauss  |
|          | FS=±16 gauss                 |                                                    |        | 1711       |        |        |
| Zgauss   | Zero-gauss level             | FS=±4 gauss                                        |        | ±1         |        | gauss  |
|          |                              | X-axis; FS=±12 gauss;  Ultra-high-performance mode |        | 3.2        |        | mgauss |
| RMS      | RMS noise                    | Y-axis; FS=±12 gauss Ultra-high-performance mode   |        | 3.2        |        | mgauss |
|          | FS = ±12 gauss               | Z-axis; FS=±12 gauss Ultra-high-performance mode   |        | 4.1        |        | mgauss |
| NL       | Non-linearity                | Best-fit straight line Happlied = ±6 gauss         |        | ±0.12      |        | %FS    |
| ST       | Self test (2) Y-axis         | X-axis FS = ±12 gauss                              | 1 1    |            | 3 3    |        |
| DF       | Z-axis                       | FS = ±12 gauss Zero-gauss offset starts to degrade | 0.1    |            |        | gauss  |
|          |                              | FS = ±12 gauss                                     |        |            | 1      |        |
| Top      | Magnetic disturbance  field  |                                                    |        |            | 50     | gauss  |
|          | Operating  temperature range |                                                    | -40    |            | +85    | °C     |

1. Typical specifications are not guaranteed.

2. Absolute value.

a. The product is factory calibrated at 2.5 V. The operational power supply range is from 1.9 V to 3.6 V.

![Image](datasheet/LIS3MDLTR_artifacts/image_000010_8eb99f891a32511b7c287ca57e9153c5a4aec10a1356d9c58b891253e53e1bbe.png)

## 2.2 Temperature sensor characteristics

- @ Vdd = 2.5 V, T = 25 °C unless otherwise noted (b) .

Table 4. Temperature sensor characteristics

| Symbol   | Parameter                                         | Test conditions   | Min.   | Typ. (1)   | Max.   | Unit   |
|----------|---------------------------------------------------|-------------------|--------|------------|--------|--------|
| TSDr     | Temperature sensor output  change vs. temperature | -                 |        | 8          |        | LSB/°C |
| TODR     | Temperature refresh rate (2)                      |                   |        | ODR        |        | Hz     |
| Top      | Operating temperature range                       |                   | -40    |            | +85    | °C     |

1. Typical specifications are not guaranteed.

2. If TEMP\_EN bit in CTRL\_REG1 (20h) is set to'1', a temperature data is acquired at each conversion cycle. Refer to Table 22 .

## 2.3 Electrical characteristics

- @ Vdd = 2.5 V, T = 25 °C unless otherwise noted (c)

Table 5. Electrical characteristics

| Symbol   | Parameter                                          | Test conditions   | Min.   | Typ. (1)   | Max.    | Unit   |
|----------|----------------------------------------------------|-------------------|--------|------------|---------|--------|
| Vdd      | Supply voltage                                     |                   | 1.9    |            | 3.6     | V      |
| Vdd_IO   | Power supply for I/O                               |                   | 1.71   | 1.8        | Vdd+0.1 |        |
| Idd_HR   | Current consumption in  ultra-high-resolution mode | ODR = 20 Hz       |        | 270        |         | μ A    |
| Idd_LP   | Current consumption in low-power mode              | ODR = 20 Hz       |        | 40         |         | μ A    |
| Idd_PD   | Current consumption in  power down                 |                   |        | 1          |         | μ A    |
| Top      | Operating temperature range                        |                   | -40    |            | +85     | °C     |

1. Typical specification are not guaranteed.

b. The product is factory calibrated at 2.5 V.

c. The product is factory calibrated at 2.5 V. The operational power supply range is from 1.9 V to 3.6 V.

![Image](datasheet/LIS3MDLTR_artifacts/image_000011_4e7cf03fb14cc71caef00b294cd74bbadeabbb6fc356620092d7c176ffb762a0.png)

## 2.4 Communication interface characteristics

## 2.4.1 SPI - serial peripheral interface

Subject to general operating conditions for Vdd and Top.

Table 6. SPI slave timing values

| Symbol    | Parameter               | Value  (1)   | Value  (1)   | Unit   |
|-----------|-------------------------|--------------|--------------|--------|
|           |                         | Min.         | Max.         |        |
| t c(SPC)  | SPI clock cycle         | 100          |              | ns     |
| f c(SPC)  | SPI clock frequency     |              | 10           | MHz    |
| t su(CS)  | CS setup time           | 5            |              | ns     |
| t h(CS)   | CS hold time            | 20           |              | ns     |
| t su(SI)  | SDI input setup time    | 5            |              | ns     |
| t h(SI)   | SDI input hold time     | 15           |              | ns     |
| t v(SO)   | SDO valid output time   |              | 50           | ns     |
| t h(SO)   | SDO output hold time    | 5            |              | ns     |
| t dis(SO) | SDO output disable time |              | 50           | ns     |

1. Values are guaranteed at 10 MHz clock frequency for SPI with both 4 and 3 wires, based on characterization results, not tested in production.

Figure 3. SPI slave timing diagram

![Image](datasheet/LIS3MDLTR_artifacts/image_000012_3f53fab0e452b3022a88c9feabd572ed66bcea76840cde887501a7915996f86f.png)

Note: Measurement points are done at 0.2· Vdd\_IO and 0.8· Vdd\_IO, for both input and output ports.

![Image](datasheet/LIS3MDLTR_artifacts/image_000013_5531b36bc3aa01bb2855d04cea3820dff30969656c2fd3a6d5f8de15919d337d.png)

## 2.4.2 Sensor I 2 C - inter IC control interface

Subject to general operating conditions for Vdd and Top.

Table 7. I 2 C slave timing values

| Symbol             | Parameter                                       | I 2 C standard mode  (1)   | I 2 C standard mode  (1)   | I 2 C fast mode  (1)   | I 2 C fast mode  (1)   | Unit   |
|--------------------|-------------------------------------------------|----------------------------|----------------------------|------------------------|------------------------|--------|
| Symbol             | Parameter                                       | Min.                       | Max.                       | Min.                   | Max.                   | Unit   |
| f (SCL)            | SCL clock frequency                             | 0                          | 100                        | 0                      | 400                    | kHz    |
| t w(SCLL)          | SCL clock low time                              | 4.7                        |                            | 1.3                    |                        | μ s    |
| t w(SCLH)          | SCL clock high time                             | 4.0                        |                            | 0.6                    |                        | μ s    |
| t su(SDA)          | SDA setup time                                  | 250                        |                            | 100                    |                        | ns     |
| t h(SDA)           | SDA data hold time                              | 0                          | 3.45                       | 0                      | 0.9                    | μ s    |
| t r(SDA)  t r(SCL) | SDA and SCL rise time                           |                            | 1000                       | 20 + 0.1C b (2)        | 300                    | ns     |
| t f(SDA)  t f(SCL) | SDA and SCL fall time                           |                            | 300                        | 20 + 0.1C b (2)        | 300                    | ns     |
| t h(ST)            | START condition hold time                       | 4                          |                            | 0.6                    |                        | μ s    |
| t su(SR)           | Repeated START condition  setup time            | 4.7                        |                            | 0.6                    |                        | μ s    |
| t su(SP)           | STOP condition setup time                       | 4                          |                            | 0.6                    |                        | μ s    |
| t w(SP:SR)         | Bus free time between STOP  and START condition | 4.7                        |                            | 1.3                    |                        | μ s    |

1. Data based on standard I 2 C protocol requirement, not tested in production.

2. Cb  = total capacitance of one bus line, in pF.

Figure 4. I 2 C slave timing diagram

![Image](datasheet/LIS3MDLTR_artifacts/image_000014_6f8f525a1d61aaa1a393a92efe83fa8449b9dbb71674cdf60ba64baf68a5c5f5.png)

Note: Measurement points are done at 0.2· Vdd\_IO and 0.8· Vdd\_IO, for both ports.

![Image](datasheet/LIS3MDLTR_artifacts/image_000015_dace7d084dd148572b371c92196c9266f472be19d4b8fb8bafeb2d54cbcb1a8e.png)

## 2.5 Absolute maximum ratings

Stresses above those listed as 'absolute maximum ratings' may cause permanent damage to the device. This is a stress rating only and functional operation of the device under these conditions is not implied. Exposure to maximum rating conditions for extended periods may affect device reliability.

Table 8. Absolute maximum ratings

| Symbol   | Ratings                                                               | Maximum value       | Unit   |
|----------|-----------------------------------------------------------------------|---------------------|--------|
| Vdd      | Supply voltage                                                        | -0.3 to 4.8         | V      |
| Vdd_IO   | I/O pins supply voltage                                               | -0.3 to 4.8         | V      |
| Vin      | Input voltage on any control pin (SCL/SPC,  SDA/SDI/SDO, SDO/SA1, CS) | -0.3 to Vdd_IO +0.3 | V      |
| AUNP     | Acceleration (any axis)                                               | 3,000 for 0.5 ms    | g      |
| AUNP     | Acceleration (any axis)                                               | 10,000 for 0.1 ms   | g      |
| MEF      | Maximum exposed field                                                 | 1000                | gauss  |
| T OP     | Operating temperature range                                           | -40 to +85          | °C     |
| T STG    | Storage temperature range                                             | -40 to +125         | °C     |

Note: Supply voltage on any pin should never exceed 4.8 V.

![Image](datasheet/LIS3MDLTR_artifacts/image_000016_82671e4f923ffba155144c0f1be8fe814a29561cf593c85bfa7bde7e81ea14c2.png)

This device is sensitive to magnetic fields, improper handling can cause permanent damage to the part.

![Image](datasheet/LIS3MDLTR_artifacts/image_000017_b5188dbaf44a9f11f504ec4be730006041cc3ff9525a2f0401def16aec8b12d2.png)

This device is sensitive to electrostatic discharge (ESD), improper handling can cause permanent damage to the part.

![Image](datasheet/LIS3MDLTR_artifacts/image_000018_5531b36bc3aa01bb2855d04cea3820dff30969656c2fd3a6d5f8de15919d337d.png)

