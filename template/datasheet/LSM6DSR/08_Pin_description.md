## 3 Pin description

![Image](datasheet/LSM6DSR_artifacts/image_000025_8691f77bbd3f1b3faa3689f65b4be119724affb01aa09999892edd21e48c061b.png)

Figure 3. Pin connections

![Image](datasheet/LSM6DSR_artifacts/image_000026_808cece7d3cf238eba18d5047fbd55ff5f6a5bb8d284c6cbd4c6b44b76daf2f8.png)

166

## 3.1 Pin connections

The LSM6DSR offers flexibility to connect the pins in order to have four different mode connections and functionalities. In detail:

-  Mode 1 : I 2 C / MIPI I3C SM  slave interface or SPI (3- and 4-wire) serial interface is available;
-  Mode 2 : I 2 C / MIPI I3C SM  slave interface or SPI (3- and 4-wire) serial interface and I 2 C interface master for external sensor connections are available;
-  Mode 3: I 2 C / MIPI I3C SM  slave interface or SPI (3- and 4-wire) serial interface is available for the application processor interface while an auxiliary SPI (3- and 4-wire) serial interface for external sensor connections is available for the gyroscope ONLY;
-  Mode 4: I 2 C / MIPI I3C SM  slave interface or SPI (3- and 4-wire) serial interface is available for the application processor interface while an auxiliary SPI (3- and 4-wire) serial interface for external sensor connections is available for the accelerometer and gyroscope.

Figure 4. LSM6DSR connection modes

![Image](datasheet/LSM6DSR_artifacts/image_000027_1336ab3e33c943fd1787d7d626c2fd27f6265019dac838bbfb26b4ba36ee3a10.png)

In the following table each mode is described for the pin connections and function.

![Image](datasheet/LSM6DSR_artifacts/image_000028_b942b9efc2888a8de3fde62e84b5c36ce01334d201606e110563c966663c7aae.png)

Table 2. Pin description

|   Pin# | Name      | Mode 1 function                                                                                                                                                     | Mode 2 function                                                                                                                                                    | Mode 3 / Mode 4 function                                                                                                                                            |
|--------|-----------|---------------------------------------------------------------------------------------------------------------------------------------------------------------------|--------------------------------------------------------------------------------------------------------------------------------------------------------------------|---------------------------------------------------------------------------------------------------------------------------------------------------------------------|
|      1 | SDO/SA0   | SPI 4-wire interface serial  data output (SDO) I 2 C least significant bit of the  device address (SA0)                                                             | SPI 4-wire interface serial data  output (SDO) I 2 C least significant bit of the  device address (SA0)                                                            | SPI 4-wire interface serial data  output (SDO) I 2 C least significant bit of the  device address (SA0)                                                             |
|      2 | SDx       | Connect to VDDIO or GND                                                                                                                                             | I 2 C serial data master (MSDA)                                                                                                                                    | Auxiliary SPI 3/4-wire interface  serial data input (SDI) and SPI 3-wire serial data  output (SDO)                                                                  |
|      3 | SCx       | Connect to VDDIO or GND                                                                                                                                             | I 2 C serial clock master (MSCL)                                                                                                                                   | Auxiliary SPI 3/4-wire interface  serial port clock (SPC_Aux)                                                                                                       |
|      4 | INT1      | Programmable interrupt in I 2 C and SPI                                                                                                                             | Programmable interrupt in I 2 C and SPI                                                                                                                            | Programmable interrupt in I 2 C and SPI                                                                                                                             |
|      5 | VDDIO (1) | Power supply for I/O pins                                                                                                                                           | Power supply for I/O pins                                                                                                                                          | Power supply for I/O pins                                                                                                                                           |
|      6 | GND       | 0 V supply                                                                                                                                                          | 0 V supply                                                                                                                                                         | 0 V supply                                                                                                                                                          |
|      7 | GND       | 0 V supply                                                                                                                                                          | 0 V supply                                                                                                                                                         | 0 V supply                                                                                                                                                          |
|      8 | VDD (1)   | Power supply                                                                                                                                                        | Power supply                                                                                                                                                       | Power supply                                                                                                                                                        |
|      9 | INT2      | Programmable interrupt 2 (INT2) / Data enable (DEN)                                                                                                                 | Programmable interrupt 2  (INT2)/ Data enable (DEN)/ I 2 C master external  synchronization signal (MDRDY)                                                         | Programmable interrupt 2  (INT2)/ Data enable (DEN)                                                                                                                 |
|     10 | OCS_Aux   | Leave unconnected (2)                                                                                                                                               | Leave unconnected (2)                                                                                                                                              | Auxiliary SPI 3/4-wire interface  enable                                                                                                                            |
|     11 | SDO_Aux   | Connect to VDD_IO or leave  unconnected (2)                                                                                                                         | Connect to VDD_IO or leave  unconnected (2)                                                                                                                        | Auxiliary SPI 3-wire interface:  leave unconnected (2) Auxiliary SPI 4-wire interface:  serial data output (SDO_Aux)                                                |
|     12 | CS        | I 2 C/MIPI I3C SM /SPI mode  selection  (1: SPI idle mode / I 2 C/MIPI  I3C SM  communication  enabled;   0: SPI communication mode  / I 2 C/MIPI I3C SM  disabled) | I 2 C/MIPI I3C SM /SPI mode  selection  (1: SPI idle mode / I 2 C/MIPI  I3C SM  communication enabled;   0: SPI communication mode /  I 2 C/MIPI I3C SM  disabled) | I 2 C/MIPI I3C SM /SPI mode  selection  (1: SPI idle mode / I 2 C/MIPI  I3C SM  communication  enabled;   0: SPI communication mode /  I 2 C/MIPI I3C SM  disabled) |
|     13 | SCL       | I 2 C/MIPI I3C SM  serial clock  (SCL) SPI serial port clock (SPC)                                                                                                  | I 2 C/MIPI I3C SM  serial clock  (SCL) SPI serial port clock (SPC)                                                                                                 | I 2 C/MIPI I3C SM  serial clock  (SCL) SPI serial port clock (SPC)                                                                                                  |
|     14 | SDA       | I 2 C/MIPI I3C SM  serial data  (SDA) SPI serial data input (SDI) 3-wire interface serial data  output (SDO)                                                        | I 2 C/MIPI I3C SM  serial data  (SDA) SPI serial data input (SDI) 3-wire interface serial data  output (SDO)                                                       | I 2 C/MIPI I3C SM  serial data  (SDA) SPI serial data input (SDI) 3-wire interface serial data output (SDO)                                                         |

1. Recommended 100 nF filter capacitor.

2. Leave pin electrically unconnected and soldered to PCB.

![Image](datasheet/LSM6DSR_artifacts/image_000029_b08ba2550b9f692909e547fd74bdb67b3221b83286ab1b026581e885991e5e17.png)

166

