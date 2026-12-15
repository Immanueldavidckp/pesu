# Lab manuals (offline text copies)

Text extracts of the PESU (BEST@PESU, Firmware Development) lab manuals from Google Drive
`PESU(Firmware course)/Manuals`, pulled 2026-11-28. The text includes the AIM, configuration
tables, full source listings and expected output. The screenshots and scope photos are NOT in
the text; open the Drive file for those.

| File here | Drive original | Covers |
|---|---|---|
| `Embedded_Firmware_Lab_Manual_Exp1-22.txt` | [Embedded_Firmware_Lab_Manual_Exp1-22.docx](https://drive.google.com/file/d/1N-jGWyr-84cUOWg26gCM3pNfKI6cg9Ud/view) | Manual A: Exp 1-22 (C2000 1-11 and 17, STM32F767ZI 12-16, STM32MP135 18-22) |
| `Embedded_Firmware_Lab_Manual_Exp1-12.txt` | [Embedded_Firmware_Lab_Manual_Exp1-12.docx](https://drive.google.com/file/d/1opSaGpSRhC0EbI82vYjbLPSLSx3veZvx/view) | Manual B: Exp 1-12 (C2000 DAC 1-4, STM32 DAC 5-8, CAN 9 and 11, BLDC 10 and 12) |
| `Lab_Manual_master_copy.txt` | [Lab_Manual_master_copy.pdf](https://drive.google.com/file/d/1C7zAa-Xa45pC_Dz0zKW6fKW3B6e_3XHD/view) | Older PDF of Manual A, Exp 1-16 only (same content, kept for reference) |

Not copied (duplicates or older versions): `Embedded_Firmware_Lab_Manual_Exp1-16.docx` and its Google
Doc copy (superseded by Exp1-22), `LAB_4 ePWM.docx` and `LAB_6 TIMER.docx` in `Manuals/C2000`
(single-lab versions of Manual A Exp 5 and Exp 7). Course syllabus:
[Syllabus_firmware_PESU.pdf](https://drive.google.com/file/d/1offoXD2MyXoFcU9jZQQ8th07aqg608OI/view).

Per-experiment project code from class is also on Drive in `Manuals/C2000`, `Manuals/stm_lab`,
`Manuals/MP135`, `Manuals/Can_trainer_kit`, `Manuals/Motor_lap`, `Manuals/Stm32f4`.

## Jump table (line numbers in the text files)

Manual A, `Embedded_Firmware_Lab_Manual_Exp1-22.txt`:

| Exp | Name | Line | | Exp | Name | Line |
|---|---|---|---|---|---|---|
| A1 | LEDBLINK (C2000) | 68 | | A12 | LED_BLINK (STM32) | 1664 |
| A2 | PUSH_BUTTON (C2000) | 185 | | A13 | PUSH_BUTTON (STM32) | 1851 |
| A3 | ADC_WITHOUT_INT | 322 | | A14 | PWM (STM32 TIM1) | 1964 |
| A4 | ADC_WITH_INT | 448 | | A15 | UART ring buffer | 2099 |
| A5 | EPWM | 610 | | A16 | MULTITASKING (FreeRTOS) | 2610 |
| A6 | KEY_DEBOUNCE | 721 | | A17 | I2C DS3231 (C2000) | 2897 |
| A7 | TIMER | 904 | | A18 | SEMAPHORE (Linux) | 3307 |
| A8 | SCI | 1057 | | A19 | LED_BLINK (MP135) | 3519 |
| A9 | SCI_FIFO | 1163 | | A20 | GTK | 3631 |
| A10 | MODBUS (C2000) | 1285 | | A21 | MQTT | 3767 |
| A11 | RTOS (C2000) | 1491 | | A22 | PYMODBUS | 3945 |

Manual B, `Embedded_Firmware_Lab_Manual_Exp1-12.txt`:

| Exp | Name | Line |
|---|---|---|
| B1-B4 | C2000 DAC triangle / sine / staircase / ramp | 50 / 174 / 310 / 441 |
| B5-B8 | STM32 DAC triangle / sine / staircase / ramp | 566 / 832 / 992 / 1167 |
| B9 | CAN_FRONT_LIGHT | 1327 |
| B10 | BLDC_MOTOR_SPEED | 1685 |
| B11 | CAN_MASTER_UART | 2334 |
| B12 | BLDC_MOTOR_DIRECTION | 3282 |

`sed -n '1685,2333p' Embedded_Firmware_Lab_Manual_Exp1-12.txt` prints one whole experiment.
