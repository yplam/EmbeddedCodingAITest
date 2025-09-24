## 5 Digital interfaces

## 5.1 I ² C/SPI interface

The registers embedded inside the LSM6DSR may be accessed through both the I 2 C and SPI serial interfaces. The latter may be SW configured to operate either in 3-wire or 4-wire interface mode. The device is compatible with SPI modes 0 and 3.

The serial interfaces are mapped onto the same pins. To select/exploit the I 2 C interface, the CS line must be tied high (i.e connected to Vdd\_IO).

Table 9. Serial interface pin description

| Pin name    | Pin description                                                                                                                    |
|-------------|------------------------------------------------------------------------------------------------------------------------------------|
| CS          | SPI enable I 2 C/SPI mode selection (1: SPI idle mode / I 2 C communication enabled;   0: SPI communication mode / I 2 C disabled) |
| SCL/SPC     | I 2 C Serial Clock (SCL) SPI Serial Port Clock (SPC)                                                                               |
| SDA/SDI/SDO | I 2 C Serial Data (SDA) SPI Serial Data Input (SDI) 3-wire Interface Serial Data Output (SDO)                                      |
| SDO/SA0     | SPI Serial Data Output (SDO) I 2 C less significant bit of the device address                                                      |

## 5.1.1 I ² C serial interface

The LSM6DSR I 2 C is a bus slave. The I 2 C is employed to write the data to the registers, whose content can also be read back.

The relevant I 2 C terminology is provided in the table below.

Table 10. I ² C terminology

| Term        | Description                                                                               |
|-------------|-------------------------------------------------------------------------------------------|
| Transmitter | The device which sends data to the bus                                                    |
| Receiver    | The device which receives data from the bus                                               |
| Master      | The device which initiates a transfer, generates clock signals and terminates a  transfer |
| Slave       | The device addressed by the master                                                        |

There are two signals associated with the I 2 C bus: the serial clock line (SCL) and the Serial DAta line (SDA). The latter is a bidirectional line used for sending and receiving the data to/from the interface. Both the lines must be connected to Vdd\_IO through external pull-up resistors. When the bus is free, both the lines are high.

The I 2 C interface is implemented with fast mode (400 kHz) I 2 C standards as well as with the standard mode.

In order to disable the I 2 C block, (I2C\_disable) = 1 must be written in CTRL4\_C (13h) .

![Image](datasheet/LSM6DSR_artifacts/image_000043_8691f77bbd3f1b3faa3689f65b4be119724affb01aa09999892edd21e48c061b.png)

166

## I ² C operation

The transaction on the bus is started through a START (ST) signal. A START condition is defined as a HIGH to LOW transition on the data line while the SCL line is held HIGH. After this has been transmitted by the master, the bus is considered busy. The next byte of data transmitted after the start condition contains the address of the slave in the first 7 bits and the eighth bit tells whether the master is receiving data from the slave or transmitting data to the slave. When an address is sent, each device in the system compares the first seven bits after a start condition with its address. If they match, the device considers itself addressed by the master.

The Slave ADdress (SAD) associated to the LSM6DSR is 110101xb. The SDO/SA0 pin can be used to modify the less significant bit of the device address. If the SDO/SA0 pin is connected to the supply voltage, LSb is '1' (address 1101011b); else if the SDO/SA0 pin is connected to ground, the LSb value is '0' (address 1101010b). This solution permits to connect and address two different inertial modules to the same I 2 C bus.

Data transfer with acknowledge is mandatory. The transmitter must release the SDA line during the acknowledge pulse. The receiver must then pull the data line LOW so that it remains stable low during the HIGH period of the acknowledge clock pulse. A receiver which has been addressed is obliged to generate an acknowledge after each byte of data received.

The I 2 C embedded inside the LSM6DSR behaves like a slave device and the following protocol must be adhered to. After the start condition (ST) a slave address is sent, once a slave acknowledge (SAK) has been returned, an 8-bit sub-address (SUB) is transmitted. The increment of the address is configured by the CTRL3\_C (12h) (IF\_INC).

The slave address is completed with a Read/Write bit. If the bit is '1' (Read), a repeated START (SR) condition must be issued after the two sub-address bytes; if the bit is '0' (Write) the master will transmit to the slave with direction unchanged. Table 10 explains how the SAD+Read/Write bit pattern is composed, listing all the possible configurations.

Table 11. SAD+Read/Write patterns

| Command   |   SAD[6:1] |   SAD[0] = SA0 |   R/W | SAD+R/W        |
|-----------|------------|----------------|-------|----------------|
| Read      |     110101 |              0 |     1 | 11010101 (D5h) |
| Write     |     110101 |              0 |     0 | 11010100 (D4h) |
| Read      |     110101 |              1 |     1 | 11010111 (D7h) |
| Write     |     110101 |              1 |     0 | 11010110 (D6h) |

Table 12. Transfer when master is writing one byte to slave

| Master   | ST   | SAD + W   |     | SUB   |     | DATA   |     | SP   |
|----------|------|-----------|-----|-------|-----|--------|-----|------|
| Slave    |      |           | SAK |       | SAK |        | SAK |      |

Table 13. Transfer when master is writing multiple bytes to slave

| Master   | ST   | SAD + W   |     | SUB   |     | DATA   |     | DATA   |     | SP   |
|----------|------|-----------|-----|-------|-----|--------|-----|--------|-----|------|
| Slave    |      |           | SAK |       | SAK |        | SAK |        | SAK |      |

![Image](datasheet/LSM6DSR_artifacts/image_000044_0bbc370ceb2600108a2c3bb4257f49ad8049f437b9096ba8ada24e1c1904a3f5.png)

![Image](datasheet/LSM6DSR_artifacts/image_000045_8691f77bbd3f1b3faa3689f65b4be119724affb01aa09999892edd21e48c061b.png)

Table 14. Transfer when master is receiving (reading) one byte of data from slave

| Master   | ST   | SAD + W   |     | SUB   |     | SR   | SAD + R   |     |      | NMAK   | SP   |
|----------|------|-----------|-----|-------|-----|------|-----------|-----|------|--------|------|
| Slave    |      |           | SAK |       | SAK |      |           | SAK | DATA |        |      |

Table 15. Transfer when master is receiving (reading) multiple bytes of data from slave

| Master   | ST   | SAD+W   |     | SUB   |     | SR   | SAD+R   |     |      | MAK   |       | MAK   |      | NMAK   | SP   |
|----------|------|---------|-----|-------|-----|------|---------|-----|------|-------|-------|-------|------|--------|------|
| Slave    |      |         | SAK |       | SAK |      |         | SAK | DATA |       | DAT A |       | DATA |        |      |

Data are transmitted in byte format (DATA). Each data transfer contains 8 bits. The number of bytes transferred per transfer is unlimited. Data is transferred with the Most Significant bit (MSb) first. If a receiver can't receive another complete byte of data until it has performed some other function, it can hold the clock line, SCL LOW to force the transmitter into a wait state. Data transfer only continues when the receiver is ready for another byte and releases the data line. If a slave receiver doesn't acknowledge the slave address (i.e. it is not able to receive because it is performing some real-time function) the data line must be left HIGH by the slave. The master can then abort the transfer. A LOW to HIGH transition on the SDA line while the SCL line is HIGH is defined as a STOP condition. Each data transfer must be terminated by the generation of a STOP (SP) condition.

In the presented communication format MAK is Master acknowledge and NMAK is No Master Acknowledge.

166

## 5.1.2 SPI bus interface

The LSM6DSR SPI is a bus slave. The SPI allows writing and reading the registers of the device.

The serial interface communicates to the application using 4 wires: CS , SPC , SDI and SDO .

Figure 7. Read and write protocol (in mode 3)

![Image](datasheet/LSM6DSR_artifacts/image_000046_8c44b65a2ce3392cd91092f2c0895e343c41b1d9ca6692c1dbc8bd07061f1d19.png)

CS is the serial port enable and it is controlled by the SPI master. It goes low at the start of the transmission and goes back high at the end. SPC is the serial port clock and it is controlled by the SPI master. It is stopped high when CS is high (no transmission). SDI and SDO are, respectively, the serial port data input and output. Those lines are driven at the falling edge of SPC and should be captured at the rising edge of SPC .

Both the read register and write register commands are completed in 16 clock pulses or in multiples of 8 in case of multiple read/write bytes. Bit duration is the time between two falling edges of SPC . The first bit (bit 0) starts at the first falling edge of SPC after the falling edge of CS while the last bit (bit 15, bit 23, ...) starts at the last falling edge of SPC just before the rising edge of CS .

bit 0 : RW bit. When 0, the data DI(7:0) is written into the device. When 1, the data DO(7:0) from the device is read. In latter case, the chip will drive SDO at the start of bit 8.

bit 1-7 : address AD(6:0). This is the address field of the indexed register.

bit 8-15 : data DI(7:0) (write mode). This is the data that is written into the device (MSb first).

bit 8-15 : data DO(7:0) (read mode). This is the data that is read from the device (MSb first).

In multiple read/write commands further blocks of 8 clock periods will be added. When the CTRL3\_C (12h) (IF\_INC) bit is '0', the address used to read/write data remains the same for every block. When the CTRL3\_C (12h) (IF\_INC) bit is '1', the address used to read/write data is increased at every block.

The function and the behavior of SDI and SDO remain unchanged.

![Image](datasheet/LSM6DSR_artifacts/image_000047_b942b9efc2888a8de3fde62e84b5c36ce01334d201606e110563c966663c7aae.png)

![Image](datasheet/LSM6DSR_artifacts/image_000048_81b1fdb2ba39ec033d9f12ea0ba1fac2ddaf325812aa64320c1a69cb77f98c32.png)

## SPI read

Figure 8. SPI read protocol (in mode 3)

![Image](datasheet/LSM6DSR_artifacts/image_000049_397b9910092fdbddc918f71e8f2aacaea5dc70fd49432e84d6193b293981f4d3.png)

The SPI Read command is performed with 16 clock pulses. A multiple byte read command is performed by adding blocks of 8 clock pulses to the previous one.

bit 0 : READ bit. The value is 1.

bit 1-7 : address AD(6:0). This is the address field of the indexed register.

bit 8-15 : data DO(7:0) (read mode). This is the data that will be read from the device (MSb first).

bit 16-... : data DO(...-8). Further data in multiple byte reads.

Figure 9. Multiple byte SPI read protocol (2-byte example) (in mode 3)

![Image](datasheet/LSM6DSR_artifacts/image_000050_a3cc39557aad1684f9798cfa588b442b788f1e129ed30b2a72f92b6c5d6fb87f.png)

166

## SPI write

Figure 10. SPI write protocol (in mode 3)

![Image](datasheet/LSM6DSR_artifacts/image_000051_79e905f581a7432433b864f397de8394a760c8cca822af8593b05f902793fe10.png)

The SPI Write command is performed with 16 clock pulses. A multiple byte write command is performed by adding blocks of 8 clock pulses to the previous one.

bit 0 : WRITE bit. The value is 0.

bit 1 -7 : address AD(6:0). This is the address field of the indexed register.

bit 8-15 : data DI(7:0) (write mode). This is the data that is written inside the device (MSb first).

bit 16-... : data DI(...-8). Further data in multiple byte writes.

Figure 11. Multiple byte SPI write protocol (2-byte example) (in mode 3)

![Image](datasheet/LSM6DSR_artifacts/image_000052_aaa0861d6436afe5f4c64f6c0bb55dc7ec3aa6e5dd3258bdac50c3d6264e7b71.png)

![Image](datasheet/LSM6DSR_artifacts/image_000053_98c05a3dae1801461f59929158907dd8ad7256cd487523cdff03cc121134b9b9.png)

![Image](datasheet/LSM6DSR_artifacts/image_000054_81b1fdb2ba39ec033d9f12ea0ba1fac2ddaf325812aa64320c1a69cb77f98c32.png)

## SPI read in 3-wire mode

A 3-wire mode is entered by setting the CTRL3\_C (12h) (SIM) bit equal to '1' (SPI serial interface mode selection).

Figure 12. SPI read protocol in 3-wire mode (in mode 3)

![Image](datasheet/LSM6DSR_artifacts/image_000055_2dabab0b9ffa9f807e72b39fe4fa9333bc2f90c5e0f70506568a61b45a130935.png)

The SPI read command is performed with 16 clock pulses:

bit 0 : READ bit. The value is 1.

bit 1-7 : address AD(6:0). This is the address field of the indexed register.

bit 8-15 : data DO(7:0) (read mode). This is the data that is read from the device (MSb first).

A multiple read command is also available in 3-wire mode.

166

## 5.2 MIPI I3C SM  interface

## 5.2.1 MIPI I3C SM  slave interface

The LSM6DSR interface includes a MIPI I3C SM  SDR only slave interface (compliant with release 1.0 of the specification) with MIPI I3C SM  SDR embedded features:

-  CCC command
-  Direct CCC communication (SET and GET)
-  Broadcast CCC communication
-  Private communications
-  Private read and write for single byte
-  Multiple read and write
-  In-Band Interrupt request

Error Detection and Recovery Methods (S0-S6)

Note: Refer to Section 5.3: I²C/I3C coexistence in LSM6DSR for details concerning the choice of the interface when powering up the device.

## 5.2.2 MIPI I3C SM  CCC supported commands

The list of MIPI I3C SM  CCC commands supported by the device is detailed in the following table.

Table 16. MIPI I3C SM  CCC commands

| Command   | Command  code   | Default             | Description                                                                 |
|-----------|-----------------|---------------------|-----------------------------------------------------------------------------|
| ENTDAA    | 0x07            |                     | DAA procedure                                                               |
| SETDASA   | 0x87            |                     | Assign Dynamic Address using Static Address 0x6B/0x6A  depending on SDO pin |
| ENEC      | 0x80 / 0x00     |                     | Slave activity control (direct and broadcast)                               |
| DISEC     | 0x81/ 0x01      |                     | Slave activity control (direct and broadcast)                               |
| ENTAS0    | 0x82 / 0x02     |                     | Enter activity state (direct and broadcast)                                 |
| ENTAS1    | 0x83 / 0x03     |                     | Enter activity state (direct and broadcast)                                 |
| ENTAS2    | 0x84 / 0x04     |                     | Enter activity state (direct and broadcast)                                 |
| ENTAS3    | 0x85 / 0x05     |                     | Enter activity state (direct and broadcast)                                 |
| SETXTIME  | 0x98 / 0x28     |                     | Timing information exchange                                                 |
| GETXTIME  | 0x99            | 0x07 0x00 0x05 0x92 | Timing information exchange                                                 |
| RSTDAA    | 0x86 / 0x06     |                     | Reset the assigned dynamic address (direct and broadcast)                   |
| SETMWL    | 0x89 / 0x08     |                     | Define maximum write length during private write (direct and  broadcast)    |

![Image](datasheet/LSM6DSR_artifacts/image_000056_d32b609c209c34fdc9d75dfc4cc936a250869397faa55e191bc0a224255a3721.png)

Table 16. MIPI I3C SM  CCC commands

| Command   | Command  code   | Default                       | Description                                                            |
|-----------|-----------------|-------------------------------|------------------------------------------------------------------------|
| SETMRL    | 0x8A / 0x09     |                               | Define maximum read length during private read (direct and  broadcast) |
| SETNEWDA  | 0x88            |                               | Change dynamic address                                                 |
| GETMWL    | 0x8B            | 0x00  0x08  (2 byte)          | Get maximum write length during private write                          |
| GETMRL    | 0x8C            | 0x00  0x10  0x09  (3 byte)    | Get maximum read length during private read                            |
| GETPID    | 0x8D            | 0x02 0x08 0x00 0x6B 0x10 0x0B | Device ID register                                                     |
| GETBCR    | 0x8E            | 0x07  (1 byte)                | Bus characteristics register                                           |
| GETDCR    | 0x8F            | 0x00                          | MIPI I3C SM  Device Characteristic Register                            |
| GETSTATUS | 0x90            | 0x00  0x00  (2 byte)          | Status register                                                        |
| GETMXDS   | 0x94            | 0x00  0x38  (2 byte)          | Return max data speed                                                  |

![Image](datasheet/LSM6DSR_artifacts/image_000057_8691f77bbd3f1b3faa3689f65b4be119724affb01aa09999892edd21e48c061b.png)

166

## 5.3 I²C/I3C coexistence in LSM6DSR

In the LSM6DSR, the SDA and SCL lines are common to both I²C and I3C. The I²C bus requires anti-spike filters on the SDA and SCL pins that are not compatible with I3C timing.

The device can be connected to both I²C and I3C or only to the I3C bus depending on the connection of the INT1 pin when the device is powered up:

-  INT1 pin floating (internal pull-down): I²C/I3C both active, see Figure 13
-  INT1 pin connected to VDD\_IO: only I3C active, see Figure 14
1. Address assignment (DAA or ENTDA) must be performed with I²C Fast Mode Plus Timing. When the slave is addressed, the I²C slave is disabled and the timing is compatible with I3C specifications.
1. When the slave is I3C only, the I²C slave is always disabled. The address can be assigned using I3C SDR timing.

Figure 13. I²C and I3C both active (INT1 pin not connected)

![Image](datasheet/LSM6DSR_artifacts/image_000058_0a481ad376330b806007efaa0816ff7d300f43b791f5062abc0af96c274fdc33.png)

Figure 14. Only I3C active (INT1 pin connected to VDD\_IO)

![Image](datasheet/LSM6DSR_artifacts/image_000059_c81ec8d06e70f900c1d685c81a15e07abdff5c0228148e468067f9e3e74f1df1.png)

![Image](datasheet/LSM6DSR_artifacts/image_000060_0bbc370ceb2600108a2c3bb4257f49ad8049f437b9096ba8ada24e1c1904a3f5.png)

## 5.4 Master I ² C interface

If the LSM6DSR is configured in Mode 2, a master I 2 C line is available. The master serial interface is mapped in the following dedicated pins.

Table 17. Master I ² C pin details

| Pin name   | Pin description                              |
|------------|----------------------------------------------|
| MSCL       | I 2 C serial clock master                    |
| MSDA       | I 2 C serial data master                     |
| MDRDY      | I 2 C master external synchronization signal |

## 5.5 Auxiliary SPI interface

If the LSM6DSR is configured in Mode 3 or Mode 4, the auxiliary SPI is available. The auxiliary SPI interface is mapped to the following dedicated pins.

Table 18. Auxiliary SPI pin details

| Pin name   | Pin description                                                                  |
|------------|----------------------------------------------------------------------------------|
| OCS_Aux    | Auxiliary SPI 3/4-wire enable                                                    |
| SDx        | Auxiliary SPI 3/4-wire data input (SDI_Aux) and SPI 3-wire data output (SDO_Aux) |
| SCx        | Auxiliary SPI 3/4-wire interface serial port clock                               |
| SDO_Aux    | Auxiliary SPI 4-wire data output (SDO_Aux)                                       |

When the LSM6DSR is configured in Mode 3 or Mode 4, the auxiliary SPI can be connected to a camera module for OIS/EIS support. In this configuration, the auxiliary SPI can write only to the dedicated registers INT\_OIS (6Fh) , CTRL1\_OIS (70h) , CTRL2\_OIS (71h) , CTRL3\_OIS (72h) . All the registers are accessible in Read mode from both the primary interface and auxiliary SPI.

Mode 3 is enabled when the OIS\_EN\_SPI2 bit in CTRL1\_OIS (70h) register is set to 1.

Mode 4 is enabled when both the OIS\_EN\_SPI2 bit and the Mode4\_EN bit in CTRL1\_OIS (70h) register are set to 1.

![Image](datasheet/LSM6DSR_artifacts/image_000061_8691f77bbd3f1b3faa3689f65b4be119724affb01aa09999892edd21e48c061b.png)

166

