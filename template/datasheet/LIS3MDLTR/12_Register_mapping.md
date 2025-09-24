## 6 Register mapping

The table below provides a list of the 8-bit registers embedded in the device and their respective addresses.

Table 16. Register address map

| Name       | Type   | Register address   | Register address   | Default   | Comment        |
|------------|--------|--------------------|--------------------|-----------|----------------|
|            |        | Hex                | Binary             |           |                |
| Reserved   |        | 00 - 0E            | --                 | --        | Reserved       |
| WHO_AM_I   | r      | 0F                 | 0000 1111          | 00111101  | Dummy register |
| Reserved   |        | 10 - 1F            | --                 | --        | Reserved       |
| CTRL_REG1  | r/w    | 20                 | 0010 0000          | 00010000  |                |
| CTRL_REG2  | r/w    | 21                 | 0010 0001          | 00000000  |                |
| CTRL_REG3  | r/w    | 22                 | 0010 0010          | 00000011  |                |
| CTRL_REG4  | r/w    | 23                 | 0010 0011          | 00000000  |                |
| CTRL_REG5  | r/w    | 24                 | 0010 0100          | 00000000  |                |
| Reserved   |        | 25 - 26            | --                 | --        | Reserved       |
| STATUS_REG | r      | 27                 | 0010 0111          | Output    |                |
| OUT_X_L    | r      | 28                 | 0010 1000          | Output    |                |
| OUT_X_H    | r      | 29                 | 0010 1001          | Output    |                |
| OUT_Y_L    | r      | 2A                 | 0010 1010          | Output    |                |
| OUT_Y_H    | r      | 2B                 | 0010 1011          | Output    |                |
| OUT_Z_L    | r      | 2C                 | 0010 1100          | Output    |                |
| OUT_Z_H    | r      | 2D                 | 0010 1101          | Output    |                |
| TEMP_OUT_L | r      | 2E                 | 0010 1110          | Output    |                |
| TEMP_OUT_H | r      | 2F                 | 0010 1111          | Output    |                |
| INT_CFG    | r/w    | 30                 | 00110000           | 11101000  |                |
| INT_SRC    | r      | 31                 | 00110001           | 00000000  |                |
| INT_THS_L  | r/w    | 32                 | 00110010           | 00000000  |                |
| INT_THS_H  | r/w    | 33                 | 00110011           | 00000000  |                |

Registers marked Reserved or not listed in the table above must not be changed. Writing to those registers may cause permanent damage to the device.

The content of the registers that are loaded at boot should not be changed. They contain the factory calibration values. Their content is automatically restored when the device is powered up.

![Image](datasheet/LIS3MDLTR_artifacts/image_000036_3b47d4433e8db385a9755a1d0fb485a63e9aca249151d19cf6c3d792292d3a92.png)

