## 5 Digital interfaces

The registers embedded in the LIS3MDL may be accessed through both the I 2 C and SPI serial interfaces. The latter may be SW configured to operate either in 3-wire or 4-wire interface mode.

The serial interfaces are mapped to the same pads. To select/exploit the I 2 C interface, the CS line must be tied high (i.e. connected to Vdd\_IO).

Table 9. Serial interface pin description

| Pin name   | Pin description                                                                                                                   |
|------------|-----------------------------------------------------------------------------------------------------------------------------------|
| CS         | SPI enable I 2 C/SPI mode selection (1: SPI idle mode / I 2 C communication enabled;  0: SPI communication mode / I 2 C disabled) |
| SCL SPC    | I 2 C serial clock (SCL) SPI serial port clock (SPC)                                                                              |
| SDA        | I 2 C serial data (SDA) SPI serial data input (SDI)                                                                               |
| SDI        |                                                                                                                                   |
| SDO        | 3-wire interface serial data output (SDO)                                                                                         |
| SA1        | I 2 C less significant bit of the device address (SA1)                                                                            |
| SDO        | SPI serial data output (SDO)                                                                                                      |

## 5.1 I 2 C serial interface

The LIS3MDL I 2 C is a bus slave. The I 2 C is employed to write data to registers whose content can also be read back.

The relevant I 2 C terminology is given in the table below.

Table 10. I 2 C terminology

| Term        | Description                                                                               |
|-------------|-------------------------------------------------------------------------------------------|
| Transmitter | The device which sends data to the bus                                                    |
| Receiver    | The device which receives data from the bus                                               |
| Master      | The device which initiates a transfer, generates clock signals and terminates a  transfer |
| Slave       | The device addressed by the master                                                        |

There are two signals associated with the I 2 C bus: the serial clock line (SCL) and the serial data line (SDA). The latter is a bidirectional line used for sending and receiving the data to/from the interface. Both lines must be connected to Vdd\_IO through an external pull-up resistor. When the bus is free, both the lines are high.

The I 2 C interface is compliant with fast mode (400 kHz) I 2 C standards, as well as with normal mode.

When the I 2 C interface is used, the SDO/SA1 pin has to be connected to Vdd\_IO or GND.

![Image](datasheet/LIS3MDLTR_artifacts/image_000023_80c79a47b0b4507ff9d4fdf3fc76971e80257ec08ce6c4f302c803034db9e360.png)

## 5.1.1 I 2 C operation

The transaction on the bus is started through a START (ST) signal. A START condition is defined as a HIGH-to-LOW transition on the data line while the SCL line is held HIGH. After this has been transmitted by the master, the bus is considered busy. The next byte of data transmitted after the start condition contains the address of the slave in the first seven bits and the eighth bit tells whether the master is receiving data from the slave or transmitting data to the slave. When an address is sent, each device in the system compares the first seven bits after a start condition with its address. If they match, the device considers itself addressed by the master.

The Slave ADdress (SAD) associated to the LIS3MDL is 00111x0b, whereas the x bit is modified by the SDO/SA1 pin in order to modify the device address. If the SDO/SA1 pin is connected to the voltage supply, the address is 0011110b, otherwise, if the SDO/SA1 pin is connected to ground, the address is 0011100b.

Data transfer with acknowledge is mandatory. The transmitter must release the SDA line during the acknowledge pulse. The receiver must then pull the data line LOW so that it remains stable low during the HIGH period of the acknowledge clock pulse. A receiver which has been addressed is obliged to generate an acknowledge after each byte of data received.

The I 2 C embedded inside the LIS3MDL behaves like a slave device and the following protocol must be adhered to. After the START condition (ST) a slave address is sent, once a slave acknowledge (SAK) has been returned, an 8-bit sub-address (SUB) is transmitted: the 7 LSb represent the actual register address while the MSb enables address auto-increment. If the MSb of the SUB field is '1', the SUB (register address) is automatically increased to allow multiple data read/write.

The slave address is completed with a Read/Write bit. If the bit is '1' (Read), a repeated START (SR) condition must be issued after the two sub-address bytes; if the bit is '0' (Write) the master will transmit to the slave with direction unchanged. Table 11 explains how the SAD+read/write bit pattern is composed, listing all the possible configurations.

Table 11.SAD+read/write patterns

| Command   |   SAD[6:2] |   SAD[1] = SDO/SA1 |   SAD[0] |   R/W | SAD+R/W        |
|-----------|------------|--------------------|----------|-------|----------------|
| Read      |      00111 |                  0 |        0 |     1 | 00111001 (39h) |
| Write     |      00111 |                  0 |        0 |     0 | 00111000 (38h) |
| Read      |      00111 |                  1 |        0 |     1 | 00111101 (3Dh) |
| Write     |      00111 |                  1 |        0 |     0 | 00111100 (3Ch) |

Table 12. Transfer when master is writing one byte to slave

| Master   | ST   | SAD + W   |     | SUB   |     | DATA   |     | SP   |
|----------|------|-----------|-----|-------|-----|--------|-----|------|
| Slave    |      |           | SAK |       | SAK |        | SAK |      |

![Image](datasheet/LIS3MDLTR_artifacts/image_000024_4e7cf03fb14cc71caef00b294cd74bbadeabbb6fc356620092d7c176ffb762a0.png)

Table 13. Transfer when master is writing multiple bytes to slave

| Master   | ST   | SAD + W   |     | SUB   |     | DATA   |     | DATA   |     | SP   |
|----------|------|-----------|-----|-------|-----|--------|-----|--------|-----|------|
| Slave    |      |           | SAK |       | SAK |        | SAK |        | SAK |      |

## Table 14. Transfer when master is receiving (reading) one byte of data from slave

| Master   | ST   | SAD + W   |     | SUB   |     | SR   | SAD + R   |     |      | NMAK   | SP   |
|----------|------|-----------|-----|-------|-----|------|-----------|-----|------|--------|------|
| Slave    |      |           | SAK |       | SAK |      |           | SAK | DATA |        |      |

Table 15. Transfer when master is receiving (reading) multiple bytes of data from slave

| Master   | ST   | SAD+W   |     | SUB   |     | SR   | SAD+R   |     |      | MAK   |       | MAK   |      | NMAK   | SP   |
|----------|------|---------|-----|-------|-----|------|---------|-----|------|-------|-------|-------|------|--------|------|
| Slave    |      |         | SAK |       | SAK |      |         | SAK | DATA |       | DAT A |       | DATA |        |      |

Data are transmitted in byte format (DATA). Each data transfer contains 8 bits. The number of bytes transferred per transfer is unlimited. Data is transferred with the most significant bit (MSb) first. If a receiver cannot receive another complete byte of data until it has performed some other function, it can hold the clock line SCL LOW to force the transmitter into a wait state. Data transfer only continues when the receiver is ready for another byte and releases the data line. If a slave receiver does not acknowledge the slave address (i.e. it is not able to receive because it is performing some real-time function) the data line must be left HIGH by the slave. The Master can then abort the transfer. A LOW to HIGH transition on the SDA line while the SCL line is HIGH is defined as a STOP condition. Each data transfer must be terminated by the generation of a STOP (SP) condition.

In order to read multiple bytes, it is necessary to assert the most significant bit of the subaddress field. In other words, SUB(7) must be equal to 1, while SUB(6-0) represents the address of first register to be read.

In the presented communication format, MAK is Master acknowledge and NMAK is No Master Acknowledge.

## 5.2 SPI bus interface

The LIS3MDL SPI is a bus slave. The SPI allows writing to and reading from the registers of the device.

The serial interface interacts with the application through 4 wires: CS , SPC , SDI and SDO .

![Image](datasheet/LIS3MDLTR_artifacts/image_000025_34a083700171714a24316a08351b17b89d360175d0e485b6321f7e9cd3cd3fb8.png)

![Image](datasheet/LIS3MDLTR_artifacts/image_000026_f42305ad313e0649cca601072f00cf17120bfa5940f8c75e24c10c5d4e56ce6e.png)

Figure 6. Read and write protocol

![Image](datasheet/LIS3MDLTR_artifacts/image_000027_44569aad73c8c4ec713054afaf8afa85e45da523dc6dc567a391d44ea9c1448e.png)

CS is the serial port enable and it is controlled by the SPI master. It goes low at the start of the transmission and goes back high at the end. SPC is the serial port clock and it is controlled by the SPI master. It is stopped high when CS is high (no transmission). SDI and SDO are respectively the serial port data input and output. Those lines are driven at the falling edge of SPC and should be captured at the rising edge of SPC .

Both the read register and write register commands are completed in 16 clock pulses or in multiples of 8 in case of multiple byte read/write. Bit duration is the time between two falling edges of SPC . The first bit (bit 0) starts at the first falling edge of SPC after the falling edge of CS while the last bit (bit 15, bit 23, ...) starts at the last falling edge of SPC just before the rising edge of CS .

bit 0 : RW bit. When 0, the data DI(7:0) is written into the device. When 1, the data DO(7:0) from the device is read. In latter case, the chip will drive SDO at the start of bit 8.

bit 1 : MS bit. When 0, the address will remain unchanged in multiple read/write commands. When 1, the address is auto-incremented in multiple read/write commands.

bit 2-7 : address AD(5:0). This is the address field of the indexed register.

bit 8-15 : data DI(7:0) (write mode). This is the data that is written into the device (MSb first).

bit 8-15 : data DO(7:0) (read mode). This is the data that is read from the device (MSb first).

In multiple read/write commands further blocks of 8 clock periods will be added. When the MS bit is '0', the address used to read/write data remains the same for every block. When the MS bit is '1', the address used to read/write data is increased at every block.

The function and the behavior of SDI and SDO remain unchanged.

## 5.2.1 SPI read

Figure 7. SPI read protocol

![Image](datasheet/LIS3MDLTR_artifacts/image_000028_08af2e56938c649a0053e290392e8e3d56f54716144edfb54a9f4a23826926f5.png)

The SPI read command is performed with 16 clock pulses. A multiple byte read command is performed by adding blocks of 8 clock pulses to the previous one.

bit 0 : READ bit. The value is 1.

bit 1 : MS bit. When 0, does not increment address; when 1, increments the address in multiple reads.

bit 2-7 : address AD(5:0). This is the address field of the indexed register.

bit 8-15 : data DO(7:0) (read mode). This is the data that will be read from the device (MSb first).

bit 16-... : data DO(...-8). Further data in multiple byte reads.

Figure 8. Multiple byte SPI read protocol (2-byte example)

![Image](datasheet/LIS3MDLTR_artifacts/image_000029_1c19a66228ef04361c1516f85454768cf8170ab1cb350b86029c8ec393e1091e.png)

![Image](datasheet/LIS3MDLTR_artifacts/image_000030_5531b36bc3aa01bb2855d04cea3820dff30969656c2fd3a6d5f8de15919d337d.png)

## 5.2.2 SPI write

![Image](datasheet/LIS3MDLTR_artifacts/image_000031_3b47d4433e8db385a9755a1d0fb485a63e9aca249151d19cf6c3d792292d3a92.png)

Figure 9. SPI write protocol

![Image](datasheet/LIS3MDLTR_artifacts/image_000032_dc1b73c3aeaa4f74cbd9fc56a220f60ecaa2c343911392cbde9d0b4d7327e6c7.png)

The SPI Write command is performed with 16 clock pulses. A multiple byte write command is performed by adding blocks of 8 clock pulses to the previous one.

bit 0 : WRITE bit. The value is 0.

bit 1 : MS bit. When 0, does not increment the address; when 1, increments the address in multiple writes.

bit 2 -7 : address AD(5:0). This is the address field of the indexed register.

bit 8-15 : data DI(7:0) (write mode). This is the data that is written inside the device (MSb first).

bit 16-... : data DI(...-8). Further data in multiple byte writes.

Figure 10. Multiple byte SPI write protocol (2-byte example)

![Image](datasheet/LIS3MDLTR_artifacts/image_000033_65470c791819bf931a1e759f4f2be5e95964847af1b853fee5621e14936448d1.png)

## 5.2.3 SPI read in 3-wire mode

3-wire mode is entered by setting bit SIM to '1' (SPI serial interface mode selection) in CTRL\_REG3 (22h) .

When 3-wire mode is used, the SDO/SA1 pin has to be connected to GND or Vdd\_IO.

Figure 11. SPI read protocol in 3-wire mode

![Image](datasheet/LIS3MDLTR_artifacts/image_000034_bd1ef76e912de4aa819afcfd2e73d527fde4c2eae7f483c8e170be1dde929315.png)

The SPI read command is performed with 16 clock pulses:

bit 0 : READ bit. The value is 1.

bit 1 : MS bit. When 0, does not increment the address; when 1, increments the address in multiple reads.

bit 2-7 : address AD(5:0). This is the address field of the indexed register.

bit 8-15 : data DO(7:0) (read mode). This is the data that is read from the device (MSb first).

A multiple read command is also available in 3-wire mode.

![Image](datasheet/LIS3MDLTR_artifacts/image_000035_004dc5aec97f16d6da82107dd5fc19db1014b7cae34b598480718d82b0e6c63a.png)

