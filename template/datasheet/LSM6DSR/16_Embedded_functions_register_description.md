## 11 Embedded functions register description

## 11.1 PAGE\_SEL (02h)

Enable advanced features dedicated page (r/w)

## Table 183. PAGE\_SEL register

| PAGE_SEL3   | PAGE_SEL2   | PAGE_SEL1   | PAGE_SEL0   | 0 (1)   | 0 (1)   | 0 (1)   | 1 (2)   |
|-------------|-------------|-------------|-------------|---------|---------|---------|---------|

1. This bit must be set to '0' for the correct operation of the device.
2. This bit must be set to '1' for the correct operation of the device.

## Table 184. PAGE\_SEL register description

| PAGE_SEL[3:0]   | Select the advanced features dedicated page  Default value: 0000   |
|-----------------|--------------------------------------------------------------------|

## 11.2 ADV\_PEDO (03h)

Enable/disable pedometer advanced features register (r/w)

## Table 185. ADV\_PEDO register

| 0 (1)   | 0 (1)   | 0 (1)   | 0 (1)   | 0 (1)   | 0 (1)   | PEDO_ FPR_ADF _DIS   | 0 (1)   |
|---------|---------|---------|---------|---------|---------|----------------------|---------|

1. This bit must be set to '0' for the correct operation of the device.

## Table 186. ADV\_PEDO description

| PEDO_FPR_ADF_DIS   | Disable pedometer false-positive rejection block and advanced detection  feature block. Default value: 1 (0: Pedometer false-positive rejection block and advanced detection  feature block enabled; 1: Pedometer false-positive rejection block and advanced detection  feature block disabled)   |
|--------------------|----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|

![Image](datasheet/LSM6DSR_artifacts/image_000139_10f8bafe388b00350753fc96447d0756b350682017034ee364747d0f9d77aa52.png)

## 11.3 EMB\_FUNC\_EN\_A (04h)

Embedded functions enable register (r/w)

## Table 187. EMB\_FUNC\_EN\_A register

| 0 (1)   | 0 (1)   | SIGN_ MOTION_ EN   | TILT_EN   | PEDO_EN   | 0 (1)   | 0 (1)   | 0 (1)   |
|---------|---------|--------------------|-----------|-----------|---------|---------|---------|

1. This bit must be set to '0' for the correct operation of the device.

## Table 188. EMB\_FUNC\_EN\_A register description

| SIGN_MOTION_EN   | Enable significant motion detection function. Default value: 0 (0: significant motion detection function disabled; 1: significant motion detection function enabled)   |
|------------------|------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| TILT_EN          | Enable tilt calculation. Default value: 0 (0: tilt algorithm disabled; 1: tilt algorithm enabled)                                                                      |
| PEDO_EN          | Enable pedometer algorithm. Default value: 0 (0: pedometer algorithm disabled; 1: pedometer algorithm enabled)                                                         |

## 11.4 EMB\_FUNC\_EN\_B (05h)

Embedded functions enable register (r/w)

## Table 189. EMB\_FUNC\_EN\_B register

| 0 (1)   | 0 (1)   | 0 (1)   | PEDO_ ADV_EN   | FIFO_CO MPR_EN   | 0 (1)   | 0 (1)   | FSM_EN   |
|---------|---------|---------|----------------|------------------|---------|---------|----------|

1. This bit must be set to '0' for the correct operation of the device.

## Table 190. EMB\_FUNC\_EN\_B register description

| PEDO_ADV_EN       | Enable pedometer false-positive rejection block and advanced detection  feature block. Default value: 0 (0: Pedometer advanced features block disabled; 1: Pedometer advanced features block enabled)   |
|-------------------|---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| FIFO_COMPR_EN (1) | Enable FIFO compression feature. Default value: 0 (0: FIFO compression feature disabled; 1: FIFO compression feature enabled)                                                                           |
| FSM_EN            | Enable Finite State Machine (FSM) feature. Default value: 0 (0: FSM feature disabled; 1: FSM feature enabled)                                                                                           |

1. This bit is effective if the FIFO\_COMPR\_RT\_EN bit of FIFO\_CTRL2 (08h) is set to 1.

![Image](datasheet/LSM6DSR_artifacts/image_000140_8691f77bbd3f1b3faa3689f65b4be119724affb01aa09999892edd21e48c061b.png)

166

## 11.5 PAGE\_ADDRESS (08h)

Page address register (r/w)

## Table 191. PAGE\_ADDRESS register

| PAGE_ ADDR7   | PAGE_ ADDR6   | PAGE_ ADDR5   | PAGE_ ADDR4   | PAGE_ ADDR3   | PAGE_ ADDR2   | PAGE_ ADDR1   | PAGE_ ADDR0   |
|---------------|---------------|---------------|---------------|---------------|---------------|---------------|---------------|

## Table 192. PAGE\_ADDRESS register description

| PAGE_ADDR[7:0]   | After setting the bit PAGE_WRITE / PAGE_READ in register  PAGE_RW (17h) ,  this register is used to set the address of the register to be written/read in the  advanced features page selected through the bits PAGE_SEL[3:0] in register  PAGE_SEL (02h) .   |
|------------------|---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|

## 11.6 PAGE\_VALUE (09h)

Page value register (r/w)

## Table 193. PAGE\_VALUE register

| PAGE_ VALUE7   | PAGE_ VALUE6   | PAGE_ VALUE5   | PAGE_ VALUE4   | PAGE_ VALUE3   | PAGE_ VALUE2   | PAGE_ VALUE1   | PAGE_ VALUE0   |
|----------------|----------------|----------------|----------------|----------------|----------------|----------------|----------------|

## Table 194. PAGE\_VALUE register description

| PAGE_VALUE[7:0]   | These bits are used to write (if the bit PAGE_WRITE = 1 in register  PAGE_RW  (17h) ) or read (if the bit PAGE_READ = 1 in register  PAGE_RW (17h) ) the data  at the address PAGE_ADDR[7:0] of the selected advanced features page.   |
|-------------------|----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|

## 11.7 EMB\_FUNC\_INT1 (0Ah)

INT1 pin control register (r/w)

Each bit in this register enables a signal to be carried through INT1. The pin's output will supply the OR combination of the selected signals.

## Table 195. EMB\_FUNC\_INT1 register

| INT1_ FSM_ LC   | 0 (1)   | INT1_SIG _MOT   | INT1_TILT   | INT1_ STEP_ DETECTOR   | 0 (1)   | 0 (1)   | 0 (1)   |
|-----------------|---------|-----------------|-------------|------------------------|---------|---------|---------|

1. This bit must be set to '0' for the correct operation of the device.

## Table 196. EMB\_FUNC\_INT1 register description

| INT1_FSM_LC (1)          | Routing of FSM long counter timeout interrupt event on INT1. Default value: 0  (0: routing on INT1 disabled; 1: routing on INT1 enabled)   |
|--------------------------|--------------------------------------------------------------------------------------------------------------------------------------------|
| INT1_SIG_MOT (1)         | Routing of significant motion event on INT1. Default value: 0 (0: routing on INT1 disabled; 1: routing on INT1 enabled)                    |
| INT1_TILT (1)            | Routing of tilt event on INT1. Default value: 0 (0: routing on INT1 disabled; 1: routing on INT1 enabled)                                  |
| INT1_STEP_  DETECTOR (1) | Routing of pedometer step recognition event on INT1. Default value: 0 (0: routing on INT1 disabled; 1: routing on INT1 enabled)            |

1. This bit is effective if the INT1\_EMB\_FUNC bit of MD1\_CFG (5Eh) is set to 1.

![Image](datasheet/LSM6DSR_artifacts/image_000141_d32b609c209c34fdc9d75dfc4cc936a250869397faa55e191bc0a224255a3721.png)

## 11.8 FSM\_INT1\_A (0Bh)

INT1 pin control register (r/w).

Each bit in this register enables a signal to be carried through INT1. The pin's output will supply the OR combination of the selected signals.

## Table 197. FSM\_INT1\_A register

| INT1_ FSM8   | INT1_ FSM7   | INT1_ FSM6   | INT1_ FSM5   | INT1_ FSM4   | INT1_ FSM3   | INT1_ FSM2   | INT1_ FSM1   |
|--------------|--------------|--------------|--------------|--------------|--------------|--------------|--------------|

## Table 198. FSM\_INT1\_A register description

| INT1_FSM8 (1)   | Routing of FSM8 interrupt event on INT1. Default value: 0   (0: routing on INT1 disabled; 1: routing on INT1 enabled)   |
|-----------------|-------------------------------------------------------------------------------------------------------------------------|
| INT1_FSM7 (1)   | Routing of FSM7 interrupt event on INT1. Default value: 0   (0: routing on INT1 disabled; 1: routing on INT1 enabled)   |
| INT1_FSM6 (1)   | Routing of FSM6 interrupt event on INT1. Default value: 0   (0: routing on INT1 disabled; 1: routing on INT1 enabled)   |
| INT1_FSM5 (1)   | Routing of FSM5 interrupt event on INT1. Default value: 0   (0: routing on INT1 disabled; 1: routing on INT1 enabled)   |
| INT1_FSM4 (1)   | Routing of FSM4 interrupt event on INT1. Default value: 0   (0: routing on INT1 disabled; 1: routing on INT1 enabled)   |
| INT1_FSM3 (1)   | Routing of FSM3 interrupt event on INT1. Default value: 0   (0: routing on INT1 disabled; 1: routing on INT1 enabled)   |
| INT1_FSM2 (1)   | Routing of FSM2 interrupt event on INT1. Default value: 0   (0: routing on INT1 disabled; 1: routing on INT1 enabled)   |
| INT1_FSM1 (1)   | Routing of FSM1 interrupt event on INT1. Default value: 0   (0: routing on INT1 disabled; 1: routing on INT1 enabled)   |

1. This bit is effective if the INT1\_EMB\_FUNC bit of MD1\_CFG (5Eh) is set to 1.

![Image](datasheet/LSM6DSR_artifacts/image_000142_8691f77bbd3f1b3faa3689f65b4be119724affb01aa09999892edd21e48c061b.png)

166

## 11.9 FSM\_INT1\_B (0Ch)

INT1 pin control register (r/w).

Each bit in this register enables a signal to be carried through INT1. The pin's output will supply the OR combination of the selected signals.

## Table 199. FSM\_INT1\_B register

| INT1_ FSM16   | INT1_ FSM15   | INT1_ FSM14   | INT1_ FSM13   | INT1_ FSM12   | INT1_ FSM11   | INT1_ FSM10   | INT1_ FSM9   |
|---------------|---------------|---------------|---------------|---------------|---------------|---------------|--------------|

## Table 200. FSM\_INT1\_B register description

| INT1_FSM16 (1)   | Routing of FSM16 interrupt event on INT1. Default value: 0   (0: routing on INT1 disabled; 1: routing on INT1 enabled)   |
|------------------|--------------------------------------------------------------------------------------------------------------------------|
| INT1_FSM15 (1)   | Routing of FSM15 interrupt event on INT1. Default value: 0   (0: routing on INT1 disabled; 1: routing on INT1 enabled)   |
| INT1_FSM14 (1)   | Routing of FSM14 interrupt event on INT1. Default value: 0   (0: routing on INT1 disabled; 1: routing on INT1 enabled)   |
| INT1_FSM13 (1)   | Routing of FSM13 interrupt event on INT1. Default value: 0   (0: routing on INT1 disabled; 1: routing on INT1 enabled)   |
| INT1_FSM12 (1)   | Routing of FSM12 interrupt event on INT1. Default value: 0   (0: routing on INT1 disabled; 1: routing on INT1 enabled)   |
| INT1_FSM11 (1)   | Routing of FSM11 interrupt event on INT1. Default value: 0   (0: routing on INT1 disabled; 1: routing on INT1 enabled)   |
| INT1_FSM10 (1)   | Routing of FSM10 interrupt event on INT1. Default value: 0   (0: routing on INT1 disabled; 1: routing on INT1 enabled)   |
| INT1_FSM9 (1)    | Routing of FSM9 interrupt event on INT1. Default value: 0   (0: routing on INT1 disabled; 1: routing on INT1 enabled)    |

1. This bit is effective if the INT1\_EMB\_FUNC bit of MD1\_CFG (5Eh) is set to 1.

![Image](datasheet/LSM6DSR_artifacts/image_000143_10f8bafe388b00350753fc96447d0756b350682017034ee364747d0f9d77aa52.png)

## 11.10 EMB\_FUNC\_INT2 (0Eh)

INT2 pin control register (r/w).

Each bit in this register enables a signal to be carried through INT2. The pin's output will supply the OR combination of the selected signals.

Table 201. EMB\_FUNC\_INT2 register

| INT2_ FSM_LC   | 0 (1)   | INT2_SIG _MOT   | INT2_TILT   | INT2_ STEP_ DETECTOR   | 0 (1)   | 0 (1)   | 0 (1)   |
|----------------|---------|-----------------|-------------|------------------------|---------|---------|---------|

1. This bit must be set to '0' for the correct operation of the device.

Table 202. EMB\_FUNC\_INT2 register description

| INT2_FSM_LC (1)          | Routing of FSM long counter timeout interrupt event on INT2. Default value: 0  (0: routing on INT2 disabled; 1: routing on INT2 enabled)   |
|--------------------------|--------------------------------------------------------------------------------------------------------------------------------------------|
| INT2_SIG_MOT (1)         | Routing of significant motion event on INT2. Default value: 0 (0: routing on INT2 disabled; 1: routing on INT2 enabled)                    |
| INT2_TILT (1)            | Routing of tilt event on INT2. Default value: 0 (0: routing on INT2 disabled; 1: routing on INT2 enabled)                                  |
| INT2_STEP_  DETECTOR (1) | Routing of pedometer step recognition event on INT2. Default value: 0 (0: routing on INT2 disabled; 1: routing on INT2 enabled)            |

1. This bit is effective if the INT2\_EMB\_FUNC bit of MD2\_CFG (5Fh) is set to 1.

![Image](datasheet/LSM6DSR_artifacts/image_000144_8691f77bbd3f1b3faa3689f65b4be119724affb01aa09999892edd21e48c061b.png)

166

## 11.11 FSM\_INT2\_A (0Fh)

INT2 pin control register (r/w).

Each bit in this register enables a signal to be carried through INT2. The pin's output will supply the OR combination of the selected signals.

## Table 203. FSM\_INT2\_A register

| INT2_ FSM8   | INT2_ FSM7   | INT2_ FSM6   | INT2_ FSM5   | INT2_ FSM4   | INT2_ FSM3   | INT2_ FSM2   | INT2_ FSM1   |
|--------------|--------------|--------------|--------------|--------------|--------------|--------------|--------------|

## Table 204. FSM\_INT2\_A register description

| INT2_FSM8 (1)   | Routing of FSM8 interrupt event on INT2. Default value: 0   (0: routing on INT2 disabled; 1: routing on INT2 enabled)   |
|-----------------|-------------------------------------------------------------------------------------------------------------------------|
| INT2_FSM7 (1)   | Routing of FSM7 interrupt event on INT2. Default value: 0   (0: routing on INT2 disabled; 1: routing on INT2 enabled)   |
| INT2_FSM6 (1)   | Routing of FSM6 interrupt event on INT2. Default value: 0   (0: routing on INT2 disabled; 1: routing on INT2 enabled)   |
| INT2_FSM5 (1)   | Routing of FSM5 interrupt event on INT2. Default value: 0   (0: routing on INT2 disabled; 1: routing on INT2 enabled)   |
| INT2_FSM4 (1)   | Routing of FSM4 interrupt event on INT2. Default value: 0   (0: routing on INT2 disabled; 1: routing on INT2 enabled)   |
| INT2_FSM3 (1)   | Routing of FSM3 interrupt event on INT2. Default value: 0   (0: routing on INT2 disabled; 1: routing on INT2 enabled)   |
| INT2_FSM2 (1)   | Routing of FSM2 interrupt event on INT2. Default value: 0   (0: routing on INT2 disabled; 1: routing on INT2 enabled)   |
| INT2_FSM1 (1)   | Routing of FSM1 interrupt event on INT2. Default value: 0   (0: routing on INT2 disabled; 1: routing on INT2 enabled)   |

1. This bit is effective if the INT2\_EMB\_FUNC bit of MD2\_CFG (5Fh) is set to 1.

![Image](datasheet/LSM6DSR_artifacts/image_000145_10f8bafe388b00350753fc96447d0756b350682017034ee364747d0f9d77aa52.png)

## 11.12 FSM\_INT2\_B (10h)

INT2 pin control register (r/w).

Each bit in this register enables a signal to be carried through INT2. The pin's output will supply the OR combination of the selected signals.

## Table 205. FSM\_INT2\_B register

| INT2_ FSM16   | INT2_ FSM15   | INT2_ FSM14   | INT2_ FSM13   | INT2_ FSM12   | INT2_ FSM11   | INT2_ FSM10   | INT2_ FSM9   |
|---------------|---------------|---------------|---------------|---------------|---------------|---------------|--------------|

## Table 206. FSM\_INT2\_B register description

| INT2_FSM16 (1)   | Routing of FSM16 interrupt event on INT2. Default value: 0   (0: routing on INT2 disabled; 1: routing on INT2 enabled)   |
|------------------|--------------------------------------------------------------------------------------------------------------------------|
| INT2_FSM15 (1)   | Routing of FSM15 interrupt event on INT2. Default value: 0   (0: routing on INT2 disabled; 1: routing on INT2 enabled)   |
| INT2_FSM14 (1)   | Routing of FSM14 interrupt event on INT2. Default value: 0   (0: routing on INT2 disabled; 1: routing on INT2 enabled)   |
| INT2_FSM13 (1)   | Routing of FSM13 interrupt event on INT2. Default value: 0   (0: routing on INT2 disabled; 1: routing on INT2 enabled)   |
| INT2_FSM12 (1)   | Routing of FSM12 interrupt event on INT2. Default value: 0   (0: routing on INT2 disabled; 1: routing on INT2 enabled)   |
| INT2_FSM11 (1)   | Routing of FSM11 interrupt event on INT2. Default value: 0   (0: routing on INT2 disabled; 1: routing on INT2 enabled)   |
| INT2_FSM10 (1)   | Routing of FSM10 interrupt event on INT2. Default value: 0   (0: routing on INT2 disabled; 1: routing on INT2 enabled)   |
| INT2_FSM9 (1)    | Routing of FSM9 interrupt event on INT2. Default value: 0   (0: routing on INT2 disabled; 1: routing on INT2 enabled)    |

1. This bit is effective if the INT2\_EMB\_FUNC bit of MD2\_CFG (5Fh) is set to 1.

![Image](datasheet/LSM6DSR_artifacts/image_000146_8691f77bbd3f1b3faa3689f65b4be119724affb01aa09999892edd21e48c061b.png)

166

## 11.13 EMB\_FUNC\_STATUS (12h)

Embedded function status register (r).

## Table 207. EMB\_FUNC\_STATUS register

| IS_FSM_LC   | 0   | IS_ SIGMOT   | IS_ TILT   | IS_STEP_ DET   | 0   | 0   | 0   |
|-------------|-----|--------------|------------|----------------|-----|-----|-----|

## Table 208. EMB\_FUNC\_STATUS register description

| IS_FSM_LC   | Interrupt status bit for FSM long counter timeout interrupt event.   (1: interrupt detected; 0: no interrupt)   |
|-------------|-----------------------------------------------------------------------------------------------------------------|
| IS_SIGMOT   | Interrupt status bit for significant motion detection (1: interrupt detected; 0: no interrupt)                  |
| IS_TILT     | Interrupt status bit for tilt detection (1: interrupt detected; 0: no interrupt)                                |
| IS_STEP_DET | Interrupt status bit for step detection (1: interrupt detected; 0: no interrupt)                                |

## 11.14 FSM\_STATUS\_A (13h)

Finite State Machine status register (r).

## Table 209. FSM\_STATUS\_A register

| IS_FSM8   | IS_FSM7   | IS_FSM6   | IS_FSM5   | IS_FSM4   | IS_FSM3   | IS_FSM2   | IS_FSM1   |
|-----------|-----------|-----------|-----------|-----------|-----------|-----------|-----------|

## Table 210. FSM\_STATUS\_A register description

| IS_FSM8   | Interrupt status bit for FSM8 interrupt event.  (1: interrupt detected; 0: no interrupt)   |
|-----------|--------------------------------------------------------------------------------------------|
| IS_FSM7   | Interrupt status bit for FSM7 interrupt event.  (1: interrupt detected; 0: no interrupt)   |
| IS_FSM6   | Interrupt status bit for FSM6 interrupt event.  (1: interrupt detected; 0: no interrupt)   |
| IS_FSM5   | Interrupt status bit for FSM5 interrupt event.  (1: interrupt detected; 0: no interrupt)   |
| IS_FSM4   | Interrupt status bit for FSM4 interrupt event.  (1: interrupt detected; 0: no interrupt)   |
| IS_FSM3   | Interrupt status bit for FSM3 interrupt event.  (1: interrupt detected; 0: no interrupt)   |
| IS_FSM2   | Interrupt status bit for FSM2 interrupt event.  (1: interrupt detected; 0: no interrupt)   |
| IS_FSM1   | Interrupt status bit for FSM1 interrupt event.  (1: interrupt detected; 0: no interrupt)   |

![Image](datasheet/LSM6DSR_artifacts/image_000147_10f8bafe388b00350753fc96447d0756b350682017034ee364747d0f9d77aa52.png)

## 11.15 FSM\_STATUS\_B (14h)

Finite State Machine status register (r).

## Table 211. FSM\_STATUS\_B register

| IS_FSM16 IS_FSM15 IS_FSM14   | IS_FSM12   | IS_FSM11   | IS_FSM10   | IS_FSM9   |
|------------------------------|------------|------------|------------|-----------|

## Table 212. FSM\_STATUS\_B register description

| IS_FSM16   | Interrupt status bit for FSM16 interrupt event.  (1: interrupt detected; 0: no interrupt)   |
|------------|---------------------------------------------------------------------------------------------|
| IS_FSM15   | Interrupt status bit for FSM15 interrupt event.  (1: interrupt detected; 0: no interrupt)   |
| IS_FSM14   | Interrupt status bit for FSM14 interrupt event.  (1: interrupt detected; 0: no interrupt)   |
| IS_FSM13   | Interrupt status bit for FSM13 interrupt event.  (1: interrupt detected; 0: no interrupt)   |
| IS_FSM12   | Interrupt status bit for FSM12 interrupt event.  (1: interrupt detected; 0: no interrupt)   |
| IS_FSM11   | Interrupt status bit for FSM11 interrupt event.  (1: interrupt detected; 0: no interrupt)   |
| IS_FSM10   | Interrupt status bit for FSM10 interrupt event.  (1: interrupt detected; 0: no interrupt)   |
| IS_FSM9    | Interrupt status bit for FSM9 interrupt event.  (1: interrupt detected; 0: no interrupt)    |

## 11.16 PAGE\_RW (17h)

Enable read and write mode of advanced features dedicated page (r/w)

## Table 213. PAGE\_RW register

| EMB_ FUNC_LIR   | PAGE_ WRITE   | PAGE_ READ   | 0 (1)   | 0 (1)   | 0 (1)   | 0 (1)   | 0 (1)   |
|-----------------|---------------|--------------|---------|---------|---------|---------|---------|

1. This bit must be set to '0' for the correct operation of the device.

## Table 214. PAGE\_RW register description

| EMB_FUNC_LIR   | Latched Interrupt mode for Embedded Functions. Default value: 0   (0: Embedded Functions interrupt request not latched;   1: Embedded Functions interrupt request latched)   |
|----------------|------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| PAGE_WRITE     | Enable writes to the selected advanced features dedicated page (1) .   Default value: 0 (1: enable; 0: disable)                                                              |
| PAGE_READ      | Enable reads from the selected advanced features dedicated page (1) .   Default value: 0 (1: enable; 0: disable)                                                             |

1. Page selected by PAGE\_SEL[3:0] in PAGE\_SEL (02h) register.

![Image](datasheet/LSM6DSR_artifacts/image_000148_81b1fdb2ba39ec033d9f12ea0ba1fac2ddaf325812aa64320c1a69cb77f98c32.png)

166

## 11.17 EMB\_FUNC\_FIFO\_CFG (44h)

Embedded functions batching configuration register (r/w).

## Table 215. EMB\_FUNC\_FIFO\_CFG register

| 0 (1)   | PEDO_ FIFO_EN   | 0 (1)   | 0 (1)   | 0 (1)   | 0 (1)   | 0 (1)   | 0 (1)   |
|---------|-----------------|---------|---------|---------|---------|---------|---------|

1. This bit must be set to '0' for the correct operation of the device.

## Table 216. EMB\_FUNC\_FIFO\_CFG register description

| PEDO_FIFO_EN   | Enable FIFO batching of step counter values. Default value: 0   |
|----------------|-----------------------------------------------------------------|

## 11.18 FSM\_ENABLE\_A (46h)

FSM enable register (r/w).

## Table 217. FSM\_ENABLE\_A register

| FSM8_EN   | FSM7_EN   | FSM6_EN   | FSM5_EN   | FSM4_EN   | FSM3_EN   | FSM2_EN   | FSM1_EN   |
|-----------|-----------|-----------|-----------|-----------|-----------|-----------|-----------|

| Table 218. FSM_ENABLE_A register description   | Table 218. FSM_ENABLE_A register description                      |
|------------------------------------------------|-------------------------------------------------------------------|
| FSM8_EN                                        | FSM8 enable. Default value: 0 (0: FSM8 disabled; 1: FSM8 enabled) |
| FSM7_EN                                        | FSM7 enable. Default value: 0 (0: FSM7 disabled; 1: FSM7 enabled) |
| FSM6_EN                                        | FSM6 enable. Default value: 0 (0: FSM6 disabled; 1: FSM6 enabled) |
| FSM5_EN                                        | FSM5 enable. Default value: 0 (0: FSM5 disabled; 1: FSM5 enabled) |
| FSM4_EN                                        | FSM4 enable. Default value: 0 (0: FSM4 disabled; 1: FSM4 enabled) |
| FSM3_EN                                        | FSM3 enable. Default value: 0 (0: FSM3 disabled; 1: FSM3 enabled) |
| FSM2_EN                                        | FSM2 enable. Default value: 0 (0: FSM2 disabled; 1: FSM2 enabled) |
| FSM1_EN                                        | FSM1 enable. Default value: 0 (0: FSM1 disabled; 1: FSM1 enabled) |

![Image](datasheet/LSM6DSR_artifacts/image_000149_10f8bafe388b00350753fc96447d0756b350682017034ee364747d0f9d77aa52.png)

## 11.19 FSM\_ENABLE\_B (47h)

FSM enable register (r/w).

## Table 219. FSM\_ENABLE\_B register

| FSM16_EN FSM15_EN   | FSM14_EN   | FSM13_EN FSM12_EN   | FSM11_EN   | FSM10_EN   | FSM9_EN   |
|---------------------|------------|---------------------|------------|------------|-----------|

## Table 220. FSM\_ENABLE\_B register description

| FSM16_EN   | FSM16 enable. Default value: 0 (0: FSM16 disabled; 1: FSM16 enabled)   |
|------------|------------------------------------------------------------------------|
| FSM15_EN   | FSM15 enable. Default value: 0 (0: FSM15 disabled; 1: FSM15 enabled)   |
| FSM14_EN   | FSM14 enable. Default value: 0 (0: FSM14 disabled; 1: FSM14 enabled)   |
| FSM13_EN   | FSM13 enable. Default value: 0 (0: FSM13 disabled; 1: FSM13 enabled)   |
| FSM12_EN   | FSM12 enable. Default value: 0 (0: FSM12 disabled; 1: FSM12 enabled)   |
| FSM11_EN   | FSM11 enable. Default value: 0 (0: FSM11 disabled; 1: FSM11 enabled)   |
| FSM10_EN   | FSM10 enable. Default value: 0 (0: FSM10 disabled; 1: FSM10 enabled)   |
| FSM9_EN    | FSM9 enable. Default value: 0 (0: FSM9 disabled; 1: FSM9 enabled)      |

## 11.20 FSM\_LONG\_COUNTER\_L (48h) and FSM\_LONG\_COUNTER\_H (49h)

FSM long counter status register (r/w).

Long counter value is an unsigned integer value (16-bit format); this value can be reset using the LC\_CLEAR bit in FSM\_LONG\_COUNTER\_CLEAR (4Ah) register.

## Table 221. FSM\_LONG\_COUNTER\_L register

| FSM_LC_ 7   | FSM_LC_ 6   | FSM_LC_ 5   | FSM_LC_ 4   | FSM_LC_ 3   | FSM_LC_ 2   | FSM_LC_ 1   | FSM_LC_ 0   |
|-------------|-------------|-------------|-------------|-------------|-------------|-------------|-------------|

## Table 222. FSM\_LONG\_COUNTER\_L register description

| FSM_LC_[7:0]   | Long counter current value (LSbyte). Default value: 00000000   |
|----------------|----------------------------------------------------------------|

## Table 223. FSM\_LONG\_COUNTER\_H register

| FSM_LC_ 15   | FSM_LC_ 14   | FSM_LC_ 13   | FSM_LC_ 12   | FSM_LC_ 11   | FSM_LC_ 10   | FSM_LC_ 9   | FSM_LC_ 8   |
|--------------|--------------|--------------|--------------|--------------|--------------|-------------|-------------|

## Table 224. FSM\_LONG\_COUNTER\_H register description

| FSM_LC_[15:8]   | Long counter current value (MSbyte). Default value: 00000000   |
|-----------------|----------------------------------------------------------------|

![Image](datasheet/LSM6DSR_artifacts/image_000150_8691f77bbd3f1b3faa3689f65b4be119724affb01aa09999892edd21e48c061b.png)

166

## 11.21 FSM\_LONG\_COUNTER\_CLEAR (4Ah)

FSM long counter reset register (r/w).

## Table 225. FSM\_LONG\_COUNTER\_CLEAR register

| 0 (1)   | 0 (1)   | 0 (1)   | 0 (1)   | 0 (1)   | 0 (1)   | FSM_LC_ CLEARED   | FSM_LC_ CLEAR   |
|---------|---------|---------|---------|---------|---------|-------------------|-----------------|

1. This bit must be set to '0' for the correct operation of the device.

## Table 226. FSM\_LONG\_COUNTER\_CLEAR register description

| FSM_LC_  CLEARED   | This read-only bit is automatically set to 1 when the long counter reset is done.  Default value: 0   |
|--------------------|-------------------------------------------------------------------------------------------------------|
| FSM_LC_CLEAR       | Clear FSM long counter value. Default value: 0                                                        |

## 11.22 FSM\_OUTS1 (4Ch)

FSM1 output register (r).

## Table 227. FSM\_OUTS1 register

| P_X   | N_X   | P_Y   | N_Y   | P_Z   | N_Z   | P_V   | N_V   |
|-------|-------|-------|-------|-------|-------|-------|-------|

## Table 228. FSM\_OUTS1 register description

| P_X   | FSM1 output: positive event detected on the X-axis.   (0: event not detected; 1: event detected)   |
|-------|----------------------------------------------------------------------------------------------------|
| N_X   | FSM1 output: negative event detected on the X-axis.   (0: event not detected; 1: event detected)   |
| P_Y   | FSM1 output: positive event detected on the Y-axis.   (0: event not detected; 1: event detected)   |
| N_Y   | FSM1 output: negative event detected on the Y-axis.   (0: event not detected; 1: event detected)   |
| P_Z   | FSM1 output: positive event detected on the Z-axis.   (0: event not detected; 1: event detected)   |
| N_Z   | FSM1 output: negative event detected on the Z-axis.   (0: event not detected; 1: event detected)   |
| P_V   | FSM1 output: positive event detected on the vector.   (0: event not detected; 1: event detected    |
| N_V   | FSM1 output: negative event detected on the vector.   (0: event not detected; 1: event detected)   |

![Image](datasheet/LSM6DSR_artifacts/image_000151_10f8bafe388b00350753fc96447d0756b350682017034ee364747d0f9d77aa52.png)

## 11.23 FSM\_OUTS2 (4Dh)

FSM2 output register (r).

![Image](datasheet/LSM6DSR_artifacts/image_000152_8691f77bbd3f1b3faa3689f65b4be119724affb01aa09999892edd21e48c061b.png)

## Table 229. FSM\_OUTS2 register

| P_X   | N_X   | P_Y   | N_Y   | P_Z   | N_Z   | P_V   | N_V   |
|-------|-------|-------|-------|-------|-------|-------|-------|

## Table 230. FSM\_OUTS2 register description

| P_X   | FSM2 output: positive event detected on the X-axis.   (0: event not detected; 1: event detected)   |
|-------|----------------------------------------------------------------------------------------------------|
| N_X   | FSM2 output: negative event detected on the X-axis.   (0: event not detected; 1: event detected)   |
| P_Y   | FSM2 output: positive event detected on the Y-axis.   (0: event not detected; 1: event detected)   |
| N_Y   | FSM2 output: negative event detected on the Y-axis.   (0: event not detected; 1: event detected)   |
| P_Z   | FSM2 output: positive event detected on the Z-axis.   (0: event not detected; 1: event detected)   |
| N_Z   | FSM2 output: negative event detected on the Z-axis.   (0: event not detected; 1: event detected)   |
| P_V   | FSM2 output: positive event detected on the vector.   (0: event not detected; 1: event detected    |
| N_V   | FSM2 output: negative event detected on the vector.   (0: event not detected; 1: event detected)   |

## 11.24 FSM\_OUTS3 (4Eh)

FSM3 output register (r).

## Table 231. FSM\_OUTS3 register

| P_X   | N_X   | P_Y   | N_Y   | P_Z   | N_Z   | P_V   | N_V   |
|-------|-------|-------|-------|-------|-------|-------|-------|

## Table 232. FSM\_OUTS3 register description

| P_X   | FSM3 output: positive event detected on the X-axis.   (0: event not detected; 1: event detected)   |
|-------|----------------------------------------------------------------------------------------------------|
| N_X   | FSM3 output: negative event detected on the X-axis.   (0: event not detected; 1: event detected)   |
| P_Y   | FSM3 output: positive event detected on the Y-axis.   (0: event not detected; 1: event detected)   |
| N_Y   | FSM3 output: negative event detected on the Y-axis.   (0: event not detected; 1: event detected)   |
| P_Z   | FSM3 output: positive event detected on the Z-axis.   (0: event not detected; 1: event detected)   |
| N_Z   | FSM3 output: negative event detected on the Z-axis.   (0: event not detected; 1: event detected)   |
| P_V   | FSM3 output: positive event detected on the vector.   (0: event not detected; 1: event detected    |
| N_V   | FSM3 output: negative event detected on the vector.   (0: event not detected; 1: event detected)   |

166

## 11.25 FSM\_OUTS4 (4Fh)

FSM4 output register (r).

## Table 233. FSM\_OUTS4 register

| P_X   | N_X   | P_Y   | N_Y   | P_Z   | N_Z   | P_V   | N_V   |
|-------|-------|-------|-------|-------|-------|-------|-------|

## Table 234. FSM\_OUTS4 register description

| P_X   | FSM4 output: positive event detected on the X-axis.   (0: event not detected; 1: event detected)   |
|-------|----------------------------------------------------------------------------------------------------|
| N_X   | FSM4 output: negative event detected on the X-axis.   (0: event not detected; 1: event detected)   |
| P_Y   | FSM4 output: positive event detected on the Y-axis.   (0: event not detected; 1: event detected)   |
| N_Y   | FSM4 output: negative event detected on the Y-axis.   (0: event not detected; 1: event detected)   |
| P_Z   | FSM4 output: positive event detected on the Z-axis.   (0: event not detected; 1: event detected)   |
| N_Z   | FSM4 output: negative event detected on the Z-axis.   (0: event not detected; 1: event detected)   |
| P_V   | FSM4 output: positive event detected on the vector.   (0: event not detected; 1: event detected    |
| N_V   | FSM4 output: negative event detected on the vector.   (0: event not detected; 1: event detected)   |

## 11.26 FSM\_OUTS5 (50h)

FSM5 output register (r).

## Table 235. FSM\_OUTS5 register

| P_X   | N_X   | P_Y   | N_Y   | P_Z   | N_Z   | P_V   | N_V   |
|-------|-------|-------|-------|-------|-------|-------|-------|

## Table 236. FSM\_OUTS5 register description

| P_X   | FSM5 output: positive event detected on the X-axis.   (0: event not detected; 1: event detected)   |
|-------|----------------------------------------------------------------------------------------------------|
| N_X   | FSM5 output: negative event detected on the X-axis.   (0: event not detected; 1: event detected)   |
| P_Y   | FSM5 output: positive event detected on the Y-axis.   (0: event not detected; 1: event detected)   |
| N_Y   | FSM5 output: negative event detected on the Y-axis.   (0: event not detected; 1: event detected)   |
| P_Z   | FSM5 output: positive event detected on the Z-axis.   (0: event not detected; 1: event detected)   |
| N_Z   | FSM5 output: negative event detected on the Z-axis.   (0: event not detected; 1: event detected)   |
| P_V   | FSM5 output: positive event detected on the vector.   (0: event not detected; 1: event detected    |
| N_V   | FSM5 output: negative event detected on the vector.   (0: event not detected; 1: event detected)   |

![Image](datasheet/LSM6DSR_artifacts/image_000153_352b8a10e7d3a2267100de29980ed65e1c8d4fd1862c41219deee3d1b5824273.png)

## 11.27 FSM\_OUTS6 (51h)

FSM6 output register (r).

![Image](datasheet/LSM6DSR_artifacts/image_000154_8691f77bbd3f1b3faa3689f65b4be119724affb01aa09999892edd21e48c061b.png)

## Table 237. FSM\_OUTS6 register

| P_X   | N_X   | P_Y   | N_Y   | P_Z   | N_Z   | P_V   | N_V   |
|-------|-------|-------|-------|-------|-------|-------|-------|

## Table 238. FSM\_OUTS6 register description

| P_X   | FSM6 output: positive event detected on the X-axis.   (0: event not detected; 1: event detected)   |
|-------|----------------------------------------------------------------------------------------------------|
| N_X   | FSM6 output: negative event detected on the X-axis.   (0: event not detected; 1: event detected)   |
| P_Y   | FSM6 output: positive event detected on the Y-axis.   (0: event not detected; 1: event detected)   |
| N_Y   | FSM6 output: negative event detected on the Y-axis.   (0: event not detected; 1: event detected)   |
| P_Z   | FSM6 output: positive event detected on the Z-axis.   (0: event not detected; 1: event detected)   |
| N_Z   | FSM6 output: negative event detected on the Z-axis.   (0: event not detected; 1: event detected)   |
| P_V   | FSM6 output: positive event detected on the vector.   (0: event not detected; 1: event detected    |
| N_V   | FSM6 output: negative event detected on the vector.   (0: event not detected; 1: event detected)   |

## 11.28 FSM\_OUTS7 (52h)

FSM7 output register (r).

## Table 239. FSM\_OUTS7 register

| P_X   | N_X   | P_Y   | N_Y   | P_Z   | N_Z   | P_V   | N_V   |
|-------|-------|-------|-------|-------|-------|-------|-------|

## Table 240. FSM\_OUTS7 register description

| P_X   | FSM7 output: positive event detected on the X-axis.   (0: event not detected; 1: event detected)   |
|-------|----------------------------------------------------------------------------------------------------|
| N_X   | FSM7 output: negative event detected on the X-axis.   (0: event not detected; 1: event detected)   |
| P_Y   | FSM7 output: positive event detected on the Y-axis.   (0: event not detected; 1: event detected)   |
| N_Y   | FSM7 output: negative event detected on the Y-axis.   (0: event not detected; 1: event detected)   |
| P_Z   | FSM7 output: positive event detected on the Z-axis.   (0: event not detected; 1: event detected)   |
| N_Z   | FSM7 output: negative event detected on the Z-axis.   (0: event not detected; 1: event detected)   |
| P_V   | FSM7 output: positive event detected on the vector.   (0: event not detected; 1: event detected    |
| N_V   | FSM7 output: negative event detected on the vector.   (0: event not detected; 1: event detected)   |

166

## 11.29 FSM\_OUTS8 (53h)

FSM8 output register (r).

## Table 241. FSM\_OUTS8 register

| P_X   | N_X   | P_Y   | N_Y   | P_Z   | N_Z   | P_V   | N_V   |
|-------|-------|-------|-------|-------|-------|-------|-------|

## Table 242. FSM\_OUTS8 register description

| P_X   | FSM8 output: positive event detected on the X-axis.   (0: event not detected; 1: event detected)   |
|-------|----------------------------------------------------------------------------------------------------|
| N_X   | FSM8 output: negative event detected on the X-axis.   (0: event not detected; 1: event detected)   |
| P_Y   | FSM8 output: positive event detected on the Y-axis.   (0: event not detected; 1: event detected)   |
| N_Y   | FSM8 output: negative event detected on the Y-axis.   (0: event not detected; 1: event detected)   |
| P_Z   | FSM8 output: positive event detected on the Z-axis.   (0: event not detected; 1: event detected)   |
| N_Z   | FSM8 output: negative event detected on the Z-axis.   (0: event not detected; 1: event detected)   |
| P_V   | FSM8 output: positive event detected on the vector.   (0: event not detected; 1: event detected    |
| N_V   | FSM8 output: negative event detected on the vector.   (0: event not detected; 1: event detected)   |

## 11.30 FSM\_OUTS9 (54h)

FSM9 output register (r).

## Table 243. FSM\_OUTS9 register

| P_X   | N_X   | P_Y   | N_Y   | P_Z   | N_Z   | P_V   | N_V   |
|-------|-------|-------|-------|-------|-------|-------|-------|

## Table 244. FSM\_OUTS9 register description

| P_X   | FSM9 output: positive event detected on the X-axis.   (0: event not detected; 1: event detected)   |
|-------|----------------------------------------------------------------------------------------------------|
| N_X   | FSM9 output: negative event detected on the X-axis.   (0: event not detected; 1: event detected)   |
| P_Y   | FSM9 output: positive event detected on the Y-axis.   (0: event not detected; 1: event detected)   |
| N_Y   | FSM9 output: negative event detected on the Y-axis.   (0: event not detected; 1: event detected)   |
| P_Z   | FSM9 output: positive event detected on the Z-axis.   (0: event not detected; 1: event detected)   |
| N_Z   | FSM9 output: negative event detected on the Z-axis.   (0: event not detected; 1: event detected)   |
| P_V   | FSM9 output: positive event detected on the vector.   (0: event not detected; 1: event detected    |
| N_V   | FSM9 output: negative event detected on the vector.   (0: event not detected; 1: event detected)   |

![Image](datasheet/LSM6DSR_artifacts/image_000155_352b8a10e7d3a2267100de29980ed65e1c8d4fd1862c41219deee3d1b5824273.png)

## 11.31 FSM\_OUTS10 (55h)

FSM10 output register (r).

## Table 245. FSM\_OUTS10 register

| P_X   | N_X   | P_Y   | N_Y   | P_Z   | N_Z   | P_V   | N_V   |
|-------|-------|-------|-------|-------|-------|-------|-------|

## Table 246. FSM\_OUTS10 register description

| P_X   | FSM10 output: positive event detected on the X-axis.   (0: event not detected; 1: event detected)   |
|-------|-----------------------------------------------------------------------------------------------------|
| N_X   | FSM10 output: negative event detected on the X-axis.   (0: event not detected; 1: event detected)   |
| P_Y   | FSM10 output: positive event detected on the Y-axis.   (0: event not detected; 1: event detected)   |
| N_Y   | FSM10 output: negative event detected on the Y-axis.   (0: event not detected; 1: event detected)   |
| P_Z   | FSM10 output: positive event detected on the Z-axis.   (0: event not detected; 1: event detected)   |
| N_Z   | FSM10 output: negative event detected on the Z-axis.   (0: event not detected; 1: event detected)   |
| P_V   | FSM10 output: positive event detected on the vector.   (0: event not detected; 1: event detected    |
| N_V   | FSM10 output: negative event detected on the vector.   (0: event not detected; 1: event detected)   |

## 11.32 FSM\_OUTS11 (56h)

FSM11 output register (r).

## Table 247. FSM\_OUTS11 register

| P_X   | N_X   | P_Y   | N_Y   | P_Z   | N_Z   | P_V   | N_V   |
|-------|-------|-------|-------|-------|-------|-------|-------|

## Table 248. FSM\_OUTS11 register description

| P_X   | FSM11 output: positive event detected on the X-axis.   (0: event not detected; 1: event detected)   |
|-------|-----------------------------------------------------------------------------------------------------|
| N_X   | FSM11 output: negative event detected on the X-axis.   (0: event not detected; 1: event detected)   |
| P_Y   | FSM11 output: positive event detected on the Y-axis.   (0: event not detected; 1: event detected)   |
| N_Y   | FSM11 output: negative event detected on the Y-axis.   (0: event not detected; 1: event detected)   |
| P_Z   | FSM11 output: positive event detected on the Z-axis.   (0: event not detected; 1: event detected)   |
| N_Z   | FSM11 output: negative event detected on the Z-axis.   (0: event not detected; 1: event detected)   |
| P_V   | FSM11 output: positive event detected on the vector.   (0: event not detected; 1: event detected    |
| N_V   | FSM11 output: negative event detected on the vector.   (0: event not detected; 1: event detected)   |

![Image](datasheet/LSM6DSR_artifacts/image_000156_8691f77bbd3f1b3faa3689f65b4be119724affb01aa09999892edd21e48c061b.png)

166

## 11.33 FSM\_OUTS12 (57h)

FSM12 output register (r).

## Table 249. FSM\_OUTS12 register

| P_X   | N_X   | P_Y   | N_Y   | P_Z   | N_Z   | P_V   | N_V   |
|-------|-------|-------|-------|-------|-------|-------|-------|

## Table 250. FSM\_OUTS12 register description

| P_X   | FSM12 output: positive event detected on the X-axis.   (0: event not detected; 1: event detected)   |
|-------|-----------------------------------------------------------------------------------------------------|
| N_X   | FSM12 output: negative event detected on the X-axis.   (0: event not detected; 1: event detected)   |
| P_Y   | FSM12 output: positive event detected on the Y-axis.   (0: event not detected; 1: event detected)   |
| N_Y   | FSM12 output: negative event detected on the Y-axis.   (0: event not detected; 1: event detected)   |
| P_Z   | FSM12 output: positive event detected on the Z-axis.   (0: event not detected; 1: event detected)   |
| N_Z   | FSM12 output: negative event detected on the Z-axis.   (0: event not detected; 1: event detected)   |
| P_V   | FSM12 output: positive event detected on the vector.   (0: event not detected; 1: event detected    |
| N_V   | FSM12 output: negative event detected on the vector.   (0: event not detected; 1: event detected)   |

## 11.34 FSM\_OUTS13 (58h)

FSM13 output register (r).

## Table 251. FSM\_OUTS13 register

| P_X   | N_X   | P_Y   | N_Y   | P_Z   | N_Z   | P_V   | N_V   |
|-------|-------|-------|-------|-------|-------|-------|-------|

## Table 252. FSM\_OUTS13 register description

| P_X   | FSM13 output: positive event detected on the X-axis.   (0: event not detected; 1: event detected)   |
|-------|-----------------------------------------------------------------------------------------------------|
| N_X   | FSM13 output: negative event detected on the X-axis.   (0: event not detected; 1: event detected)   |
| P_Y   | FSM13 output: positive event detected on the Y-axis.   (0: event not detected; 1: event detected)   |
| N_Y   | FSM13 output: negative event detected on the Y-axis.   (0: event not detected; 1: event detected)   |
| P_Z   | FSM13 output: positive event detected on the Z-axis.   (0: event not detected; 1: event detected)   |
| N_Z   | FSM13 output: negative event detected on the Z-axis.   (0: event not detected; 1: event detected)   |
| P_V   | FSM13 output: positive event detected on the vector.   (0: event not detected; 1: event detected    |
| N_V   | FSM13 output: negative event detected on the vector.   (0: event not detected; 1: event detected)   |

![Image](datasheet/LSM6DSR_artifacts/image_000157_352b8a10e7d3a2267100de29980ed65e1c8d4fd1862c41219deee3d1b5824273.png)

## 11.35 FSM\_OUTS14 (59h)

FSM14 output register (r).

## Table 253. FSM\_OUTS14 register

| P_X   | N_X   | P_Y   | N_Y   | P_Z   | N_Z   | P_V   | N_V   |
|-------|-------|-------|-------|-------|-------|-------|-------|

## Table 254. FSM\_OUTS14 register description

| P_X   | FSM14 output: positive event detected on the X-axis.   (0: event not detected; 1: event detected)   |
|-------|-----------------------------------------------------------------------------------------------------|
| N_X   | FSM14 output: negative event detected on the X-axis.   (0: event not detected; 1: event detected)   |
| P_Y   | FSM14 output: positive event detected on the Y-axis.   (0: event not detected; 1: event detected)   |
| N_Y   | FSM14 output: negative event detected on the Y-axis.   (0: event not detected; 1: event detected)   |
| P_Z   | FSM14 output: positive event detected on the Z-axis.   (0: event not detected; 1: event detected)   |
| N_Z   | FSM14 output: negative event detected on the Z-axis.   (0: event not detected; 1: event detected)   |
| P_V   | FSM14 output: positive event detected on the vector.   (0: event not detected; 1: event detected    |
| N_V   | FSM14 output: negative event detected on the vector.   (0: event not detected; 1: event detected)   |

## 11.36 FSM\_OUTS15 (5Ah)

FSM15 output register (r).

## Table 255. FSM\_OUTS15 register

| P_X   | N_X   | P_Y   | N_Y   | P_Z   | N_Z   | P_V   | N_V   |
|-------|-------|-------|-------|-------|-------|-------|-------|

## Table 256. FSM\_OUTS15 register description

| P_X   | FSM15 output: positive event detected on the X-axis.   (0: event not detected; 1: event detected)   |
|-------|-----------------------------------------------------------------------------------------------------|
| N_X   | FSM15 output: negative event detected on the X-axis.   (0: event not detected; 1: event detected)   |
| P_Y   | FSM15 output: positive event detected on the Y-axis.   (0: event not detected; 1: event detected)   |
| N_Y   | FSM15 output: negative event detected on the Y-axis.   (0: event not detected; 1: event detected)   |
| P_Z   | FSM15 output: positive event detected on the Z-axis.   (0: event not detected; 1: event detected)   |
| N_Z   | FSM15 output: negative event detected on the Z-axis.   (0: event not detected; 1: event detected)   |
| P_V   | FSM15 output: positive event detected on the vector.   (0: event not detected; 1: event detected    |
| N_V   | FSM15 output: negative event detected on the vector.   (0: event not detected; 1: event detected)   |

![Image](datasheet/LSM6DSR_artifacts/image_000158_8691f77bbd3f1b3faa3689f65b4be119724affb01aa09999892edd21e48c061b.png)

166

## 11.37 FSM\_OUTS16 (5Bh)

FSM16 output register (r).

## Table 257. FSM\_OUTS16 register

| P_X   | N_X   | P_Y   | N_Y   | P_Z   | N_Z   | P_V   | N_V   |
|-------|-------|-------|-------|-------|-------|-------|-------|

## Table 258. FSM\_OUTS16 register description

| P_X   | FSM16 output: positive event detected on the X-axis.   (0: event not detected; 1: event detected)   |
|-------|-----------------------------------------------------------------------------------------------------|
| N_X   | FSM16 output: negative event detected on the X-axis.   (0: event not detected; 1: event detected)   |
| P_Y   | FSM16 output: positive event detected on the Y-axis.   (0: event not detected; 1: event detected)   |
| N_Y   | FSM16 output: negative event detected on the Y-axis.   (0: event not detected; 1: event detected)   |
| P_Z   | FSM16 output: positive event detected on the Z-axis.   (0: event not detected; 1: event detected)   |
| N_Z   | FSM16 output: negative event detected on the Z-axis.   (0: event not detected; 1: event detected)   |
| P_V   | FSM16 output: positive event detected on the vector.   (0: event not detected; 1: event detected    |
| N_V   | FSM16 output: negative event detected on the vector.   (0: event not detected; 1: event detected)   |

## 11.38 EMB\_FUNC\_ODR\_CFG\_B (5Fh)

Finite State Machine output data rate configuration register (r/w).

## Table 259. EMB\_FUNC\_ODR\_CFG\_B register

| 0 (1)   | 1 (2)   | 0 (1)   | FSM_ ODR1   | FSM_ ODR0   | 0 (1)   | 1 (2)   | 1 (2)   |
|---------|---------|---------|-------------|-------------|---------|---------|---------|

1. This bit must be set to '0' for the correct operation of the device.

2. This bit must be set to '1' for the correct operation of the device.

## Table 260. EMB\_FUNC\_ODR\_CFG\_B register description

| FSM_ODR[1:0]   | Finite State Machine ODR configuration: (00: 12.5 Hz; 01: 26 Hz (default); 10: 52 Hz;   |
|----------------|-----------------------------------------------------------------------------------------|

![Image](datasheet/LSM6DSR_artifacts/image_000159_10f8bafe388b00350753fc96447d0756b350682017034ee364747d0f9d77aa52.png)

## 11.39 STEP\_COUNTER\_L (62h) and STEP\_COUNTER\_H (63h)

Step counter output register (r).

## Table 261. STEP\_COUNTER\_L register

STEP\_7

STEP\_6

STEP\_5

STEP\_4

STEP\_3

STEP\_2

STEP\_1

STEP\_0

## Table 262. STEP\_COUNTER\_L register description

STEP\_[7:0]

Step counter output (LSbyte)

## Table 263. STEP\_COUNTER\_H register

STEP\_15

STEP\_14

STEP\_13

STEP\_12

STEP\_11

STEP\_10

STEP\_9

STEP\_8

## Table 264. STEP\_COUNTER\_H register description

STEP\_[15:8]

Step counter output (MSbyte)

## 11.40 EMB\_FUNC\_SRC (64h)

Embedded function source register (r/w)

## Table 265. EMB\_FUNC\_SRC register

| PEDO_ RST_ STEP   | 0   | STEP_ DETECTED   | STEP_ COUNT_ DELTA_IA   | STEP_ OVERFLOW   | STEPCOU NTER_BIT _SET   | 0   | 0   |
|-------------------|-----|------------------|-------------------------|------------------|-------------------------|-----|-----|

## Table 266. EMB\_FUNC\_SRC register description

| PEDO_RST_ STEP        | Reset pedometer step counter. Read/write bit.  (0: disabled; 1: enabled)                                                                                       |
|-----------------------|----------------------------------------------------------------------------------------------------------------------------------------------------------------|
| STEP_  DETECTED       | Step detector event detection status. Read-only bit. (0: step detection event not detected; 1: step detection event detected)                                  |
| STEP_COUNT_  DELTA_IA | Pedometer step recognition on delta time status. Read-only bit. (0: no step recognized during delta time;   1: at least one step recognized during delta time) |
| STEP_  OVERFLOW       | Step counter overflow status. Read-only bit. (0: step counter value < 2 16 ; 1: step counter value reached 2 16 )                                              |
| STEPCOUNTER_ BIT_SET  | This bit is equal to 1 when the step count is increased. Read-only bit.                                                                                        |

![Image](datasheet/LSM6DSR_artifacts/image_000160_8691f77bbd3f1b3faa3689f65b4be119724affb01aa09999892edd21e48c061b.png)

166

## 11.41 EMB\_FUNC\_INIT\_A (66h)

Embedded functions initialization register (r/w)

## Table 267. EMB\_FUNC\_INIT\_A register

| 0 (1)   | 0 (1)   | SIG_MOT _INIT   | TILT _INIT   | STEP_DET _INIT   | 0 (1)   | 0 (1)   | 0 (1)   |
|---------|---------|-----------------|--------------|------------------|---------|---------|---------|

1. This bit must be set to '0' for the correct operation of the device.

## Table 268. EMB\_FUNC\_INIT\_A register description

| SIG_MOT_INIT   | Significant Motion Detection algorithm initialization request. Default value: 0      |
|----------------|--------------------------------------------------------------------------------------|
| TILT_INIT      | Tilt algorithm initialization request. Default value: 0                              |
| STEP_DET_INIT  | Pedometer Step Counter/Detector algorithm initialization request.   Default value: 0 |

## 11.42 EMB\_FUNC\_INIT\_B (67h)

Embedded functions initialization register (r/w)

## Table 269. EMB\_FUNC\_INIT\_B register

| 0 (1)   | 0 (1)   | 0 (1)   | 0 (1)   | FIFO_ COMPR_ INIT   | 0 (1)   | 0 (1)   | FSM_INIT   |
|---------|---------|---------|---------|---------------------|---------|---------|------------|

1. This bit must be set to '0' for the correct operation of the device.

## Table 270. EMB\_FUNC\_INIT\_B register description

| FIFO_COMPR_INIT   | FIFO compression feature initialization request. Default value: 0   |
|-------------------|---------------------------------------------------------------------|
| FSM_INIT          | FSM initialization request. Default value: 0                        |

![Image](datasheet/LSM6DSR_artifacts/image_000161_10f8bafe388b00350753fc96447d0756b350682017034ee364747d0f9d77aa52.png)

