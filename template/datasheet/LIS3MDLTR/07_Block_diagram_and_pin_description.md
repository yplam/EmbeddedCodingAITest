## 1 Block diagram and pin description

## 1.1 Block diagram

Figure 1. Block diagram

![Image](datasheet/LIS3MDLTR_artifacts/image_000006_34a8166f18dee02a8e897e31559f7598deb0f1e65e490a54827328d53cdeb7fd.png)

## 1.2 Pin description

Figure 2. Pin connections

![Image](datasheet/LIS3MDLTR_artifacts/image_000007_7d1a587969bfeb853f76d0d8dfce7d47ba05b3308d50ae758350ca0e120d2035.png)

![Image](datasheet/LIS3MDLTR_artifacts/image_000008_8eb99f891a32511b7c287ca57e9153c5a4aec10a1356d9c58b891253e53e1bbe.png)

![Image](datasheet/LIS3MDLTR_artifacts/image_000009_f42305ad313e0649cca601072f00cf17120bfa5940f8c75e24c10c5d4e56ce6e.png)

Table 2. Pin description

|   Pin# | Name        | Function                                                                                                                           |
|--------|-------------|------------------------------------------------------------------------------------------------------------------------------------|
|      1 | SCL SPC     | I 2 C serial clock (SCL) SPI serial port clock (SPC)                                                                               |
|      2 | Reserved    | Connect to GND                                                                                                                     |
|      3 | GND         | Connect to GND                                                                                                                     |
|      4 | C1          | Capacitor connection (C1=100 nF)                                                                                                   |
|      5 | Vdd         | Power supply                                                                                                                       |
|      6 | Vdd_IO      | Power supply for I/O pins                                                                                                          |
|      7 | INT         | Interrupt                                                                                                                          |
|      8 | DRDY        | Data Ready                                                                                                                         |
|      9 | SDO SA1     | SPI serial data output (SDO) I 2 C less significant bit of the device address (SA1)                                                |
|     10 | CS          | SPI enable I 2 C/SPI mode selection  (1: SPI idle mode / I 2 C communication enabled;  0: SPI communication mode / I 2 C disabled) |
|     11 | SDA SDI SDO | I 2 C serial data (SDA) SPI serial data input (SDI) 3-wire interface serial data output (SDO)                                      |
|     12 | Reserved    | Connect to GND                                                                                                                     |

