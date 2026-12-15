# PESU embedded firmware course: lab code

Code for the lab experiments, sorted by kit. Config steps (SysConfig / `.ioc` / Linux) and the expected result for every
experiment are in [`EXAM_ALL_CODES.md`](EXAM_ALL_CODES.md) (same content with a sidebar: `EXAM_ALL_CODES.html`).

**Marks:** MANUAL = code run in class (from the lab manuals), REPO = own class file, NEW = written for revision,
compiles clean but **not run on a board**.

## `c2000/` LAUNCHXL-F280049C (Code Composer Studio + SysConfig)

| # | Experiment | File | Mark |
|---|---|---|---|
| 1 | LED blink | `01_led_blink.c` | MANUAL |
| 2 | Key debounce (and plain push button) | `02_key_debounce.c`, `02b_push_button.c` | MANUAL |
| 3 | ADC without interrupt | `03_adc_without_interrupt.c` | MANUAL |
| 4 | ADC with interrupt | `04_adc_with_interrupt.c` | MANUAL |
| 5 | Modbus RTU | `05_modbus_rtu.c` | MANUAL |
| 6 | Timer | `06_timer.c` | MANUAL |
| 7 | PWM | `07_pwm.c` | MANUAL |
| 8 | SCI ASCII | `08_sci_ascii.c` | MANUAL |
| 9 | SCI FIFO, blocking / non-blocking | `09_sci_fifo.c`, `09b_sci_fifo_blocking_nonblocking.c` | MANUAL, NEW |
| 10 | ePWM dead band, chopper, phase shift | `10a_epwm_deadband.c`, `10b_epwm_chopper.c`, `10c_epwm_phaseshift.c` | NEW |
| 11 | FreeRTOS multitasking | `11_freertos_multitasking.c` | MANUAL |
| 12 | RTC over I2C (DS3231) | `12_rtc_i2c_ds3231.c` | MANUAL |
| 13 | Temperature RTD (MAX31865, SPI) | `13_temp_rtd.c` | REPO |
| 14 | Watchdog | `14_watchdog.c`, `14b_watchdog_simple.c` | REPO, NEW |
| 15-18 | DAC triangle, sine, ramp, staircase | `15-18_dac_waveforms.c` (pick with `#define WAVE`) | MANUAL |

## `stm32/` NUCLEO-F767ZI (STM32CubeIDE)

These files hold the application part of `main.c`; the rest is generated from the `.ioc`.

| # | Experiment | File | Mark |
|---|---|---|---|
| 1 | LED, push button | `01_led_blink.c`, `01b_push_button.c` | MANUAL |
| 2 | PWM | `02_pwm.c` | MANUAL |
| 3 | SCI / UART | `03_uart.c` | MANUAL |
| 4 | ADC | `04_adc.c` | REPO (tidied) |
| 5 | FreeRTOS multitasking | `05_freertos_multitasking.c` | MANUAL |
| 6 | Actuator DAC (GP8403, I2C, 0-10 V) | `06_actuator_dac_gp8403.c` | REPO |
| 7 | RTC over I2C (DS3231) | `07_rtc_i2c_ds3231.c` | NEW |
| 8 | Hardware interrupt, push button | `08_interrupt_push_button.c` | REPO |
| 9-12 | DAC triangle, sine, ramp, staircase | `09-12_dac_waveforms.c` (pick with `#define WAVE`) | MANUAL |

## `STM32MP135/` MPU (Linux, Python)

`led.py`, `gtk.py`, `mqtt_pub.py`, `mqtt_sub.py`, `snap7.py`, `pymodbus.py`. On the board, do **not** save a script as
`pymodbus.py` or `snap7.py`: Python then imports the script instead of the library. Wi-Fi setup steps are in
`EXAM_ALL_CODES.md` (M1).

## `can/` CAN training kit (STM32F103C8, 500 kbit/s)

| Folder | What | Mark |
|---|---|---|
| `frontlight/` | Front light node, ID 0x106, light on PB4 (`main.c`, `can.ioc`) | MANUAL |
| `master/` | Master with UART: wiper, lights, front and back lock (`main.c`, `CAN_UART.ioc`). The `.ioc` has CAN prescaler 16 (125 kbit/s): set it to **4** to talk to the 500 kbit/s nodes | REPO (class project) |
| `door/` | Door / lock node, ID 0x103 front, 0x104 back (`main.c`, `CAN_frontdoor.ioc`) | REPO |

The gear node is in `stm32f103/can_gear/`.

## `motor/` Motor training kit (STM32F405RG, BLDC)

| Folder | What | Mark |
|---|---|---|
| `speed_sixstep/` | Six-step drive with Hall sensors, open-loop speed profile 500 to 2000 rpm (`main.c`, `motor_speed_auto.ioc`) | REPO (class project) |
| `direction/` | `direction_changes.c`: what changes in the six-step program to reverse the motor. `hall_direction_detect.c`: read the direction from the Hall order | MANUAL, NEW |
| `svpwm_vf/` | Open-loop V/f speed control with SVPWM, same `.ioc` as `speed_sixstep/` | NEW |

The closed-loop version (six-step + PI) is in `stm32f405/motor_pid/`.

## Older class folders

`F280049C/`, `STM32F767ZI/`, `stm32f103/`, `stm32f405/`, `without_ide/`, `lab_manuals/` are kept as they were.
`F280049C/noconfig_main.c` does not build on the F28004x (`SysCtl_setEPWMClockDivider` does not exist there);
use `c2000/10a_epwm_deadband.c` instead.
