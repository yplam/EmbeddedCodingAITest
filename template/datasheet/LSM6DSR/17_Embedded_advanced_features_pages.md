## 12 Embedded advanced features pages

The table given below provides a list of the registers for the embedded advanced features page 0. These registers are accessible when PAGE\_SEL[3:0] are set to 0000 in PAGE\_SEL (02h) .

Table 271. Register address map - embedded advanced features page 0

|                   | Type   | Register address   | Register address   | Default   | Comment   |
|-------------------|--------|--------------------|--------------------|-----------|-----------|
| Name              |        | Hex                | Binary             |           |           |
| MAG_SENSITIVITY_L | r/w    | BA                 | 10111010           | 00100100  |           |
| MAG_SENSITIVITY_H | r/w    | BB                 | 10111011           | 00010110  |           |
| MAG_OFFX_L        | r/w    | C0                 | 11000000           | 00000000  |           |
| MAG_OFFX_H        | r/w    | C1                 | 11000001           | 00000000  |           |
| MAG_OFFY_L        | r/w    | C2                 | 11000010           | 00000000  |           |
| MAG_OFFY_H        | r/w    | C3                 | 11000011           | 00000000  |           |
| MAG_OFFZ_L        | r/w    | C4                 | 11000100           | 00000000  |           |
| MAG_OFFZ_H        | r/w    | C5                 | 11000101           | 00000000  |           |
| MAG_SI_XX_L       | r/w    | C6                 | 11000110           | 00000000  |           |
| MAG_SI_XX_H       | r/w    | C7                 | 11000111           | 00111100  |           |
| MAG_SI_XY_L       | r/w    | C8                 | 11001000           | 00000000  |           |
| MAG_SI_XY_H       | r/w    | C9                 | 11001001           | 00000000  |           |
| MAG_SI_XZ_L       | r/w    | CA                 | 11001010           | 00000000  |           |
| MAG_SI_XZ_H       | r/w    | CB                 | 11001011           | 00000000  |           |
| MAG_SI_YY_L       | r/w    | CC                 | 11001100           | 00000000  |           |
| MAG_SI_YY_H       | r/w    | CD                 | 11001101           | 00111100  |           |
| MAG_SI_YZ_L       | r/w    | CE                 | 11001110           | 00000000  |           |
| MAG_SI_YZ_H       | r/w    | CF                 | 11001111           | 00000000  |           |
| MAG_SI_ZZ_L       | r/w    | D0                 | 11010000           | 00000000  |           |
| MAG_SI_ZZ_H       | r/w    | D1                 | 11010001           | 00111100  |           |
| MAG_CFG_A         | r/w    | D4                 | 11010100           | 00000101  |           |
| MAG_CFG_B         | r/w    | D5                 | 11010101           | 00000010  |           |

![Image](datasheet/LSM6DSR_artifacts/image_000162_81b1fdb2ba39ec033d9f12ea0ba1fac2ddaf325812aa64320c1a69cb77f98c32.png)

166

The table given below provides a list of the registers for the embedded advanced features page 1. These registers are accessible when PAGE\_SEL[3:0] are set to 0001 in PAGE\_SEL (02h) .

Table 272. Register address map - embedded advanced features page 1

|                     |      | Register address   | Register address   | Default   | Comment   |
|---------------------|------|--------------------|--------------------|-----------|-----------|
| Name                | Type | Hex                | Binary             |           |           |
| FSM_LC_TIMEOUT_L    | r/w  | 7A                 | 01111010           | 00000000  |           |
| FSM_LC_TIMEOUT_H    | r/w  | 7B                 | 01111011           | 00000000  |           |
| FSM_PROGRAMS        | r/w  | 7C                 | 01111100           | 00000000  |           |
| FSM_START_ADD_L     | r/w  | 7E                 | 01111110           | 00000000  |           |
| FSM_START_ADD_H     | r/w  | 7F                 | 01111111           | 00000000  |           |
| PEDO_CMD_REG        | r/w  | 83                 | 10000011           | 00000000  |           |
| PEDO_DEB_STEPS_CONF | r/w  | 84                 | 10000100           | 00001010  |           |
| PEDO_SC_DELTAT_L    | r/w  | D0                 | 11010000           | 00000000  |           |
| PEDO_SC_DELTAT_H    | r/w  | D1                 | 11010001           | 00000000  |           |

Registers marked as Reserved must not be changed. Writing to those registers may cause permanent damage to the device.

The content of the registers that are loaded at boot should not be changed. They contain the factory calibration values. Their content is automatically restored when the device is powered up.

## Write procedure example:

Example: write value 06h register at address 84h (PEDO\_DEB\_STEPS\_CONF) in Page 1

1. Write bit FUNC\_CFG\_EN = 1 in FUNC\_CFG\_ACCESS (01h)
2. Write bit PAGE\_WRITE = 1 in PAGE\_RW (17h) register
3. Write 0001 in PAGE\_SEL[3:0] field of register PAGE\_SEL (02h)
4. Write 84h in PAGE\_ADDR register (08h)
5. Write 06h in PAGE\_DATA register (09h)
6. Write bit PAGE\_WRITE = 0 in PAGE\_RW (17h) register
7. Write bit FUNC\_CFG\_EN = 0 in FUNC\_CFG\_ACCESS (01h)
8. // Enable access to embedded functions registers
9. // Select write operation mode
10. // Select page 1
11. // Set address
12. // Set value to be written
13. // Write operation disabled
14. // Disable access to embedded functions registers

![Image](datasheet/LSM6DSR_artifacts/image_000163_d32b609c209c34fdc9d75dfc4cc936a250869397faa55e191bc0a224255a3721.png)

## Read procedure example:

Example: read value of register at address 84h (PEDO\_DEB\_STEPS\_CONF) in Page 1

| 1. Write bit FUNC_CFG_EN = 1   in FUNC_CFG_ACCESS (01h)           | // Enable access to embedded functions registers   |
|-------------------------------------------------------------------|----------------------------------------------------|
| 2. Write bit PAGE_READ = 1   in PAGE_RW (17h) register            | // Select read operation mode                      |
| 3. Write 0001 in PAGE_SEL[3:0] field   of register PAGE_SEL (02h) | // Select page 1                                   |
| 4. Write 84h in PAGE_ADDR register (08h)                          | // Set address                                     |
| 5. Read value of PAGE_DATA register (09h)                         | // Get register value                              |
| 6. Write bit PAGE_READ = 0   in PAGE_RW (17h) register            | // Read operation disabled                         |
| 7. Write bit FUNC_CFG_EN = 0 in  FUNC_CFG_ACCESS (01h)            | // Disable access to embedded functions registers  |

Note: Steps 1 and 2 of both procedures are intended to be performed at the beginning of the procedure. Steps 6 and 7 of both procedures are intended to be performed at the end of the procedure. If the procedure involves multiple operations, only steps 3, 4 and 5 must be repeated for each operation. If, in particular, the multiple operations involve consecutive registers, only step 5 can be performed.

![Image](datasheet/LSM6DSR_artifacts/image_000164_81b1fdb2ba39ec033d9f12ea0ba1fac2ddaf325812aa64320c1a69cb77f98c32.png)

166

