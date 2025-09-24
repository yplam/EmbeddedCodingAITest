## 7 Application hints

## 7.1 LSM6DSR electrical connections in Mode 1

Figure 22. LSM6DSR electrical connections in Mode 1

![Image](datasheet/LSM6DSR_artifacts/image_000080_cd57f1cbd4d06f18d73e1ee435bbc5fe374505001e699f056cddc4563485159c.png)

1. Leave pin electrically unconnected and soldered to PCB.

The device core is supplied through the Vdd line. Power supply decoupling capacitors (C1, C2 = 100 nF ceramic) should be placed as near as possible to the supply pin of the device (common design practice).

The functionality of the device and the measured acceleration/angular rate data is selectable and accessible through the SPI/I²C/MIPI I3C SM  interface.

The functions, the threshold and the timing of the two interrupt pins for each sensor can be completely programmed by the user through the SPI/I²C/MIPI I3C SM  interface.

![Image](datasheet/LSM6DSR_artifacts/image_000081_b08ba2550b9f692909e547fd74bdb67b3221b83286ab1b026581e885991e5e17.png)

166

## 7.2 LSM6DSR electrical connections in Mode 2

Figure 23. LSM6DSR electrical connections in Mode 2

![Image](datasheet/LSM6DSR_artifacts/image_000082_f05be94382e915e04ad0c985837027733f36137ac5088e472c35a6318ecd2f56.png)

1. Leave pin electrically unconnected and soldered to PCB.

The device core is supplied through the Vdd line. Power supply decoupling capacitors (C1, C2 = 100 nF ceramic) should be placed as near as possible to the supply pin of the device (common design practice).

The functionality of the device and the measured acceleration/angular rate data is selectable and accessible through the SPI/I²C/MIPI I3C SM  primary interface.

The functions, the threshold and the timing of the two interrupt pins for each sensor can be completely programmed by the user through the SPI/I²C/MIPI I3C SM  primary interface.

![Image](datasheet/LSM6DSR_artifacts/image_000083_0bbc370ceb2600108a2c3bb4257f49ad8049f437b9096ba8ada24e1c1904a3f5.png)

## 7.3 LSM6DSR electrical connections in Mode 3 and Mode 4

Figure 24. LSM6DSR electrical connections in Mode 3 and Mode 4 (auxiliary 3/4-wire SPI)

![Image](datasheet/LSM6DSR_artifacts/image_000084_b94610421da0dc8452f7f081422a3a34e5506a193e7924d25c42b11cffe790dc.png)

1. Leave pin electrically unconnected and soldered to PCB.

Note:

![Image](datasheet/LSM6DSR_artifacts/image_000085_b08ba2550b9f692909e547fd74bdb67b3221b83286ab1b026581e885991e5e17.png)

When Mode 3 and 4 are used, the pull-up on pins 10 and 11 can be disabled (refer to Table 19: Internal pin status). To avoid leakage current, it is recommended to add pull-up resistors on the SPI lines unless the SPI master can be left on while the OIS system is off.

The device core is supplied through the Vdd line. Power supply decoupling capacitors (C1, C2 = 100 nF ceramic) should be placed as near as possible to the supply pin of the device (common design practice).

The functionality of the device is selectable and accessible through the SPI/I²C/MIPI I3C SM primary interface.

Measured acceleration/angular rate data is selectable and accessible through the SPI/I²C/MIPI I3C SM  primary interface and auxiliary SPI.

The functions, the threshold and the timing of the two interrupt pins for each sensor can be completely programmed by the user through the SPI/I²C/MIPI I3C SM  interface.

166

![Image](datasheet/LSM6DSR_artifacts/image_000086_f15c483ef17c171a6955b771e6275dc0d52b4330387ed5d53a3832014611460c.png)

Table 20. Internal pin status

|   pin # | Name   | Mode 1 function                                                                                                            | Mode 2 function                                                                                                            | Mode 3 / Mode 4  function                                                                                                  | Pin status Mode 1                                                                                                                               | Pin status Mode 2                                                                                                                               | Pin status Mode  3/4 (1)                                                                                                                        |
|---------|--------|----------------------------------------------------------------------------------------------------------------------------|----------------------------------------------------------------------------------------------------------------------------|----------------------------------------------------------------------------------------------------------------------------|-------------------------------------------------------------------------------------------------------------------------------------------------|-------------------------------------------------------------------------------------------------------------------------------------------------|-------------------------------------------------------------------------------------------------------------------------------------------------|
|       1 | SDO    | SPI 4-wire interface  serial data output  (SDO)                                                                            | SPI 4-wire interface  serial data output  (SDO)                                                                            | SPI 4-wire interface  serial data output  (SDO)                                                                            | Default:  input without pull-up.  Pull-up is enabled if bit SDO_PU_EN = 1  in reg 02h.                                                          | Default:  input without pull-up.  Pull-up is enabled if bit  SDO_PU_EN = 1 in  reg 02h.                                                         | Default:  Input without pull-up.  Pull-up is enabled if bit  SDO_PU_EN = 1 in reg 02h.                                                          |
|       1 | SA0    | I 2 C least significant  bit of the device  address (SA0) MIPI I3C SM  least  significant bit of the  static address (SA0) | I 2 C least significant  bit of the device  address (SA0) MIPI I3C SM  least  significant bit of the  static address (SA0) | I 2 C least significant bit  of the device address  (SA0) MIPI I3C SM  least  significant bit of the  static address (SA0) | Default:  input without pull-up.  Pull-up is enabled if bit SDO_PU_EN = 1  in reg 02h.                                                          | Default:  input without pull-up.  Pull-up is enabled if bit  SDO_PU_EN = 1 in  reg 02h.                                                         | Default:  Input without pull-up.  Pull-up is enabled if bit  SDO_PU_EN = 1 in reg 02h.                                                          |
|       2 | SDx    | Connect to VDDIO or  GND                                                                                                   | I 2 C serial data master  (MSDA)                                                                                           | Auxiliary SPI 3/4-wire  interface serial data  input (SDI) and SPI  3-wire serial data  output (SDO)                       | Default:  input without pull-up.  Pull-up is enabled if bit  SHUB_PU_EN = 1 in  reg 14h in sensor hub  registers (see Note to  enable pull-up). | Default:  input without pull-up.  Pull-up is enabled if bit  SHUB_PU_EN = 1 in  reg 14h in sensor hub  registers (see Note to  enable pull-up). | Default:  input without pull-up.  Pull-up is enabled if bit  SHUB_PU_EN = 1 in  reg 14h in sensor hub  registers (see Note to  enable pull-up). |
|       3 | SCx    | Connect to VDDIO or  GND                                                                                                   | I 2 C serial clock  master (MSCL)                                                                                          | Auxiliary SPI 3/4-wire  interface serial port  clock (SPC_Aux)                                                             | Default:  input without pull-up.  Pull-up is enabled if bit  SHUB_PU_EN = 1 in  reg 14h in sensor hub  registers (see Note to  enable pull-up). | Default:  input without pull-up.  Pull-up is enabled if bit  SHUB_PU_EN = 1 in  reg 14h in sensor hub  registers (see Note to  enable pull-up). | Default:  input without pull-up.  Pull-up is enabled if bit  SHUB_PU_EN = 1 in  reg 14h in sensor hub  registers (see Note to  enable pull-up)  |
|       4 | INT1   | Programmable  interrupt 1 / If device  is used as MIPI  I3C SM  pure slave, this  pin must be set to '1'.                  | Programmable  interrupt 1 / If device  is used as MIPI  I3C SM  pure slave, this  pin must be set to '1'.                  | Programmable  interrupt 1 / If device is  used as MIPI I3C SM  pure slave, this pin  must be set to '1'.                   | Default:  input with pull-down (2)                                                                                                              | Default:  input with pull-down (2)                                                                                                              | Default:  input with pull-down (2)                                                                                                              |
|       5 | VDDIO  | Power supply  for I/O pins                                                                                                 | Power supply  for I/O pins                                                                                                 | Power supply  for I/O pins                                                                                                 |                                                                                                                                                 |                                                                                                                                                 |                                                                                                                                                 |
|       6 | GND    | 0 V supply                                                                                                                 | 0 V supply                                                                                                                 | 0 V supply                                                                                                                 |                                                                                                                                                 |                                                                                                                                                 |                                                                                                                                                 |
|       7 | GND    | 0 V supply                                                                                                                 | 0 V supply                                                                                                                 | 0 V supply                                                                                                                 |                                                                                                                                                 |                                                                                                                                                 |                                                                                                                                                 |

![Image](datasheet/LSM6DSR_artifacts/image_000087_ff960cb428c2654c0db13eb5ea430f3f56489f1435b40d73e05faecad835d918.png)

## Table 20. Internal pin status (continued)

|   pin # | Name    | Mode 1 function                                                                                                             | Mode 2 function                                                                                                            | Mode 3 / Mode 4  function                                                                                                  | Pin status Mode 1                                                                                                        | Pin status Mode 2                                                                                                        | Pin status Mode  3/4 (1)                                                                                                                    |
|---------|---------|-----------------------------------------------------------------------------------------------------------------------------|----------------------------------------------------------------------------------------------------------------------------|----------------------------------------------------------------------------------------------------------------------------|--------------------------------------------------------------------------------------------------------------------------|--------------------------------------------------------------------------------------------------------------------------|---------------------------------------------------------------------------------------------------------------------------------------------|
|       8 | VDD     | Power supply                                                                                                                | Power supply                                                                                                               | Power supply                                                                                                               |                                                                                                                          |                                                                                                                          |                                                                                                                                             |
|       9 | INT2    | Programmable  interrupt 2 (INT2) /  Data enabled (DEN)                                                                      | Programmable  interrupt 2 (INT2) /  Data enabled (DEN) /  I 2 C master external  synchronization  signal (MDRDY)           | Programmable  interrupt 2 (INT2) /  Data enabled (DEN)                                                                     | Default:  output forced to  ground                                                                                       | Default:  output forced to ground                                                                                        | Default:  output forced to  ground                                                                                                          |
|      10 | OCS_Aux | Leave unconnected                                                                                                           | Leave unconnected                                                                                                          | Auxiliary SPI 3/4-wire  interface enabled                                                                                  | Default:  input with pull-up. Pull- up is disabled if bit  OIS_PU_DIS = 1  in reg 02h.                                   | Default:  input with pull-up. Pull- up is disabled if bit  OIS_PU_DIS = 1  in reg 02h.                                   | Default: input without pull-up  (regardless of the  value of bit  OIS_PU_DIS  in reg 02h.)                                                  |
|      11 | SDO_Aux | Connect to VDDIO or  leave unconnected                                                                                      | Connect to VDDIO or  leave unconnected                                                                                     | Auxiliary SPI 3-wire  interface: leave  unconnected /  Auxiliary SPI 4-wire  interface: serial data  output (SDO_Aux)      | Default:  input with pull-up. Pull- up is disabled if bit  OIS_PU_DIS = 1  in reg 02h.                                   | Default: input with pull-up. Pull- up is disabled if bit  OIS_PU_DIS = 1  in reg 02h.                                    | Default:  input without pull-up.  Pull-up is enabled if bit  SIM_OIS = 1  (Aux_SPI 3-wire) in  reg 70h and bit  OIS_PU_DIS = 0  in reg 02h. |
|      12 | CS      | I 2 C/SPI mode  selection  (1:SPI idle mode /  I 2 C communication  enabled;  0: SPI communication  mode /  I 2 C disabled) | I 2 C/SPI mode  selection  (1:SPI idle mode /  I 2 C communication  enabled;  0: SPI communication  mode / I 2 C disabled) | I 2 C/SPI mode  selection ( 1:SPI idle mode /  I 2 C communication  enabled;  0: SPI communication  mode / I 2 C disabled) | Default:  input with pull-up.  Pull-up is disabled if  bit I2C_disable = 1  in reg 13h and  I3C_disable = 1  in reg 18h. | Default:  input with pull-up.  Pull-up is disabled if bit  I2C_disable = 1  in reg 13h and  I3C_disable = 1  in reg 18h. | Default:  input with pull-up.  Pull-up is disabled if  bit I2C_disable = 1  in reg 13h and  I3C_disable = 1  in reg 18h.                    |

![Image](datasheet/LSM6DSR_artifacts/image_000088_4162abab98d40cf64bbbccec97d4c602837373bcc559f4d44b5aa731ec7e039d.png)

## Table 20. Internal pin status (continued)

|   pin # | Name   | Mode 1 function                                                                                                     | Mode 2 function                                                                                                     | Mode 3 / Mode 4  function                                                                                          | Pin status Mode 1              | Pin status Mode 2              | Pin status Mode  3/4 (1)       |
|---------|--------|---------------------------------------------------------------------------------------------------------------------|---------------------------------------------------------------------------------------------------------------------|--------------------------------------------------------------------------------------------------------------------|--------------------------------|--------------------------------|--------------------------------|
|      13 | SCL    | I 2 C/MIPI I3C SM  serial  clock (SCL) / SPI  serial port clock  (SPC)                                              | I 2 C/MIPI I3C SM  serial  clock (SCL) / SPI  serial port clock  (SPC)                                              | I 2 C/MIPI I3C SM  serial  clock (SCL) / SPI  serial port clock (SPC)                                              | Default: input without pull-up | Default: input without pull-up | Default: input without pull-up |
|      14 | SDA    | I 2 C/MIPI I3C SM  serial  data (SDA) / SPI  serial data input (SDI)  / 3-wire interface  serial data output  (SDO) | I 2 C/MIPI I3C SM  serial  data (SDA) / SPI  serial data input (SDI)  / 3-wire interface  serial data output  (SDO) | I 2 C/MIPI I3C SM  serial  data (SDA) / SPI serial  data input (SDI) / 3- wire interface serial  data output (SDO) | Default: input without pull-up | Default: input without pull-up | Default: input without pull-up |

1. Mode 3 is enabled when the OIS\_EN\_SPI2 bit in the CTRL1\_OIS (70h) register is set to 1. Mode 4 is enabled when both the OIS\_EN\_SPI2 bit and the Mode4\_EN bit in CTRL1\_OIS (70h) register are set to 1.
2. INT1 must be set to '0' or left unconnected during power-on if the I²C/SPI interfaces are used.

Internal pull-up value is from 30 k Ω to 50 k Ω , depending on VDDIO.

Note:

The procedure to enable the pull-up on pins 2 and 3 is as follows:

1. From the primary I ² C/I ³C/SPI

interface          : write 40h in register at address 01h (enable access to the sensor hub registers)

2. From the primary I ² C/I ³C/SPI

interface          : write 08h in register at address 14h (enable the pull-up on pins 2 and 3)

3. From the primary I ² C/I ³C/SPI

interface          : write 00h in register at address 01h (disable access to the sensor hub registers)

