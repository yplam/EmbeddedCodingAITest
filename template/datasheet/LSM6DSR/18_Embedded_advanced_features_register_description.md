## 13 Embedded advanced features register description

## 13.1 Page 0 - Embedded advanced features registers

## 13.1.1 MAG\_SENSITIVITY\_L (BAh) and MAG\_SENSITIVITY\_H (BBh)

External magnetometer sensitivity value register for the Finite State Machine (r/w).

This register corresponds to the LSB-to-gauss conversion value of the external magnetometer sensor. The register value is expressed as half-precision floating-point format: SEEEEEFFFFFFFFFF (S: 1 sign bit; E: 5 exponent bits; F: 10 fraction bits). Default value of MAG\_SENS[15:0] is 0x1624, corresponding to 0.0015 gauss/LSB.

## Table 273. MAG\_SENSITIVITY\_L register

| MAG_ SENS_7   | MAG_ SENS_6   | MAG_ SENS_5   | MAG_ SENS_4   | MAG_ SENS_3   | MAG_ SENS_2   | MAG_ SENS_1   | MAG_ SENS_0   |
|---------------|---------------|---------------|---------------|---------------|---------------|---------------|---------------|

## Table 274. MAG\_SENSITIVITY\_L register description

| MAG_SENS_[7:0]   | External magnetometer sensitivity (LSbyte). Default value: 00100100   |
|------------------|-----------------------------------------------------------------------|

## Table 275. MAG\_SENSITIVITY\_H register

| MAG_ SENS_15   | MAG_ SENS_14   | MAG_ SENS_13   | MAG_ SENS_12   | MAG_ SENS_11   | MAG_ SENS_10   | MAG_ SENS_9   | MAG_ SENS_8   |
|----------------|----------------|----------------|----------------|----------------|----------------|---------------|---------------|

## Table 276. MAG\_SENSITIVITY\_H register description

MAG\_SENS\_[15:8] External magnetometer sensitivity (MSbyte). Default value: 00010110

## 13.1.2 MAG\_OFFX\_L (C0h) and MAG\_OFFX\_H (C1h)

Offset for X-axis hard-iron compensation register (r/w).

The value is expressed as half-precision floating-point format: SEEEEEFFFFFFFFFF (S: 1 sign bit; E: 5 exponent bits; F: 10 fraction bits).

## Table 277. MAG\_OFFX\_L register

| MAG_OFF X_7   | MAG_OFF   | MAG_OFF   | MAG_OFF   | MAG_OFF   | MAG_OFF   | MAG_OFF   | MAG_OFF   |
|---------------|-----------|-----------|-----------|-----------|-----------|-----------|-----------|
|               | X_6       | X_5       | X_4       | X_3       | X_2       | X_1       | X_0       |

## Table 278. MAG\_OFFX\_L register description

| MAG_OFFX_[7:0]   | Offset for X-axis hard-iron compensation (LSbyte). Default value: 00000000   |
|------------------|------------------------------------------------------------------------------|

## Table 279. MAG\_OFFX\_H register

| MAG_OFF X_15   | MAG_OFF   | MAG_OFF   | MAG_OFF   | MAG_OFF   | MAG_OFF   | MAG_OFF   | MAG_OFF   |
|----------------|-----------|-----------|-----------|-----------|-----------|-----------|-----------|
|                | X_14      | X_13      | X_12      | X_11      | X_10      | X_9       | X_8       |

## Table 280. MAG\_OFFX\_H register description

| MAG_OFFX_[15:8]   | Offset for X-axis hard-iron compensation (MSbyte). Default value: 00000000   |
|-------------------|------------------------------------------------------------------------------|

![Image](datasheet/LSM6DSR_artifacts/image_000165_352b8a10e7d3a2267100de29980ed65e1c8d4fd1862c41219deee3d1b5824273.png)

## 13.1.3 MAG\_OFFY\_L (C2h) and MAG\_OFFY\_H (C3h)

Offset for Y-axis hard-iron compensation register (r/w).

The value is expressed as half-precision floating-point format: SEEEEEFFFFFFFFFF (S: 1 sign bit; E: 5 exponent bits; F: 10 fraction bits).

## Table 281. MAG\_OFFY\_L register

| MAG_OFF Y_7   | MAG_OFF   | MAG_OFF   | MAG_OFF   | MAG_OFF   | MAG_OFF   | MAG_OFF   | MAG_OFF   |
|---------------|-----------|-----------|-----------|-----------|-----------|-----------|-----------|
|               | Y_6       | Y_5       | Y_4       | Y_3       | Y_2       | Y_1       | Y_0       |

## Table 282. MAG\_OFFY\_L register description

| MAG_OFFY_[7:0]   | Offset for Y-axis hard-iron compensation (LSbyte). Default value: 00000000   |
|------------------|------------------------------------------------------------------------------|

## Table 283. MAG\_OFFY\_H register

| MAG_OFF Y_15   | MAG_OFF   | MAG_OFF   | MAG_OFF   | MAG_OFF   | MAG_OFF   | MAG_OFF   | MAG_OFF   |
|----------------|-----------|-----------|-----------|-----------|-----------|-----------|-----------|
|                | Y_14      | Y_13      | Y_12      | Y_11      | Y_10      | Y_9       | Y_8       |

## Table 284. MAG\_OFFY\_H register description

Offset for Y-axis hard-iron compensation (MSbyte). Default value: 00000000

MAG\_OFFY\_[15:8]

## 13.1.4 MAG\_OFFZ\_L (C4h) and MAG\_OFFZ\_H (C5h)

Offset for Z-axis hard-iron compensation register (r/w).

The value is expressed as half-precision floating-point format: SEEEEEFFFFFFFFFF (S: 1 sign bit; E: 5 exponent bits; F: 10 fraction bits).

## Table 285. MAG\_OFFZ\_L register

| MAG_OFF Z_7   | MAG_OFF Z_6   | MAG_OFF Z_5   | MAG_OFF Z_4   | MAG_OFF Z_3   | MAG_OFF Z_2   | MAG_OFF Z_1   | MAG_OFF Z_0   |
|---------------|---------------|---------------|---------------|---------------|---------------|---------------|---------------|

## Table 286. MAG\_OFFZ\_L register description

| MAG_OFFZ_[7:0]   | Offset for Z-axis hard-iron compensation (LSbyte). Default value: 00000000   |
|------------------|------------------------------------------------------------------------------|

## Table 287. MAG\_OFFZ\_H register

| MAG_OFF Z_15   | MAG_OFF Z_14   | MAG_OFF Z_13   | MAG_OFF Z_12   | MAG_OFF Z_11   | MAG_OFF Z_10   | MAG_OFF   | MAG_OFF Z_8   |
|----------------|----------------|----------------|----------------|----------------|----------------|-----------|---------------|
|                |                |                |                |                |                | Z_9       |               |

## Table 288. MAG\_OFFZ\_H register description

| MAG_OFFZ_[15:8]   | Offset for Z-axis hard-iron compensation (MSbyte). Default value: 00000000   |
|-------------------|------------------------------------------------------------------------------|

![Image](datasheet/LSM6DSR_artifacts/image_000166_e52d5855219b7ceb910939c9d0d7762059d5f728130e29e3e9af2c78dbf73aa0.png)

166

## 13.1.5 MAG\_SI\_XX\_L (C6h) and MAG\_SI\_XX\_H (C7h)

Soft-iron (3x3 symmetric) matrix correction register (r/w).

The value is expressed as half-precision floating-point format: SEEEEEFFFFFFFFFF (S: 1 sign bit; E: 5 exponent bits; F: 10 fraction bits).

## Table 289. MAG\_SI\_XX\_L register

| MAG_SI_ XX_7   | MAG_SI_   | MAG_SI_ XX_5   | MAG_SI_   | MAG_SI_ XX_3   | MAG_SI_   | MAG_SI_   | MAG_SI_ XX_0   |
|----------------|-----------|----------------|-----------|----------------|-----------|-----------|----------------|
|                | XX_6      |                | XX_4      |                | XX_2      | XX_1      |                |

## Table 290. MAG\_SI\_XX\_L register description

Soft-iron correction row1 col1 coefficient (LSbyte). Default value: 00000000

## Table 291. MAG\_SI\_XX\_H register

| MAG_SI_ XX_15   | MAG_SI_ XX_14   | MAG_SI_ XX_13   | MAG_SI_ XX_12   | MAG_SI_ XX_11   | MAG_SI_ XX_10   | MAG_SI_ XX_9   | MAG_SI_ XX_8   |
|-----------------|-----------------|-----------------|-----------------|-----------------|-----------------|----------------|----------------|

## Table 292. MAG\_SI\_XX\_H register description

Soft-iron correction row1 col1 coefficient (MSbyte). Default value: 00111100

MAG\_SI\_XX\_[15:8]

## 13.1.6 MAG\_SI\_XY\_L (C8h) and MAG\_SI\_XY\_H (C9h)

Soft-iron (3x3 symmetric) matrix correction register (r/w).

The value is expressed as half-precision floating-point format: SEEEEEFFFFFFFFFF (S: 1 sign bit; E: 5 exponent bits; F: 10 fraction bits).

## Table 293. MAG\_SI\_XY\_L register

| MAG_SI_ XY_7   | MAG_SI_ XY_6   | MAG_SI_ XY_5   | MAG_SI_ XY_4   | MAG_SI_ XY_3   | MAG_SI_ XY_2   | MAG_SI_ XY_1   | MAG_SI_ XY_0   |
|----------------|----------------|----------------|----------------|----------------|----------------|----------------|----------------|

## Table 294. MAG\_SI\_XY\_L register description

| MAG_SI_XY_[7:0]   | Soft-iron correction row1 col2 (and row2 col1) coefficient (LSbyte). Default  value: 00000000   |
|-------------------|-------------------------------------------------------------------------------------------------|

## Table 295. MAG\_SI\_XY\_H register

| MAG_SI_ XY_15   | MAG_SI_ XY_14   | MAG_SI_ XY_13   | MAG_SI_ XY_12   | MAG_SI_ XY_11   | MAG_SI_ XY_10   | MAG_SI_ XY_9   | MAG_SI_ XY_8   |
|-----------------|-----------------|-----------------|-----------------|-----------------|-----------------|----------------|----------------|

## Table 296. MAG\_SI\_XY\_H register description

| MAG_SI_XY_[15:8]   | Soft-iron correction row1 col2 (and row2 col1) coefficient (MSbyte). Default  value: 00000000   |
|--------------------|-------------------------------------------------------------------------------------------------|

![Image](datasheet/LSM6DSR_artifacts/image_000167_10f8bafe388b00350753fc96447d0756b350682017034ee364747d0f9d77aa52.png)

MAG\_SI\_XX\_[7:0]

## 13.1.7 MAG\_SI\_XZ\_L (CAh) and MAG\_SI\_XZ\_H (CBh)

Soft-iron (3x3 symmetric) matrix correction register (r/w).

The value is expressed as half-precision floating-point format: SEEEEEFFFFFFFFFF (S: 1 sign bit; E: 5 exponent bits; F: 10 fraction bits).

## Table 297. MAG\_SI\_XZ\_L register

| MAG_SI_   | MAG_SI_   | MAG_SI_   | MAG_SI_   | MAG_SI_   | MAG_SI_   | MAG_SI_   | MAG_SI_   |
|-----------|-----------|-----------|-----------|-----------|-----------|-----------|-----------|
| XZ_7      | XZ_6      | XZ_5      | XZ_4      | XZ_3      | XZ_2      | XZ_1      | XZ_0      |

## Table 298. MAG\_SI\_XZ\_L register description

Soft-iron correction row1 col3 (and row3 col1) coefficient (LSbyte). Default value: 00000000

## Table 299. MAG\_SI\_XZ\_H register

| MAG_SI_ XZ_15   | MAG_SI_ XZ_14   | MAG_SI_ XZ_13   | MAG_SI_ XZ_12   | MAG_SI_ XZ_11   | MAG_SI_ XZ_10   | MAG_SI_ XZ_9   | MAG_SI_ XZ_8   |
|-----------------|-----------------|-----------------|-----------------|-----------------|-----------------|----------------|----------------|

## Table 300. MAG\_SI\_XZ\_H register description

Soft-iron correction row1 col3 (and row3 col1) coefficient (MSbyte). Default value: 00000000

MAG\_SI\_XZ\_[15:8]

## 13.1.8 MAG\_SI\_YY\_L (CCh) and MAG\_SI\_YY\_H (CDh)

Soft-iron (3x3 symmetric) matrix correction register (r/w).

The value is expressed as half-precision floating-point format: SEEEEEFFFFFFFFFF (S: 1 sign bit; E: 5 exponent bits; F: 10 fraction bits).

## Table 301. MAG\_SI\_YY\_L register

| MAG_SI_ YY_7   | MAG_SI_ YY_6   | MAG_SI_ YY_5   | MAG_SI_ YY_4   | MAG_SI_ YY_3   | MAG_SI_ YY_2   | MAG_SI_ YY_1   | MAG_SI_ YY_0   |
|----------------|----------------|----------------|----------------|----------------|----------------|----------------|----------------|

## Table 302. MAG\_SI\_YY\_L register description

| MAG_SI_YY_[7:0]   | Soft-iron correction row2 col2 coefficient (LSbyte). Default value: 00000000   |
|-------------------|--------------------------------------------------------------------------------|

## Table 303. MAG\_SI\_YY\_H register

| MAG_SI_ YY_15   | MAG_SI_ YY_14   | MAG_SI_ YY_13   | MAG_SI_ YY_12   | MAG_SI_ YY_11   | MAG_SI_ YY_10   | MAG_SI_ YY_9   | MAG_SI_ YY_8   |
|-----------------|-----------------|-----------------|-----------------|-----------------|-----------------|----------------|----------------|

## Table 304. MAG\_SI\_YY\_H register description

| MAG_SI_YY_[15:8] Soft-iron correction row2 col2 coefficient (MSbyte). Default value: 00111100   |
|-------------------------------------------------------------------------------------------------|

![Image](datasheet/LSM6DSR_artifacts/image_000168_8691f77bbd3f1b3faa3689f65b4be119724affb01aa09999892edd21e48c061b.png)

MAG\_SI\_XZ\_[7:0]

166

## 13.1.9 MAG\_SI\_YZ\_L (CEh) and MAG\_SI\_YZ\_H (CFh)

Soft-iron (3x3 symmetric) matrix correction register (r/w).

The value is expressed as half-precision floating-point format: SEEEEEFFFFFFFFFF (S: 1 sign bit; E: 5 exponent bits; F: 10 fraction bits).

## Table 305. MAG\_SI\_YZ\_L register

| MAG_SI_ YZ_7   | MAG_SI_ YZ_6   | MAG_SI_ YZ_5   | MAG_SI_ YZ_4   | MAG_SI_ YZ_3   | MAG_SI_ YZ_2   | MAG_SI_ YZ_1   | MAG_SI_ YZ_0   |
|----------------|----------------|----------------|----------------|----------------|----------------|----------------|----------------|

## Table 306. MAG\_SI\_YZ\_L register description

Soft-iron correction row2 col3 (and row3 col2) coefficient (LSbyte). Default value: 00000000

## Table 307. MAG\_SI\_YZ\_H register

| MAG_SI_ YZ_15   | MAG_SI_ YZ_14   | MAG_SI_ YZ_13   | MAG_SI_ YZ_12   | MAG_SI_ YZ_11   | MAG_SI_ YZ_10   | MAG_SI_ YZ_9   | MAG_SI_ YZ_8   |
|-----------------|-----------------|-----------------|-----------------|-----------------|-----------------|----------------|----------------|

## Table 308. MAG\_SI\_YZ\_H register description

Soft-iron correction row2 col3 (and row3 col2) coefficient (MSbyte). Default value: 00000000

MAG\_SI\_YZ\_[15:8]

## 13.1.10 MAG\_SI\_ZZ\_L (D0h) and MAG\_SI\_ZZ\_H (D1h)

Soft-iron (3x3 symmetric) matrix correction register (r/w).

The value is expressed as half-precision floating-point format: SEEEEEFFFFFFFFFF (S: 1 sign bit; E: 5 exponent bits; F: 10 fraction bits).

## Table 309. MAG\_SI\_ZZ\_L register

| MAG_SI_ ZZ_7   | MAG_SI_ ZZ_6   | MAG_SI_ ZZ_5   | MAG_SI_ ZZ_4   | MAG_SI_ ZZ_3   | MAG_SI_ ZZ_2   | MAG_SI_ ZZ_1   | MAG_SI_ ZZ_0   |
|----------------|----------------|----------------|----------------|----------------|----------------|----------------|----------------|

## Table 310. MAG\_SI\_ZZ\_L register description

| MAG_SI_ZZ_[7:0]   | Soft-iron correction row3 col3 coefficient (LSbyte). Default value: 00000000   |
|-------------------|--------------------------------------------------------------------------------|

## Table 311. MAG\_SI\_ZZ\_H register

| MAG_SI_ ZZ_15   | MAG_SI_ ZZ_14   | MAG_SI_ ZZ_13   | MAG_SI_ ZZ_12   | MAG_SI_ ZZ_11   | MAG_SI_ ZZ_10   | MAG_SI_ ZZ_9   | MAG_SI_ ZZ_8   |
|-----------------|-----------------|-----------------|-----------------|-----------------|-----------------|----------------|----------------|

## Table 312. MAG\_SI\_ZZ\_H register description

| MAG_SI_ZZ_[15:8] Soft-iron correction row3 col3 coefficient (MSbyte). Default value: 00111100   |
|-------------------------------------------------------------------------------------------------|

![Image](datasheet/LSM6DSR_artifacts/image_000169_10f8bafe388b00350753fc96447d0756b350682017034ee364747d0f9d77aa52.png)

MAG\_SI\_YZ\_[7:0]

## 13.1.11 MAG\_CFG\_A (D4h)

External magnetometer coordinates (Z and Y axes) rotation register (r/w).

## Table 313. MAG\_CFG\_A register

| 0 (1)   | MAG_Y_ AXIS2   | MAG_Y_ AXIS1   | MAG_Y_ AXIS0   | 0 (1)   | MAG_Z_ AXIS2   | MAG_Z_ AXIS1   | MAG_Z_ AXIS0   |
|---------|----------------|----------------|----------------|---------|----------------|----------------|----------------|

1. This bit must be set to '0' for the correct operation of the device.

## Table 314. MAG\_CFG\_A description

| MAG_Y_AXIS[2:0]   | Magnetometer Y-axis coordinates rotation (to be aligned to  accelerometer/gyroscope axes orientation) (000: Y = Y; (default) 001: Y = -Y;  010: Y = X;  011: Y = -X;  100: Y = -Z;  101: Y = Z; Others: Y = Y)   |
|-------------------|------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| MAG_Z_AXIS[2:0]   | Magnetometer Z-axis coordinates rotation (to be aligned to  accelerometer/gyroscope axes orientation) (000: Z = Y; 001: Z = -Y;  010: Z = X;  011: Z = -X;  100: Z = -Z;  101: Z = Z; (default) Others: Z = Y)   |

## 13.1.12 MAG\_CFG\_B (D5h)

External magnetometer coordinates (X-axis) rotation register (r/w).

## Table 315. MAG\_CFG\_B register

| 0 (1)   | 0 (1)   | 0 (1)   | 0 (1)   | 0 (1)   | MAG_X_ AXIS2   | MAG_X_ AXIS1   | MAG_X_ AXIS0   |
|---------|---------|---------|---------|---------|----------------|----------------|----------------|

1. This bit must be set to '0' for the correct operation of the device.

## Table 316. MAG\_CFG\_B description

| MAG_X_AXIS[2:0]   | Magnetometer X-axis coordinates rotation (to be aligned to  accelerometer/gyroscope axes orientation) (000: X = Y;  001: X = -Y;  010: X = X; (default) 011: X = -X;  100: X = -Z;   |
|-------------------|--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|

![Image](datasheet/LSM6DSR_artifacts/image_000170_8691f77bbd3f1b3faa3689f65b4be119724affb01aa09999892edd21e48c061b.png)

166

## 13.2 Page 1 - Embedded advanced features registers

## 13.2.1 FSM\_LC\_TIMEOUT\_L (7Ah) and FSM\_LC\_TIMEOUT\_H (7Bh)

FSM long counter timeout register (r/w).

The long counter timeout value is an unsigned integer value (16-bit format). When the long counter value reached this value, the FSM generates an interrupt.

## Table 317. FSM\_LC\_TIMEOUT\_L register

| FSM_LC_ TIMEOUT 7   | FSM_LC_ TIMEOUT 6   | FSM_LC_ TIMEOUT 5   | FSM_LC_ TIMEOUT 4   | FSM_LC_ TIMEOUT 3   | FSM_LC_ TIMEOUT 2   | FSM_LC_ TIMEOUT 1   | FSM_LC_ TIMEOUT 0   |
|---------------------|---------------------|---------------------|---------------------|---------------------|---------------------|---------------------|---------------------|

## Table 318. FSM\_LC\_TIMEOUT\_L register description

| FSM_LC_  TIMEOUT[7:0]   | FSM long counter timeout value (LSbyte). Default value: 00000000   |
|-------------------------|--------------------------------------------------------------------|

## Table 319. FSM\_LC\_TIMEOUT\_H register

| FSM_LC_ TIMEOUT 15   | FSM_LC_ TIMEOUT 14   | FSM_LC_ TIMEOUT 13   | FSM_LC_ TIMEOUT 12   | FSM_LC_ TIMEOUT 11   | FSM_LC_ TIMEOUT 10   | FSM_LC_ TIMEOUT 9   | FSM_LC_ TIMEOUT 8   |
|----------------------|----------------------|----------------------|----------------------|----------------------|----------------------|---------------------|---------------------|

## Table 320. FSM\_LC\_TIMEOUT\_H register description

| FSM_LC_  TIMEOUT[15:8]   | FSM long counter timeout value (MSbyte). Default value: 00000000   |
|--------------------------|--------------------------------------------------------------------|

## 13.2.2 FSM\_PROGRAMS (7Ch)

FSM number of programs register (r/w).

## Table 321. FSM\_PROGRAMS register

| FSM_N_ PROG7   | FSM_N_ PROG6   | FSM_N_ PROG5   | FSM_N_ PROG4   | FSM_N_ PROG3   | FSM_N_ PROG2   | FSM_N_ PROG1   | FSM_N_ PROG0   |
|----------------|----------------|----------------|----------------|----------------|----------------|----------------|----------------|

## Table 322. FSM\_PROGRAMS register description

| FSM_N_PROG[7:0]   | Number of FSM programs; must be less than or equal to 16.   Default value: 00000000   |
|-------------------|---------------------------------------------------------------------------------------|

![Image](datasheet/LSM6DSR_artifacts/image_000171_10f8bafe388b00350753fc96447d0756b350682017034ee364747d0f9d77aa52.png)

## 13.2.3 FSM\_START\_ADD\_L (7Eh) and FSM\_START\_ADD\_H (7Fh)

FSM start address register (r/w). First available address is 0x033C.

## Table 323. FSM\_START\_ADD\_L register

| FSM_ START7   | FSM_ START6   | FSM_ START5   | FSM_ START4   | FSM_ START3   | FSM_ START2   | FSM_ START1   | FSM_ START0   |
|---------------|---------------|---------------|---------------|---------------|---------------|---------------|---------------|

## Table 324. FSM\_START\_ADD\_L register description

| FSM_START[7:0]   | FSM start address value (LSbyte). Default value: 00000000   |
|------------------|-------------------------------------------------------------|

## Table 325. FSM\_START\_ADD\_H register

| FSM_ START15   | FSM_ START14   | FSM_ START13   | FSM_ START12   | FSM_ START11   | FSM_ START10   | FSM_ START9   | FSM_ START8   |
|----------------|----------------|----------------|----------------|----------------|----------------|---------------|---------------|

## Table 326. FSM\_START\_ADD\_H register description

| FSM_START[15:8]   | FSM start address value (MSbyte). Default value: 00000000   |
|-------------------|-------------------------------------------------------------|

## 13.2.4 PEDO\_CMD\_REG (83h)

Pedometer configuration register (r/w)

## Table 327. PEDO\_CMD\_REG register

| 0 (1)   | 0 (1)   | 0 (1)   | 0 (1)   | CARRY_ COUNT_EN   | FP_ REJECTION_ EN   | 0 (1)   | AD_ DET_EN   |
|---------|---------|---------|---------|-------------------|---------------------|---------|--------------|

1. This bit must be set to '0' for the correct operation of the device.

## Table 328. PEDO\_CMD\_REG register description

| CARRY_COUNT_EN      | Set when user wants to generate interrupt only on count overflow event.   |
|---------------------|---------------------------------------------------------------------------|
| FP_REJECTION_EN (1) | Enables the false-positive rejection feature.                             |
| AD_DET_EN (2)       | Enables the advanced detection feature.                                   |

1. This bit is effective if the PEDO\_ADV\_EN bit of EMB\_FUNC\_EN\_B (05h) is set to 1 and the PEDO\_FPR\_ADF\_DIS bit of ADV\_PEDO (03h) is set to 0.
2. This bit is effective if the FP\_REJECTION\_EN bit in PEDO\_CMD\_REG (83h) is set to 1, the PEDO\_ADV\_EN bit of EMB\_FUNC\_EN\_B (05h) is set to 1 and the PEDO\_FPR\_ADF\_DIS bit of ADV\_PEDO (03h) is set to 0.

## 13.2.5 PEDO\_DEB\_STEPS\_CONF (84h)

Pedometer debounce configuration register (r/w)

## Table 329. PEDO\_DEB\_STEPS\_CONF register

| DEB_ STEP7   | DEB_ STEP6   | DEB_ STEP5   | DEB_ STEP4   | DEB_ STEP3   | DEB_ STEP2   | DEB_ STEP1   | DEB_ STEP0   |
|--------------|--------------|--------------|--------------|--------------|--------------|--------------|--------------|

## Table 330. PEDO\_DEB\_STEPS\_CONF register description

| DEB_STEP[7:0]   | Debounce threshold. Minimum number of steps to increment the step counter  (debounce). Default value: 00001010   |
|-----------------|------------------------------------------------------------------------------------------------------------------|

![Image](datasheet/LSM6DSR_artifacts/image_000172_e52d5855219b7ceb910939c9d0d7762059d5f728130e29e3e9af2c78dbf73aa0.png)

166

## 13.2.6 PEDO\_SC\_DELTAT\_L (D0h) &amp; PEDO\_SC\_DELTAT\_H (D1h)

Time period register for step detection on delta time (r/w)

## Table 331. PEDO\_SC\_DELTAT\_L register

| PD_SC_7                              | PD_SC_6                              | PD_SC_5                              | PD_SC_4                              | PD_SC_3                              | PD_SC_2                              | PD_SC_1                              | PD_SC_0                              |
|--------------------------------------|--------------------------------------|--------------------------------------|--------------------------------------|--------------------------------------|--------------------------------------|--------------------------------------|--------------------------------------|
| Table 332. PEDO_SC_DELTAT_H register | Table 332. PEDO_SC_DELTAT_H register | Table 332. PEDO_SC_DELTAT_H register | Table 332. PEDO_SC_DELTAT_H register | Table 332. PEDO_SC_DELTAT_H register | Table 332. PEDO_SC_DELTAT_H register | Table 332. PEDO_SC_DELTAT_H register | Table 332. PEDO_SC_DELTAT_H register |
| PD_SC_15                             | PD_SC_14                             | PD_SC_13                             | PD_SC_12                             | PD_SC_11                             | PD_SC_10                             | PD_SC_9                              | PD_SC_8                              |

## Table 333. PEDO\_SC\_DELTAT\_H/L register description

PD\_SC\_[15:0]

Time period value (1LSB = 6.4 ms)

![Image](datasheet/LSM6DSR_artifacts/image_000173_17e718dabbd2b6b559d66abec2c19f69ee416f7cdf4ed16b3413a516b2cebe86.png)

## 14 Sensor hub register mapping

The table given below provides a list of the registers for the sensor hub functions available in the device and the corresponding addresses. The sensor hub registers are accessible when bit SHUB\_REG\_ACCESS is set to '1' in FUNC\_CFG\_ACCESS (01h) .

Table 334. Register address map - sensor hub registers

|               | Type   | Register address   | Register address   | Default   | Comment   |
|---------------|--------|--------------------|--------------------|-----------|-----------|
| Name          |        | Hex                | Binary             |           |           |
| SENSOR_HUB_1  | r      | 02                 | 00000010           | output    |           |
| SENSOR_HUB_2  | r      | 03                 | 00000011           | output    |           |
| SENSOR_HUB_3  | r      | 04                 | 00000100           | output    |           |
| SENSOR_HUB_4  | r      | 05                 | 00000101           | output    |           |
| SENSOR_HUB_5  | r      | 06                 | 00000110           | output    |           |
| SENSOR_HUB_6  | r      | 07                 | 00000111           | output    |           |
| SENSOR_HUB_7  | r      | 08                 | 00001000           | output    |           |
| SENSOR_HUB_8  | r      | 09                 | 00001001           | output    |           |
| SENSOR_HUB_9  | r      | 0A                 | 00001010           | output    |           |
| SENSOR_HUB_10 | r      | 0B                 | 00001011           | output    |           |
| SENSOR_HUB_11 | r      | 0C                 | 00001100           | output    |           |
| SENSOR_HUB_12 | r      | 0D                 | 00001101           | output    |           |
| SENSOR_HUB_13 | r      | 0E                 | 00001110           | output    |           |
| SENSOR_HUB_14 | r      | 0F                 | 00001111           | output    |           |
| SENSOR_HUB_15 | r      | 10                 | 00010000           | output    |           |
| SENSOR_HUB_16 | r      | 11                 | 00010001           | output    |           |
| SENSOR_HUB_17 | r      | 12                 | 00010010           | output    |           |
| SENSOR_HUB_18 | r      | 13                 | 00010011           | output    |           |
| MASTER_CONFIG | rw     | 14                 | 00010100           | 00000000  |           |
| SLV0_ADD      | rw     | 15                 | 00010101           | 00000000  |           |
| SLV0_SUBADD   | rw     | 16                 | 00010110           | 00000000  |           |
| SLV0_CONFIG   | rw     | 17                 | 0001 0111          | 00000000  |           |
| SLV1_ADD      | rw     | 18                 | 00011000           | 00000000  |           |
| SLV1_SUBADD   | rw     | 19                 | 00011001           | 00000000  |           |
| SLV1_CONFIG   | rw     | 1A                 | 00011010           | 00000000  |           |
| SLV2_ADD      | rw     | 1B                 | 00011011           | 00000000  |           |
| SLV2_SUBADD   | rw     | 1C                 | 00011100           | 00000000  |           |
| SLV2_CONFIG   | rw     | 1D                 | 00011101           | 00000000  |           |

![Image](datasheet/LSM6DSR_artifacts/image_000174_81b1fdb2ba39ec033d9f12ea0ba1fac2ddaf325812aa64320c1a69cb77f98c32.png)

166

Table 334. Register address map - sensor hub registers

|                |      | Register address   | Register address   | Default   | Comment   |
|----------------|------|--------------------|--------------------|-----------|-----------|
| Name           | Type | Hex                | Binary             |           |           |
| SLV3_ADD       | rw   | 1E                 | 00011110           | 00000000  |           |
| SLV3_SUBADD    | rw   | 1F                 | 00011111           | 00000000  |           |
| SLV3_CONFIG    | rw   | 20                 | 00100000           | 00000000  |           |
| DATAWRITE_SLV0 | rw   | 21                 | 00100001           | 00000000  |           |
| STATUS_MASTER  | r    | 22                 | 00100010           | output    |           |

Registers marked as Reserved must not be changed. Writing to those registers may cause permanent damage to the device.

The content of the registers that are loaded at boot should not be changed. They contain the factory calibration values. Their content is automatically restored when the device is powered up.

![Image](datasheet/LSM6DSR_artifacts/image_000175_10f8bafe388b00350753fc96447d0756b350682017034ee364747d0f9d77aa52.png)

## 15 Sensor hub register description

## 15.1 SENSOR\_HUB\_1 (02h)

Sensor hub output register (r)

First byte associated to external sensors. The content of the register is consistent with the SLAVEx\_CONFIG number of read operation configurations (for external sensors from x = 0 to x = 3).

## Table 335. SENSOR\_HUB\_1 register

| Sensor Hub1_7   | Sensor Hub1_6   | Sensor Hub1_5   | Sensor Hub1_4   | Sensor Hub1_3   | Sensor Hub1_2   | Sensor Hub1_1   | Sensor Hub1_0   |
|-----------------|-----------------|-----------------|-----------------|-----------------|-----------------|-----------------|-----------------|

## Table 336. SENSOR\_HUB\_1 register description

| SensorHub1[7:0]   | First byte associated to external sensors   |
|-------------------|---------------------------------------------|

## 15.2 SENSOR\_HUB\_2 (03h)

Sensor hub output register (r)

Second byte associated to external sensors. The content of the register is consistent with the SLAVEx\_CONFIG number of read operation configurations (for external sensors from x = 0 to x = 3).

## Table 337. SENSOR\_HUB\_2 register

| Sensor Hub2_7   | Sensor   | Sensor Hub2_5   | Sensor Hub2_4   | Sensor   | Sensor   | Sensor   | Sensor Hub2_0   |
|-----------------|----------|-----------------|-----------------|----------|----------|----------|-----------------|
|                 | Hub2_6   |                 |                 | Hub2_3   | Hub2_2   | Hub2_1   |                 |

## Table 338. SENSOR\_HUB\_2 register description

| SensorHub2[7:0]   | Second byte associated to external sensors   |
|-------------------|----------------------------------------------|

## 15.3 SENSOR\_HUB\_3 (04h)

Sensor hub output register (r)

Third byte associated to external sensors. The content of the register is consistent with the SLAVEx\_CONFIG number of read operation configurations (for external sensors from x = 0 to x = 3).

## Table 339. SENSOR\_HUB\_3 register

| Sensor Hub3_7   | Sensor Hub3_6   | Sensor Hub3_5   | Sensor Hub3_4   | Sensor Hub3_3   | Sensor Hub3_2   | Sensor Hub3_1   | Sensor Hub3_0   |
|-----------------|-----------------|-----------------|-----------------|-----------------|-----------------|-----------------|-----------------|

## Table 340. SENSOR\_HUB\_3 register description

| SensorHub3[7:0]   | Third byte associated to external sensors   |
|-------------------|---------------------------------------------|

![Image](datasheet/LSM6DSR_artifacts/image_000176_8691f77bbd3f1b3faa3689f65b4be119724affb01aa09999892edd21e48c061b.png)

166

## 15.4 SENSOR\_HUB\_4 (05h)

Sensor hub output register (r)

Fourth byte associated to external sensors. The content of the register is consistent with the SLAVEx\_CONFIG number of read operation configurations (for external sensors from x = 0 to x = 3).

## Table 341. SENSOR\_HUB\_4 register

| Sensor Hub4_7   | Sensor Hub4_6   | Sensor Hub4_5   | Sensor Hub4_4   | Sensor Hub4_3   | Sensor Hub4_2   | Sensor Hub4_1   | Sensor Hub4_0   |
|-----------------|-----------------|-----------------|-----------------|-----------------|-----------------|-----------------|-----------------|

## Table 342. SENSOR\_HUB\_4 register description

| SensorHub4[7:0]   | Fourth byte associated to external sensors   |
|-------------------|----------------------------------------------|

## 15.5 SENSOR\_HUB\_5 (06h)

Sensor hub output register (r)

Fifth byte associated to external sensors. The content of the register is consistent with the SLAVEx\_CONFIG number of read operation configurations (for external sensors from x = 0 to x = 3).

## Table 343. SENSOR\_HUB\_5 register

| Sensor Hub5_7   | Sensor Hub5_6   | Sensor Hub5_5   | Sensor Hub5_4   | Sensor Hub5_3   | Sensor Hub5_2   | Sensor Hub5_1   | Sensor Hub5_0   |
|-----------------|-----------------|-----------------|-----------------|-----------------|-----------------|-----------------|-----------------|

## Table 344. SENSOR\_HUB\_5 register description

| SensorHub5[7:0]   | Fifth byte associated to external sensors   |
|-------------------|---------------------------------------------|

## 15.6 SENSOR\_HUB\_6 (07h)

Sensor hub output register (r)

Sixth byte associated to external sensors. The content of the register is consistent with the SLAVEx\_CONFIG number of read operation configurations (for external sensors from x = 0 to x = 3).

## Table 345. SENSOR\_HUB\_6 register

| Sensor Hub6_7   | Sensor Hub6_6   | Sensor Hub6_5   | Sensor Hub6_4   | Sensor Hub6_3   | Sensor Hub6_2   | Sensor Hub6_1   | Sensor Hub6_0   |
|-----------------|-----------------|-----------------|-----------------|-----------------|-----------------|-----------------|-----------------|

## Table 346. SENSOR\_HUB\_6 register description

| SensorHub6[7:0]   | Sixth byte associated to external sensors   |
|-------------------|---------------------------------------------|

![Image](datasheet/LSM6DSR_artifacts/image_000177_10f8bafe388b00350753fc96447d0756b350682017034ee364747d0f9d77aa52.png)

## 15.7 SENSOR\_HUB\_7 (08h)

Sensor hub output register (r)

Seventh byte associated to external sensors. The content of the register is consistent with the SLAVEx\_CONFIG number of read operation configurations (for external sensors from x = 0 to x = 3).

## Table 347. SENSOR\_HUB\_7 register

| Sensor Hub7_7   | Sensor Hub7_6   | Sensor Hub7_5   | Sensor Hub7_4   | Sensor Hub7_3   | Sensor Hub7_2   | Sensor Hub7_1   | Sensor Hub7_0   |
|-----------------|-----------------|-----------------|-----------------|-----------------|-----------------|-----------------|-----------------|

## Table 348. SENSOR\_HUB\_7 register description

| SensorHub7[7:0]   | Seventh byte associated to external sensors   |
|-------------------|-----------------------------------------------|

## 15.8 SENSOR\_HUB\_8 (09h)

Sensor hub output register (r)

Eighth byte associated to external sensors. The content of the register is consistent with the SLAVEx\_CONFIG number of read operation configurations (for external sensors from x = 0 to x = 3).

## Table 349. SENSOR\_HUB\_8 register

| Sensor Hub8_7   | Sensor Hub8_6   | Sensor Hub8_5   | Sensor Hub8_4   | Sensor Hub8_3   | Sensor Hub8_2   | Sensor Hub8_1   | Sensor Hub8_0   |
|-----------------|-----------------|-----------------|-----------------|-----------------|-----------------|-----------------|-----------------|

## Table 350. SENSOR\_HUB\_8 register description

| SensorHub8[7:0]   | Eighth byte associated to external sensors   |
|-------------------|----------------------------------------------|

## 15.9 SENSOR\_HUB\_9 (0Ah)

Sensor hub output register (r)

Ninth byte associated to external sensors. The content of the register is consistent with the SLAVEx\_CONFIG number of read operation configurations (for external sensors from x = 0 to x = 3).

## Table 351. SENSOR\_HUB\_9 register

| Sensor Hub9_7   | Sensor Hub9_6   | Sensor Hub9_5   | Sensor Hub9_4   | Sensor Hub9_3   | Sensor Hub9_2   | Sensor Hub9_1   | Sensor Hub9_0   |
|-----------------|-----------------|-----------------|-----------------|-----------------|-----------------|-----------------|-----------------|

## Table 352. SENSOR\_HUB\_9 register description

| SensorHub9[7:0]   | Ninth byte associated to external sensors   |
|-------------------|---------------------------------------------|

![Image](datasheet/LSM6DSR_artifacts/image_000178_81b1fdb2ba39ec033d9f12ea0ba1fac2ddaf325812aa64320c1a69cb77f98c32.png)

166

## 15.10 SENSOR\_HUB\_10 (0Bh)

Sensor hub output register (r)

Tenth byte associated to external sensors. The content of the register is consistent with the SLAVEx\_CONFIG number of read operation configurations (for external sensors from x = 0 to x = 3).

## Table 353. SENSOR\_HUB\_10 register

| Sensor Hub10_7   | Sensor Hub10_6   | Sensor Hub10_5   | Sensor Hub10_4   | Sensor Hub10_3   | Sensor Hub10_2   | Sensor Hub10_1   | Sensor Hub10_0   |
|------------------|------------------|------------------|------------------|------------------|------------------|------------------|------------------|

## Table 354. SENSOR\_HUB\_10 register description

| SensorHub10[7:0]   | Tenth byte associated to external sensors   |
|--------------------|---------------------------------------------|

## 15.11 SENSOR\_HUB\_11 (0Ch)

Sensor hub output register (r)

Eleventh byte associated to external sensors. The content of the register is consistent with the SLAVEx\_CONFIG number of read operation configurations (for external sensors from x = 0 to x = 3).

## Table 355. SENSOR\_HUB\_11 register

| Sensor Hub11_7   | Sensor Hub11_6   | Sensor Hub11_5   | Sensor Hub11_4   | Sensor Hub11_3   | Sensor Hub11_2   | Sensor Hub11_1   | Sensor Hub11_0   |
|------------------|------------------|------------------|------------------|------------------|------------------|------------------|------------------|

## Table 356. SENSOR\_HUB\_11 register description

| SensorHub11[7:0]   | Eleventh byte associated to external sensors   |
|--------------------|------------------------------------------------|

## 15.12 SENSOR\_HUB\_12 (0Dh)

Sensor hub output register (r)

Twelfth byte associated to external sensors. The content of the register is consistent with the SLAVEx\_CONFIG number of read operation configurations (for external sensors from x = 0 to x = 3).

Table 357. SENSOR\_HUB\_12 register

| Sensor Hub12_7   | Sensor Hub12_6   | Sensor Hub12_5   | Sensor Hub12_4   | Sensor Hub12_3   | Sensor Hub12_2   | Sensor Hub12_1   | Sensor Hub12_0   |
|------------------|------------------|------------------|------------------|------------------|------------------|------------------|------------------|

## Table 358. SENSOR\_HUB\_12 register description

| SensorHub12[7:0]   | Twelfth byte associated to external sensors   |
|--------------------|-----------------------------------------------|

![Image](datasheet/LSM6DSR_artifacts/image_000179_10f8bafe388b00350753fc96447d0756b350682017034ee364747d0f9d77aa52.png)

## 15.13 SENSOR\_HUB\_13 (0Eh)

Sensor hub output register (r)

Thirteenth byte associated to external sensors. The content of the register is consistent with the SLAVEx\_CONFIG number of read operation configurations (for external sensors from x = 0 to x = 3).

Table 359. SENSOR\_HUB\_13 register

| Sensor Hub13_7   | Sensor Hub13_6   | Sensor Hub13_5   | Sensor Hub13_4   | Sensor Hub13_3   | Sensor Hub13_2   | Sensor Hub13_1   | Sensor Hub13_0   |
|------------------|------------------|------------------|------------------|------------------|------------------|------------------|------------------|

## Table 360. SENSOR\_HUB\_13 register description

| SensorHub13[7:0]   | Thirteenth byte associated to external sensors   |
|--------------------|--------------------------------------------------|

## 15.14 SENSOR\_HUB\_14 (0Fh)

Sensor hub output register (r)

Fourteenth byte associated to external sensors. The content of the register is consistent with the SLAVEx\_CONFIG number of read operation configurations (for external sensors from x = 0 to x = 3).

## Table 361. SENSOR\_HUB\_14 register

| Sensor Hub14_7   | Sensor Hub14_6   | Sensor Hub14_5   | Sensor Hub14_4   | Sensor Hub14_3   | Sensor Hub14_2   | Sensor Hub14_1   | Sensor Hub14_0   |
|------------------|------------------|------------------|------------------|------------------|------------------|------------------|------------------|

## Table 362. SENSOR\_HUB\_14 register description

| SensorHub14[7:0] Fourteenth byte associated to external sensors   |
|-------------------------------------------------------------------|

## 15.15 SENSOR\_HUB\_15 (10h)

Sensor hub output register (r)

Fifteenth byte associated to external sensors. The content of the register is consistent with the SLAVEx\_CONFIG number of read operation configurations (for external sensors from x = 0 to x = 3).

## Table 363. SENSOR\_HUB\_15 register

| Sensor Hub15_7   | Sensor Hub15_6   | Sensor Hub15_5   | Sensor Hub15_4   | Sensor Hub15_3   | Sensor Hub15_2   | Sensor Hub15_1   | Sensor Hub15_0   |
|------------------|------------------|------------------|------------------|------------------|------------------|------------------|------------------|

## Table 364. SENSOR\_HUB\_15 register description

| SensorHub15[7:0] Fifteenth byte associated to external sensors   |
|------------------------------------------------------------------|

![Image](datasheet/LSM6DSR_artifacts/image_000180_820e04c09ff3e2ad1bda2ac9690c2059877db511187c2b811ac2bfec2a00e17f.png)

166

## 15.16 SENSOR\_HUB\_16 (11h)

Sensor hub output register (r)

Sixteenth byte associated to external sensors. The content of the register is consistent with the SLAVEx\_CONFIG number of read operation configurations (for external sensors from x = 0 to x = 3).

Table 365. SENSOR\_HUB\_16 register

| Sensor Hub16_7   | Sensor Hub16_6   | Sensor Hub16_5   | Sensor Hub16_4   | Sensor Hub16_3   | Sensor Hub16_2   | Sensor Hub16_1   | Sensor Hub16_0   |
|------------------|------------------|------------------|------------------|------------------|------------------|------------------|------------------|

## Table 366. SENSOR\_HUB\_16 register description

| SensorHub16[7:0]   | Sixteenth byte associated to external sensors   |
|--------------------|-------------------------------------------------|

## 15.17 SENSOR\_HUB\_17 (12h)

Sensor hub output register (r)

Seventeenth byte associated to external sensors. The content of the register is consistent with the SLAVEx\_CONFIG number of read operation configurations (for external sensors from x = 0 to x = 3).

## Table 367. SENSOR\_HUB\_17 register

| Sensor Hub17_7   | Sensor Hub17_6   | Sensor Hub17_5   | Sensor Hub17_4   | Sensor Hub17_3   | Sensor Hub17_2   | Sensor Hub17_1   | Sensor Hub17_0   |
|------------------|------------------|------------------|------------------|------------------|------------------|------------------|------------------|

## Table 368. SENSOR\_HUB\_17 register description

| SensorHub17[7:0] Seventeenth byte associated to external sensors   |
|--------------------------------------------------------------------|

## 15.18 SENSOR\_HUB\_18 (13h)

Sensor hub output register (r)

Eighteenth byte associated to external sensors. The content of the register is consistent with the SLAVEx\_CONFIG number of read operation configurations (for external sensors from x = 0 to x = 3).

Table 369. SENSOR\_HUB\_17 register

| Sensor Hub18_7   | Sensor Hub18_6   | Sensor Hub18_5   | Sensor Hub18_4   | Sensor Hub18_3   | Sensor Hub18_2   | Sensor Hub18_1   | Sensor Hub18_0   |
|------------------|------------------|------------------|------------------|------------------|------------------|------------------|------------------|

## Table 370. SENSOR\_HUB\_17 register description

| SensorHub18[7:0] Eighteenth byte associated to external sensors   |
|-------------------------------------------------------------------|

![Image](datasheet/LSM6DSR_artifacts/image_000181_0bbc370ceb2600108a2c3bb4257f49ad8049f437b9096ba8ada24e1c1904a3f5.png)

## 15.19 MASTER\_CONFIG (14h)

Master configuration register (r/w)

## Table 371. MASTER\_CONFIG register

| RST_ MASTER_ REGS   | WRITE_ ONCE   | START_ CONFIG   | PASS_ THROUGH _MODE   | SHUB_ PU_EN   | MASTER_ ON   | AUX_ SENS_ ON1   | AUX_ SENS_ ON0   |
|---------------------|---------------|-----------------|-----------------------|---------------|--------------|------------------|------------------|

Table 372. MASTER\_CONFIG register description

| RST_MASTER_  REGS   | Reset Master logic and output registers. Must be set to '1' and then set it to '0'.  Default value: 0                                                                                              |
|---------------------|----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| WRITE_ONCE          | Slave 0 write operation is performed only at the first sensor hub cycle.   Default value: 0 (0: write operation for each sensor hub cycle; 1: write operation only for the first sensor hub cycle) |
| START_CONFIG        | Sensor hub trigger signal selection. Default value: 0 (0: sensor hub trigger signal is the accelerometer/gyro data-ready; 1: sensor hub trigger signal external from INT2 pin)                     |
| PASS_THROUGH_ MODE  | I²C interface pass-through. Default value: 0 (0: pass-through disabled; 1: pass-through enabled, main I²C line is short-circuited with the auxiliary line)                                         |
| SHUB_PU_EN          | Master I²C pull-up enable. Default value: 0 (0: internal pull-up on auxiliary I²C line disabled; 1: internal pull-up on auxiliary I²C line enabled)                                                |
| MASTER_ON           | Sensor hub I 2 C master enable. Default: 0 (0: master I 2 C of sensor hub disabled; 1: master I 2 C of sensor hub enabled)                                                                         |
| AUX_SENS_  ON[1:0]  | Number of external sensors to be read by the sensor hub.  (00: one sensor (default); 01: two sensors; 10: three sensors; 11: four sensors)                                                         |

## 15.20 SLV0\_ADD (15h)

I 2 C slave address of the first external sensor (Sensor 1) register (r/w).

## Table 373. SLV0\_ADD register

| slave0_ add6   | slave0_ add5   | slave0_ add4   | slave0_ add3   | slave0_ add2   | slave0_ add1   | slave0_ add0   | rw_0   |
|----------------|----------------|----------------|----------------|----------------|----------------|----------------|--------|

## Table 374. SLV\_ADD register description

| slave0_add[6:0]   | I 2 C slave address of Sensor1 that can be read by the sensor hub.  Default value: 0000000   |
|-------------------|----------------------------------------------------------------------------------------------|
| rw_0              | Read/write operation on Sensor 1. Default value: 0 (0: write operation; 1: read operation)   |

![Image](datasheet/LSM6DSR_artifacts/image_000182_8691f77bbd3f1b3faa3689f65b4be119724affb01aa09999892edd21e48c061b.png)

166

## 15.21 SLV0\_SUBADD (16h)

Address of register on the first external sensor (Sensor 1) register (r/w).

## Table 375. SLV0\_SUBADD register

| slave0_ reg7   | slave0_ reg6   | slave0_ reg5   | slave0_ reg4   | slave0_ reg3   | slave0_ reg2   | slave0_ reg1   | slave0_ reg0   |
|----------------|----------------|----------------|----------------|----------------|----------------|----------------|----------------|

## Table 376. SLV0\_SUBADD register description

| slave0_reg[7:0]   | Address of register on Sensor1 that has to be read/written according to the rw_0  bit value in  SLV0_ADD (15h) . Default value: 00000000   |
|-------------------|--------------------------------------------------------------------------------------------------------------------------------------------|

## 15.22 SLAVE0\_CONFIG (17h)

First external sensor (Sensor1) configuration and sensor hub settings register (r/w).

## Table 377. SLAVE0\_CONFIG register

| SHUB_ ODR_1   | SHUB_ ODR_0   | 0 (1)   | 0 (1)   | BATCH_ EXT_SENS_ 0_EN   | Slave0_ numop2   | Slave0_ numop1   | Slave0_ numop0   |
|---------------|---------------|---------|---------|-------------------------|------------------|------------------|------------------|

1. This bit must be set to '0' for the correct operation of the device.

## Table 378. SLAVE0\_CONFIG register description

| SHUB_ODR_[1:0]      | Rate at which the master communicates. Default value: 00 (00: 104 Hz (or at the maximum ODR between the accelerometer  and gyro if it is less than 104 Hz); 01: 52 Hz (or at the maximum ODR between the accelerometer and  gyro if it is less than 52 Hz);   10: 26 Hz (or at the maximum ODR between the accelerometer and  gyro if it is less than 26 Hz);   11: 12.5 Hz (or at the maximum ODR between the accelerometer and  gyro if it is less than 12.5 Hz)   |
|---------------------|----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| BATCH_EXT_SENS_0_EN | Enable FIFO batching data of first slave. Default value: 0                                                                                                                                                                                                                                                                                                                                                                                                           |
| Slave0_numop[2:0]   | Number of read operations on Sensor 1. Default value: 000                                                                                                                                                                                                                                                                                                                                                                                                            |

![Image](datasheet/LSM6DSR_artifacts/image_000183_10f8bafe388b00350753fc96447d0756b350682017034ee364747d0f9d77aa52.png)

## 15.23 SLV1\_ADD (18h)

I 2 C slave address of the second external sensor (Sensor 2) register (r/w).

## Table 379. SLV1\_ADD register

| Slave1_ add6   | Slave1_ add5   | Slave1_ add4   | Slave1_ add3   | Slave1_ add2   | Slave1_ add1   | Slave1_ add0   | r_1   |
|----------------|----------------|----------------|----------------|----------------|----------------|----------------|-------|

## Table 380. SLV1\_ADD register description

| Slave1_add[6:0]   | I 2 C slave address of Sensor 2 that can be read by the sensor hub.  Default value: 0000000                 |
|-------------------|-------------------------------------------------------------------------------------------------------------|
| r_1               | Read operation on Sensor 2 enable. Default value: 0 (0: read operation disabled; 1: read operation enabled) |

## 15.24 SLV1\_SUBADD (19h)

Address of register on the second external sensor (Sensor 2) register (r/w).

## Table 381. SLV1\_SUBADD register

| Slave1_ reg7   | Slave1_ reg6   | Slave1_ reg5   | Slave1_ reg4   | Slave1_ reg3   | Slave1_ reg2   | Slave1_ reg1   | Slave1_ reg0   |
|----------------|----------------|----------------|----------------|----------------|----------------|----------------|----------------|

## Table 382. SLV1\_SUBADD register description

| Slave1_reg[7:0]   | Address of register on Sensor 2 that has to be read/written according to the r_1  bit value in  SLV1_ADD (18h) .   |
|-------------------|--------------------------------------------------------------------------------------------------------------------|

## 15.25 SLAVE1\_CONFIG (1Ah)

Second external sensor (Sensor 2) configuration register (r/w).

## Table 383. SLAVE1\_CONFIG register

| 0 (1)   | 0 (1)   | 0 (1)   | 0 (1)   | BATCH_EXT _SENS_1 _EN   | Slave1_ numop2   | Slave1_ numop1   | Slave1_ numop0   |
|---------|---------|---------|---------|-------------------------|------------------|------------------|------------------|

1. This bit must be set to '0' for the correct operation of the device.

## Table 384. SLAVE1\_CONFIG register description

| BATCH_EXT_SENS_1_EN   | Enable FIFO batching data of second slave. Default value: 0   |
|-----------------------|---------------------------------------------------------------|
| Slave1_numop[2:0]     | Number of read operations on Sensor 2. Default value: 000     |

![Image](datasheet/LSM6DSR_artifacts/image_000184_8691f77bbd3f1b3faa3689f65b4be119724affb01aa09999892edd21e48c061b.png)

166

## 15.26 SLV2\_ADD (1Bh)

I 2 C slave address of the third external sensor (Sensor 3) register (r/w).

## Table 385. SLV2\_ADD register

| Slave2_ add6   | Slave2_ add5   | Slave2_ add4   | Slave2_ add3   | Slave2_ add2   | Slave2_ add1   | Slave2_ add0   | r_2   |
|----------------|----------------|----------------|----------------|----------------|----------------|----------------|-------|

## Table 386. SLV2\_ADD register description

| Slave2_add[6:0]   | I 2 C slave address of Sensor 3 that can be read by the sensor hub.                                         |
|-------------------|-------------------------------------------------------------------------------------------------------------|
| r_2               | Read operation on Sensor 3 enable. Default value: 0 (0: read operation disabled; 1: read operation enabled) |

## 15.27 SLV2\_SUBADD (1Ch)

Address of register on the third external sensor (Sensor 3) register (r/w).

## Table 387. SLV2\_SUBADD register

| Slave2_ reg7   | Slave2_ reg6   | Slave2_ reg5   | Slave2_ reg4   | Slave2_ reg3   | Slave2_ reg2   | Slave2_ reg1   | Slave2_ reg0   |
|----------------|----------------|----------------|----------------|----------------|----------------|----------------|----------------|

## Table 388. SLV2\_SUBADD register description

| Slave2_reg[7:0]   | Address of register on Sensor 3 that has to be read/written according to the r_2  bit value in  SLV2_ADD (1Bh) .   |
|-------------------|--------------------------------------------------------------------------------------------------------------------|

## 15.28 SLAVE2\_CONFIG (1Dh)

Third external sensor (Sensor 3) configuration register (r/w).

## Table 389. SLAVE2\_CONFIG register

| 0 (1)   | 0 (1)   | 0 (1)   | 0 (1)   | BATCH_ EXT_SENS_ 2_EN   | Slave2_ numop2   | Slave2_ numop1   | Slave2_ numop0   |
|---------|---------|---------|---------|-------------------------|------------------|------------------|------------------|

1. This bit must be set to '0' for the correct operation of the device.

## Table 390. SLAVE2\_CONFIG register description

| BATCH_EXT_SENS_2_EN   | Enable FIFO batching data of third slave. Default value: 0   |
|-----------------------|--------------------------------------------------------------|
| Slave2_numop[2:0]     | Number of read operations on Sensor 3. Default value: 000    |

![Image](datasheet/LSM6DSR_artifacts/image_000185_10f8bafe388b00350753fc96447d0756b350682017034ee364747d0f9d77aa52.png)

## 15.29 SLV3\_ADD (1Eh)

I 2 C slave address of the fourth external sensor (Sensor 4) register (r/w).

## Table 391. SLV3\_ADD register

| Slave3_ add6   | Slave3_ add5   | Slave3_ add4   | Slave3_ add3   | Slave3_ add2   | Slave3_ add1   | Slave3_ add0   | r_3   |
|----------------|----------------|----------------|----------------|----------------|----------------|----------------|-------|

## Table 392. SLV3\_ADD register description

| Slave3_add[6:0]   | I 2 C slave address of Sensor 4 that can be read by the sensor hub.                                         |
|-------------------|-------------------------------------------------------------------------------------------------------------|
| r_3               | Read operation on Sensor 4 enable. Default value: 0 (0: read operation disabled; 1: read operation enabled) |

## 15.30 SLV3\_SUBADD (1Fh)

Address of register on the fourth external sensor (Sensor 4) register (r/w).

## Table 393. SLV3\_SUBADD register

| Slave3_ reg7   | Slave3_ reg6   | Slave3_ reg5   | Slave3_ reg4   | Slave3_ reg3   | Slave3_ reg2   | Slave3_ reg1   | Slave3_ reg0   |
|----------------|----------------|----------------|----------------|----------------|----------------|----------------|----------------|

## Table 394. SLV3\_SUBADD register description

Slave3\_reg[7:0] Address of register on Sensor 4 that has to be read according to the r\_3 bit value in SLV3\_ADD (1Eh) .

## 15.31 SLAVE3\_CONFIG (20h)

Fourth external sensor (Sensor 4) configuration register (r/w).

## Table 395. SLAVE3\_CONFIG register

| 0 (1)   | 0 (1)   | 0 (1)   | 0 (1)   | BATCH_ EXT_SENS _3_EN   | Slave3_ numop2   | Slave3_ numop1   | Slave3_ numop0   |
|---------|---------|---------|---------|-------------------------|------------------|------------------|------------------|

1. This bit must be set to '0' for the correct operation of the device.

## Table 396. SLAVE3\_CONFIG register description

| BATCH_EXT_SENS_3_EN   | Enable FIFO batching data of fourth slave. Default value: 0   |
|-----------------------|---------------------------------------------------------------|
| Slave3_numop[2:0]     | Number of read operations on Sensor 4. Default value: 000     |

![Image](datasheet/LSM6DSR_artifacts/image_000186_8691f77bbd3f1b3faa3689f65b4be119724affb01aa09999892edd21e48c061b.png)

166

## 15.32 DATAWRITE\_SLV0 (21h)

Data to be written into the slave device register (r/w).

## Table 397. DATAWRITE\_SLV0 register

| Slave0_ dataw7   | Slave0_ dataw6   | Slave0_ dataw5   | Slave0_ dataw4   | Slave0_ dataw3   | Slave0_ dataw2   | Slave0_ dataw1   | Slave0_ dataw0   |
|------------------|------------------|------------------|------------------|------------------|------------------|------------------|------------------|

## Table 398. DATAWRITE\_SLV0 register description

| Slave0_dataw[7:0]   | Data to be written into the slave 0 device according to the rw_0 bit in register  SLV0_ADD (15h) . Default value: 00000000   |
|---------------------|------------------------------------------------------------------------------------------------------------------------------|

## 15.33 STATUS\_MASTER (22h)

Sensor hub source register (r).

## Table 399. STATUS\_MASTER register

| WR_ ONCE_ DONE   | SLAVE3_ NACK   | SLAVE2_ NACK   | SLAVE1_ NACK   | SLAVE0_ NACK   | 0   | 0   | SENS_HUB_ ENDOP   |
|------------------|----------------|----------------|----------------|----------------|-----|-----|-------------------|

## Table 400. STATUS\_MASTER register description

| WR_ONCE_DONE   | When the bit WRITE_ONCE in  MASTER_CONFIG (14h)  is configured as 1,  this bit is set to 1 when the write operation on slave 0 has been performed  and completed. Default value: 0   |
|----------------|--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| SLAVE3_NACK    | This bit is set to 1 if Not acknowledge occurs on slave 3 communication.  Default value: 0                                                                                           |
| SLAVE2_NACK    | This bit is set to 1 if Not acknowledge occurs on slave 2 communication.  Default value: 0                                                                                           |
| SLAVE1_NACK    | This bit is set to 1 if Not acknowledge occurs on slave 1 communication.  Default value: 0                                                                                           |
| SLAVE0_NACK    | This bit is set to 1 if Not acknowledge occurs on slave 0 communication.  Default value: 0                                                                                           |
| SENS_HUB_ENDOP | Sensor hub communication status. Default value: 0 (0: sensor hub communication not concluded;   1: sensor hub communication concluded)                                               |

![Image](datasheet/LSM6DSR_artifacts/image_000187_10f8bafe388b00350753fc96447d0756b350682017034ee364747d0f9d77aa52.png)

## 16 Soldering information

The LGA package is compliant with the ECOPACK, RoHS and "Green" standard. It is qualified for soldering heat resistance according to JEDEC J-STD-020.

Land pattern and soldering recommendations are available at www.st.com/mems.

![Image](datasheet/LSM6DSR_artifacts/image_000188_81b1fdb2ba39ec033d9f12ea0ba1fac2ddaf325812aa64320c1a69cb77f98c32.png)

166

## 17 Package information

In order to meet environmental requirements, ST offers these devices in different grades of ECOPACK packages, depending on their level of environmental  compliance.  ECOPACK specifications, grade definitions and product status are available at: www.st.com. ECOPACK is an ST trademark.

## 17.1 LGA-14L package information

| ,7(0                                                                      | ',0(16,21GLYPH<c=3,font=/KFCAFB+Arial-BoldMT>>PP@                                                                                                                  | 72/(5$1&(GLYPH<c=3,font=/KFCAFB+Arial-BoldMT>>PP@                                                                                   |
|---------------------------------------------------------------------------|--------------------------------------------------------------------------------------------------------------------------------------------------------------------|-------------------------------------------------------------------------------------------------------------------------------------|
| /HQJWKGLYPH<c=3,font=/KFBFJF+ArialMT>>/ @ GLYPH<c=3,font=/KFBFJF+ArialMT> | GLYPH<c=21,font=/KFBFJF+ArialMT> GLYPH<c=17,font=/KFBFJF+ArialMT>GLYPH<c=24,font=/KFBFJF+ArialMT> GLYPH<c=19,font=/KFBFJF+ArialMT> GLYPH<c=3,font=/KFBFJF+ArialMT> | GLYPH<c=3,font=/KFBFJF+ArialMT> GLYPH<c=19,font=/KFBFJF+ArialMT> GLYPH<c=17,font=/KFBFJF+ArialMT> GLYPH<c=20,font=/KFBFJF+ArialMT> |
| @ GLYPH<c=3,font=/KFBFJF+ArialMT> : LGWKGLYPH<c=3,font=/KFBFJF+ArialMT>>: | GLYPH<c=22,font=/KFBFJF+ArialMT> GLYPH<c=17,font=/KFBFJF+ArialMT>GLYPH<c=19,font=/KFBFJF+ArialMT> GLYPH<c=19,font=/KFBFJF+ArialMT> GLYPH<c=3,font=/KFBFJF+ArialMT> | GLYPH<c=3,font=/KFBFJF+ArialMT> GLYPH<c=19,font=/KFBFJF+ArialMT> GLYPH<c=17,font=/KFBFJF+ArialMT> GLYPH<c=20,font=/KFBFJF+ArialMT> |
| +HLJKWGLYPH<c=3,font=/KFBFJF+ArialMT>>+ @ GLYPH<c=3,font=/KFBFJF+ArialMT> | GLYPH<c=19,font=/KFBFJF+ArialMT> GLYPH<c=17,font=/KFBFJF+ArialMT>GLYPH<c=27,font=/KFBFJF+ArialMT> GLYPH<c=25,font=/KFBFJF+ArialMT> GLYPH<c=3,font=/KFBFJF+ArialMT> | GLYPH<c=3,font=/KFBFJF+ArialMT> 0$;                                                                                                 |

Figure 26. LGA-14L 2.5x3x0.86 mm package outline and mechanical data

![Image](datasheet/LSM6DSR_artifacts/image_000189_0b029cc84decb05d164ba4d8b08f50fedc2aab7fc78c5dc24d10503afb1a5801.png)

![Image](datasheet/LSM6DSR_artifacts/image_000190_10f8bafe388b00350753fc96447d0756b350682017034ee364747d0f9d77aa52.png)

## 17.2 LGA-14 packing information

Figure 27. Carrier tape information for LGA-14 package

![Image](datasheet/LSM6DSR_artifacts/image_000191_5b797a5b80af285db56c138bef6aee5ceb373a052417795a534ebc852f5683bc.png)

Figure 28. LGA-14 package orientation in carrier tape

![Image](datasheet/LSM6DSR_artifacts/image_000192_040c458fcfa47ac1c70db5481356ff6482331e27397771cc08eeda45b69b7d5e.png)

![Image](datasheet/LSM6DSR_artifacts/image_000193_8691f77bbd3f1b3faa3689f65b4be119724affb01aa09999892edd21e48c061b.png)

166

Figure 29. Reel information for carrier tape of LGA-14 package

![Image](datasheet/LSM6DSR_artifacts/image_000194_c199deefd2a6bae7bc558fd75bd33ae827b0341405c15aaff37ed7f0e9db22eb.png)

Table 401. Reel dimensions for carrier tape of LGA-14 package

| Reel dimensions (mm)   | Reel dimensions (mm)   |
|------------------------|------------------------|
| A (max)                | 330                    |
| B (min)                | 1.5                    |
| C                      | 13 ±0.25               |
| D (min)                | 20.2                   |
| N (min)                | 60                     |
| G                      | 12.4 +2/-0             |
| T (max)                | 18.4                   |

![Image](datasheet/LSM6DSR_artifacts/image_000195_10f8bafe388b00350753fc96447d0756b350682017034ee364747d0f9d77aa52.png)

## 18 Revision history

Table 402. Document revision history

| Date        |   Revision | Changes         |
|-------------|------------|-----------------|
| 25-Mar-2019 |          1 | Initial release |

![Image](datasheet/LSM6DSR_artifacts/image_000196_8691f77bbd3f1b3faa3689f65b4be119724affb01aa09999892edd21e48c061b.png)

166

## IMPORTANT NOTICE - PLEASE READ CAREFULLY

STMicroelectronics NV and its subsidiaries ('ST') reserve the right to make changes, corrections, enhancements, modifications, and improvements to ST products and/or to this document at any time without notice. Purchasers should obtain the latest relevant information on ST products before placing orders. ST products are sold pursuant to ST's terms and conditions of sale in place at the time of order acknowledgement.

Purchasers are solely responsible for the choice, selection, and use of ST products and ST assumes no liability for application assistance or the design of Purchasers' products.

No license, express or implied, to any intellectual property right is granted by ST herein.

Resale of ST products with provisions different from the information set forth herein shall void any warranty granted by ST for such product.

ST and the ST logo are trademarks of ST. For additional information about ST trademarks, please refer to www.st.com/trademarks . All other product or service names are the property of their respective owners.

Information in this document supersedes and replaces information previously supplied in any prior versions of this document.

© 2019 STMicroelectronics - All rights reserved

![Image](datasheet/LSM6DSR_artifacts/image_000197_0bbc370ceb2600108a2c3bb4257f49ad8049f437b9096ba8ada24e1c1904a3f5.png)