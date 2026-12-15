# PESU Firmware Lab Exam: every code + how to set up the config

Made 16 Dec 2026 for the exam on 17 Dec 2026. Order = your exam list. For each experiment:
**Config** (what to click in SysConfig / the .ioc) → **Steps** → **Code** → **What you should see**.

**Code files:** folders `c2000/`, `stm/`, `mpu/`, `can/`, `motor/`. Each has one small file per experiment (`led.c`, `adc.c`, `pwm.c`, ...) and one `main.c` (`main.py` for the MPU) with all of them, picked with `EXP`.

**Where the code comes from (so you know how far to trust it)**

| Mark | Meaning |
|---|---|
| MANUAL | Taken from your own lab manuals (`lab/manuals/`), the code you ran in class |
| REPO | Your own file in this repo or CubeIDE workspace |
| NEW | Not in the manuals. Written now and **compile-checked** (TI `cl2000` for C2000, `arm-none-eabi-gcc` for STM32) but **not run on a board**. Try it once in the lab before the exam if you can |

The indentation of MANUAL code was rebuilt automatically (the manual text had lost it); the statements are unchanged.

**If you only have 2 hours:** read section 0 (config), then for each experiment read the Config table and type the code once. Formulas and viva answers are in `EXAM_CRAM_1-16.md` and `REVISION_PLAN.md`.

## Contents

- [0. How to set up the config file](#config)
- **[1. C2000 (LAUNCHXL-F280049C, Code Composer Studio)](#c2000)**
  - [C1 LED blink](#c1)
  - [C2 Key debounce (+ push button)](#c2)
  - [C3 ADC without interrupt](#c3)
  - [C4 ADC with interrupt](#c4)
  - [C5 Modbus RTU](#c5)
  - [C6 Timer](#c6)
  - [C7 PWM](#c7)
  - [C8 SCI ASCII](#c8)
  - [C9 SCI FIFO, blocking / non-blocking](#c9)
  - [C10 ePWM dead band, chopper, phase shift](#c10)
  - [C11 FreeRTOS multitasking](#c11)
  - [C12 RTC over I2C (DS3231)](#c12)
  - [C13 Temperature RTD (MAX31865, SPI)](#c13)
  - [C14 Watchdog](#c14)
  - [C15 DAC triangle](#c15)
  - [C16 DAC sinusoidal](#c16)
  - [C17 DAC ramp](#c17)
  - [C18 DAC staircase](#c18)
- **[2. STM32 Nucleo-F767ZI (STM32CubeIDE)](#stm32)**
  - [S1 LED + push button](#s1)
  - [S2 PWM](#s2)
  - [S3 SCI / UART](#s3)
  - [S4 ADC](#s4)
  - [S5 FreeRTOS multitasking](#s5)
  - [S6 Actuator DAC (GP8403, I2C)](#s6)
  - [S7 RTC over I2C (DS3231)](#s7)
  - [S8 Hardware interrupt, push button](#s8)
  - [S9 DAC triangle](#s9)
  - [S10 DAC sinusoidal](#s10)
  - [S11 DAC ramp](#s11)
  - [S12 DAC staircase](#s12)
- **[3. MPU: STM32MP135 (Linux, Python)](#mpu)**
  - [M1 Wi-Fi config (wlan)](#m1)
  - [M2 GTK](#m2)
  - [M3 MQTT](#m3)
  - [M4 Snap7](#m4)
  - [M5 LED blink](#m5)
  - [M6 pymodbus](#m6)
- **[4. CAN training kit (STM32F103C8)](#can)**
  - [N1 CAN front light](#n1)
  - [N2 CAN master (wiper, lights, locks)](#n2)
- **[5. Motor training kit (STM32F405RG, BLDC)](#motor)**
  - [K1 Direction using Hall sensors](#k1)
  - [K2 Open-loop V/f with SVPWM (speed)](#k2)

<a id="config"></a>

## 0. How to set up the config file (read this first)

### 0.1 C2000 (LAUNCHXL-F280049C): Code Composer Studio + SysConfig (`.syscfg`)

1. **Project:** File → New → Create New CCS Project (or import the lab start project `lab_f28004x_launchpad`). Target `TMS320F280049C`, connection `XDS110 USB Debug Probe`.
2. **Open the config:** double-click `lab_f28004x_launchpad.syscfg` in the project. The left panel lists the modules (ADC, CPUTIMER, DAC, EPWM, GPIO, I2C, SCI, SPI, WATCHDOG, FREERTOS, and the board components LED / SWITCH).
3. **Add a module:** click the **(+)** beside it. One instance appears on the right.
4. **Set the name.** The instance name becomes the prefix of the macros in the generated `board.h`:

   | Name you type | Macros you use in code |
   |---|---|
   | `adc` | `adc_BASE`, `adc_RESULT_BASE`, `adc_SOC0` |
   | `mySCI0` | `mySCI0_BASE` |
   | `EPWM` | `EPWM_BASE` |
   | `TIMER` | `TIMER_BASE` |
   | `DAC0` | `DAC0_BASE` |

   **Most common exam error:** `xxx_BASE undefined` = the name in the code and the name in SysConfig are different. Fix one of them.
5. **Pick the pins:** set **Use Hardware** (for example `SCIA [GPIO28/GPIO29] XDS`, `I2CA BP`, `SPIA BP`, `LED5`) or check the pin in the **PinMux** section at the bottom.
6. **Save (Ctrl+S).** The build regenerates `board.c` / `board.h`. The `< >` button (top right) shows the generated code, useful to see the exact macro names.
7. **main code always starts with:**
   ```c
   Device_init();        // clock 100 MHz, watchdog off
   Device_initGPIO();    // unlock the pins
   Board_init();         // everything you set in SysConfig
   EINT; ERTM;           // only needed when interrupts are used
   ```
   With interrupts also call `Interrupt_initModule(); Interrupt_initVectorTable();` before `Board_init()`.
8. **Build** (hammer) → **Debug** (bug icon) → **Resume** (F8). Watch variables: add them in **Expressions** and turn on **Continuous Refresh**.
9. `Device_init()` gives SYSCLK = 100 MHz. LSPCLK (SCI, SPI) = 25 MHz. LaunchPad LEDs are **active low**: GPIO23 red (LED4), GPIO34 green (LED5).

### 0.2 STM32 Nucleo-F767ZI: STM32CubeIDE + `.ioc`

1. **Project:** File → New → STM32 Project → **Board Selector** → `NUCLEO-F767ZI` → Next → name → Finish → "Initialize all peripherals with their default Mode?" **Yes**. (This gives LD1 PB0, LD2 PB7, LD3 PB14, button PC13, USART3 on PD8/PD9 = ST-LINK COM port.)
2. **Open the `.ioc`** (Pinout & Configuration tab). Left list: System Core (GPIO, NVIC, RCC, SYS), Analog (ADC1, DAC), Timers (TIM1…), Connectivity (I2C1, USART3, CAN), Middleware (FREERTOS).
3. **Turn on a peripheral:** click it in the left list and set its Mode, **or** click a pin on the chip picture and choose the function (for example PA4 → `DAC_OUT1`, PA3 → `ADC1_IN3`, PE9 → `TIM1_CH1`).
4. **Parameters:** the "Parameter Settings" tab below (prescaler, period, baud rate…). Interrupts: the "NVIC Settings" tab → tick the interrupt.
5. **Clock:** Clock Configuration tab. Type the HCLK you want (96 MHz in the manual) and press Enter; CubeMX solves the PLL (HSE 8 MHz bypass → /M 4 → ×N 96 → /P 2).
6. **Save (Ctrl+S)** → "Generate Code? Yes". CubeMX writes `main.c` with `HAL_Init(); SystemClock_Config(); MX_GPIO_Init(); MX_xxx_Init();`.
7. **Type your code only between `/* USER CODE BEGIN x */` and `/* USER CODE END x */`.** Anything outside is deleted at the next Generate Code.

   | Block | What goes there |
   |---|---|
   | `Includes` | `#include <stdio.h>` … |
   | `PV` | global variables |
   | `0` | your functions, `_write()` for printf |
   | `2` | run-once code after the init calls |
   | `WHILE` / `3` | the loop body |
   | `4` | callbacks (`HAL_GPIO_EXTI_Callback`, `HAL_UART_RxCpltCallback`) |
8. **Build** (hammer) → **Run** or **Debug**. Watch variables in **Live Expressions**. Serial output: any terminal on the ST-LINK COM port, 115200 8-N-1.
9. printf with `%f` prints nothing until you tick Project → Properties → C/C++ Build → Settings → MCU Settings → **Use float with printf**.
10. FreeRTOS: set SYS → **Timebase Source = TIM6** (not SysTick), or CubeMX warns and HAL_Delay can hang.

### 0.3 STM32MP135 (MPU, Linux)

1. Power the board, connect the USB console: `minicom -D /dev/ttyACM0 -b 115200` (Windows: PuTTY on the COM port, 115200). Login `root`.
2. Or over the network: `ssh root@<board ip>` (find the ip with `ip addr`).
3. There is no config file to generate. You write a Python file on the board (`vi led.py` or `nano led.py`) and run `python3 led.py`. Stop with Ctrl+C.
4. **Never name your file like the library it imports** (`pymodbus.py`, `snap7.py`, `gpiod.py`, `paho.py`): Python then imports your own file and fails with `ImportError`. Use `modbus_test.py`, `plc_read.py`, `led.py`.

### 0.4 CAN kit (STM32F103C8) and motor kit (STM32F405RG)

Same CubeIDE flow as 0.2, but start from **MCU/MPU Selector** (type `STM32F103C8` or `STM32F405RG`), not the Board Selector, so nothing is pre-configured:
- **SYS → Debug = Serial Wire** (always, or you cannot flash a second time and PB4 stays a JTAG pin).
- **RCC → HSE = Crystal/Ceramic Resonator**, then set the clock (F103: 72 MHz, APB1 36 MHz; F405: 80 MHz).
- Then the peripheral tables given in each experiment.

<a id="c2000"></a>

## 1. C2000 (LAUNCHXL-F280049C, Code Composer Studio)

<a id="c1"></a>

### C1. LED blink (MANUAL A Exp 1: LEDBLINK)

**Aim**

To configure a general-purpose input/output pin of the Texas Instruments TMS320F280049C as a push-pull digital output using SysConfig and the C2000Ware Driverlib API, and to drive the on-board LED on GPIO 34 in a continuous ON/OFF pattern with a two-second half-period generated by a calibrated blocking software delay. The exercise establishes the base project structure — device initialisation, SysConfig board initialisation, pad configuration and direction control — that every subsequent experiment in this manual reuses.

**Config**

| SysConfig Item | Value |
| :-: | :-: |
| Module | /driverlib/board_components/led |
| Instance name | LED |
| Hardware binding | system.deviceData.board.components.LED5 |
| GPIO instance name | LED_ |
| Pin-mux solution | boosterpack2.52 (GPIO 34) |
| Pin type | Push-pull output, no internal pull-up |

The LED is added as a SysConfig board component, which generates the pin-mux and the Board_init() call inside board.c. The application then addresses the pin through its raw GPIO number. DEVICE_DELAY_US() is a calibrated assembly loop derived from the configured SYSCLK of 100 MHz.

**Steps**

1. Project setup: Open Code Composer Studio and create the project targeting the TMS320F280049C with the C2000Ware Driverlib and SysConfig support packages enabled.

2. SysConfig setup: Open lab_f28004x_launchpad.syscfg, add an LED board component, rename the instance to LED and bind it to board component LED5. Save the file and confirm that board.c and board.h are regenerated without conflicts.

3. Source implementation: In lab_main.c call Board_init(), Device_init() and Device_initGPIO(); configure the pad and direction of GPIO 34, then enter an endless loop that drives the pin low for 2 s and high for 2 s.

4. Build: Build the project and confirm zero errors and zero warnings.

5. Flash and verify: Connect the LaunchPad over micro-USB, launch the debug session, load the program, press Resume and observe the LED.

**Code**

```c
//IMMANUELDAVID GTE-FD-01
// LED BLINKING LAB 1
#include "driverlib.h"
#include "device.h"
#include "board.h"
//PIN Define
#define LED 34U

//main
void main(void)
{
    Board_init();
    Device_init();
    Device_initGPIO();
    //LED INIT
    GPIO_setPadConfig(LED, GPIO_PIN_TYPE_STD);
    GPIO_setDirectionMode(LED, GPIO_DIR_MODE_OUT);
    //loop
    while (1)
    {
        //LED ON
        GPIO_writePin(LED, 0);
        DEVICE_DELAY_US(2000000);
        //LED OFF
        GPIO_writePin(LED, 1);
        DEVICE_DELAY_US(2000000);
    }
}

// End of File
```

**What you should see**

Blink pattern: The LED illuminates for 2.0 s and extinguishes for 2.0 s, giving a 4.0 s full period (0.25 Hz).

Logic polarity: GPIO_writePin(LED, 0) illuminates the LED and GPIO_writePin(LED, 1) extinguishes it, confirming the active-low LED wiring of the LaunchPad.

CPU behaviour: The CPU remains inside the DEVICE_DELAY_US() loop for the entire interval, which is the limitation that Experiment 7 removes with hardware timers and Experiment 11 removes with an RTOS scheduler.

---

<a id="c2"></a>

### C2. Key debounce (MANUAL A Exp 6: KEY_DEBOUNCE)

**Aim**

To eliminate the false triggering caused by mechanical contact bounce on a push-button input of the TMS320F280049C by implementing a software debounce algorithm based on cumulative hold-time validation. The input on GPIO 12 is sampled at a fixed 10 ms interval; the green LED (GPIO 34) acknowledges a valid press, and once the key has been held continuously for the full 5-second validation window the red LED (GPIO 23) is asserted to signal a confirmed long-press event. Releasing the key resets the accumulator, so transient bounce pulses can never accumulate to the threshold.

**Algorithm and State Behaviour**

| Input state | Accumulator condition | Green LED (GPIO 34) | Red LED (GPIO 23) | Action on cnt |
| :-: | :-: | :-: | :-: | :-: |
| Released | — | OFF (pin = 1) | OFF (pin = 1) | cnt = 0 (reset) |
| Pressed | cnt ≤ 5 000 000 (held \< 5 s) | ON (pin = 0) | unchanged | cnt += 10 000 per 10 ms |
| Pressed | cnt \> 5 000 000 (held ≥ 5 s) | OFF (pin = 1) | ON (pin = 0) | held at threshold |

**Config**

This project uses no SysConfig peripheral modules — the board file carries only the device and package selection. All three pins are configured directly in application code with GPIO_setPadConfig() and GPIO_setDirectionMode(), which keeps the debounce logic self-contained and portable to any pin assignment.

| Item | Value |
| :-: | :-: |
| Board / device | LAUNCHXL-F280049C, TMS320F280049C, package 100PZ |
| Input pin | GPIO 12 — standard digital input, active low |
| Green LED | GPIO 34 — standard push-pull output (press acknowledge) |
| Red LED | GPIO 23 — standard push-pull output (validated long press) |
| Sampling interval | 10 ms per accumulator step, 2 ms outer loop delay |
| Validation threshold | cnt \> 5 000 000 µs, that is a 5-second continuous hold |

**Steps**

1. Project setup: Open the KEY_DEBOUNCE project targeting the TMS320F280049C.

2. Pin definitions: Define input as 12U, green as 34U and red as 23U at the head of the source file.

3. GPIO configuration: Configure GPIO 12 as a standard digital input and GPIO 34 and GPIO 23 as standard push-pull outputs.

4. Initial state: Drive both LEDs on for one second as a power-on lamp test, then initialise the accumulator cnt to zero.

5. Debounce loop: On every iteration read and invert the input. While the key is held and cnt has not reached 5 000 000, illuminate the green LED and add 10 000 to cnt with a 10 ms delay. Once the threshold is exceeded, extinguish the green LED and illuminate the red LED. If the key is released, extinguish both LEDs and clear cnt.

6. Build, flash and verify: Build with zero errors, flash the target, then test with a brief tap (must produce no red LED) and with a sustained 5-second press (must produce the red LED).

**Code**

```c
// AUTHOR: IMMANUEL DAVID
// REF: GTE-FD-01
// PROJECT: KEY DEBOUNCE
#include "driverlib.h"
#include "device.h"
#include "board.h"
#define input 12U
#define green 34U
#define red 23U

//
// Main
//
void main(void)
{
    Device_init();
    Device_initGPIO();
    Board_init();
    GPIO_setPadConfig(input, GPIO_PIN_TYPE_STD);
    GPIO_setDirectionMode(input, GPIO_DIR_MODE_IN);
    GPIO_setPadConfig(green, GPIO_PIN_TYPE_STD);
    GPIO_setDirectionMode(green, GPIO_DIR_MODE_OUT);
    GPIO_setPadConfig(red, GPIO_PIN_TYPE_STD);
    GPIO_setDirectionMode(red, GPIO_DIR_MODE_OUT);
    GPIO_writePin(green, 0);
    GPIO_writePin(red, 0);
    DEVICE_DELAY_US(1000000);
    uint32_t cnt = 0;
    while (1)
    {
        uint32_t state = (GPIO_readPin(input) ^ 1);
        if (state == 1)
        {
            if (cnt <= 5000000)
            {
                GPIO_writePin(green, 0);
                cnt += 10000;
                DEVICE_DELAY_US(10000);
            }
            else
            {
                GPIO_writePin(green, 1);
                GPIO_writePin(red, 0);
                DEVICE_DELAY_US(10000);
            }
        }
        else
        {
            GPIO_writePin(red, 1);
            GPIO_writePin(green, 1);
            cnt = 0;
        }
        DEVICE_DELAY_US(2000);
    }
}

//
// End of File
//
```

**What you should see**

Power-on lamp test: Both LEDs illuminate for approximately 1 second immediately after reset, confirming that both output pins are functional.

Short tap or contact bounce: A tap lasting a few tens of milliseconds briefly illuminates the green LED, and the accumulator is reset the moment the contact opens. The red LED never illuminates — the bounce transients are rejected.

Sustained press below threshold: Holding the key illuminates the green LED continuously while cnt accumulates towards 5 000 000.

Validated long press: After approximately 5 seconds of continuous hold, the green LED extinguishes and the red LED illuminates, signalling a confirmed, debounced long-press event.

Release: Releasing the key extinguishes both LEDs and clears the accumulator, so the next press starts a fresh validation window.

#### C2b. Push button without debounce, shows the problem (MANUAL A Exp 2: PUSH_BUTTON)

**Config**

| SysConfig Item | Value |
| :-: | :-: |
| LED component | Board component instance supplying RED_LED_GPIO (digital push-pull output) |
| SWITCH component | Board component instance supplying SWITCH0_GPIO (digital input) |
| Generated symbols | RED_LED_GPIO and SWITCH0_GPIO declared in board.h |
| Initialisation | Pin-mux and pad setup performed inside the generated Board_init() |

**Code**

```c
// AUTHOR: IMMANUEL DAVID
// REF: GTE-FD-01
// PROJECT: PUSH BUTTON LAB 2
#include "driverlib.h"
#include "device.h"
#include "board.h"
//Declaration
int push = 0;
int check(void);

//main
void main(void)
{
    Board_init();
    Device_init();
    Device_initGPIO();
    while (1)
    {
        check();
        if (push % 2)
        {
            GPIO_togglePin(RED_LED_GPIO);
            DEVICE_DELAY_US(1000000);
        }
        else
        {
            GPIO_writePin(RED_LED_GPIO, 1);
            DEVICE_DELAY_US(1000000);
        }
    }
}

int check(void)
{
    DEVICE_DELAY_US(100);
    if (GPIO_readPin(SWITCH0_GPIO))
    {
        push = push + 1;
    }
    return push;
}

// End of File
```

**What you should see**

Odd press count: The red LED toggles once per second, producing a continuous 0.5 Hz blink.

Even press count: The red LED is held in its off state.

Counter behaviour: The Expressions window shows push advancing as the button is operated. Because no debounce is applied, a single physical press advances the counter by more than one, so the LED mode may not alternate reliably on every press — this is the intended teaching point of the experiment.

---

<a id="c3"></a>

### C3. ADC without interrupt (MANUAL A Exp 3: ADC_WITHOUT_INT)

**Aim**

To configure the on-chip 12-bit Analog-to-Digital Converter (ADCA) of the TMS320F280049C using SysConfig and the C2000Ware Driverlib API, and to acquire a digitised sample using the open-loop software-delay method: a software-triggered Start of Conversion (SOC0) followed by a calibrated blocking delay long enough for the conversion to complete, after which the result register is read directly. The digitised count is verified at both ends of the input range, 0 V and 3.3 V.

**Config**

| SysConfig Item | Value |
| :-: | :-: |
| Module / instance | /driverlib/adc.js — ADCA, instance name adc |
| Resolution / mode | 12-bit, single-ended (VREFLO = 0 V, VREFHI = 3.3 V) |
| SOC0 trigger | Software trigger (ADC_forceSOC) |
| ADC interrupt | Not enabled in this experiment |
| Quantisation | 4096 levels, counts 0 to 4095; 1 LSB ≈ 0.806 mV |

**Steps**

1. Project setup: Open the ADC_WITHOUT_INT project targeting the TMS320F280049C.

2. SysConfig setup: Add the ADCA instance named adc. Configure SOC0 for software triggering. Do not enable or bind any ADC interrupt line.

3. Driverlib implementation: In main(), trigger the conversion with ADC_forceSOC(adc_BASE, adc_SOC0), wait with DEVICE_DELAY_US(20), and store the value returned by ADC_readResult(adc_RESULT_BASE, adc_SOC0) into the local variable a.

4. Build and debug: Build with zero errors, launch the CCS debug perspective, add the variable a to the Expressions window, and apply 0 V and then 3.3 V to the ADC input.

**Code**

```c
// AUTHOR: IMMANUEL DAVID
// REF: GTE-FD-01
// PROJECT: ADC without INTRUPT
#include "driverlib.h"
#include "device.h"
#include "board.h"

//main
void main(void)
{
    //init
    Device_init();
    Device_initGPIO();
    Board_init();
    EINT;
    ERTM;
    while (1)
    {
        //start ADC
        ADC_forceSOC(adc_BASE, adc_SOC0);
        //wait for ADC complete
        DEVICE_DELAY_US(20);
        //reading ADC data
        uint16_t res = ADC_readResult(adc_RESULT_BASE, adc_SOC0);
        //storing to variable to see in debug
        uint16_t a = res;
        DEVICE_DELAY_US(20000);
    }
}

//
// End of File
//
```

**What you should see**

Ground input (0 V): The variable a should read 0 counts, the bottom of the conversion range.

Reference rail (3.3 V): The variable a should read 4095 counts, the top of the conversion range.

Update rate: The outer 20 ms delay makes the watch variable refresh about fifty times per second, which is comfortable to observe in the debugger.

---

<a id="c4"></a>

### C4. ADC with interrupt (EOC flag) (MANUAL A Exp 4: ADC_WITH_INT)

**Aim**

To configure the 12-bit ADCA of the TMS320F280049C so that ADC Interrupt 1 (ADCINT1) is asserted at the End of Conversion of SOC0, to synchronise the result read against that hardware flag instead of a software delay, and to convert the raw count into a physical voltage across the 0 V to 3.3 V input range. The result is compared against the software-delay method of Experiment 3.

**Config**

| SysConfig Item | Value |
| :-: | :-: |
| Module / instance | /driverlib/adc.js — ADCA, instance name adc |
| Clock prescaler | /2.0 (ADCCLK = SYSCLK / 2 = 50 MHz) |
| SOC0 trigger | Software trigger (ADC_forceSOC) |
| ADC interrupt | ADC Interrupt 1 (ADCINT1) enabled |
| Interrupt source | SOC0 End of Conversion (EOC0) |
| Voltage conversion | Voltage = ((float)rawval / 4095.0f) × 3.3f |

**Steps**

1. Project setup: Open the ADC_WITH_INT project targeting the TMS320F280049C LaunchPad.

2. SysConfig interrupt linkage: Configure ADCA (instance adc) with a clock prescaler of /2.0. Under SOC Configurations set SOC0 to software triggering. Under ADC INT Configurations enable ADC Interrupt 1 (ADCINT1) with SOC0 selected as the End-of-Conversion source.

3. Synchronisation logic: In ADC_readRaw(), trigger the conversion with ADC_forceSOC(), wait on ADC_getInterruptStatus(adc_BASE, ADC_INT_NUMBER1), clear the flag with ADC_clearInterruptStatus() and return ADC_readResult().

4. Voltage computation: Implement ADC_tovoltage(rawval) returning ((float)rawval / 4095.0f) \* 3.3f, and store the results in the volatile variables rawval and voltage.

5. Build, flash and monitor: Build with zero errors, flash the target, add rawval and voltage to the Expressions window and verify at 0 V and 3.3 V.

**Code**

```c
// AUTHOR: IMMANUEL DAVID
// REF: GTE-FD-01
// PROJECT: ADC with INTRUPT
#include "driverlib.h"
#include "device.h"
#include "board.h"
//declaration
volatile uint32_t rawval = 0;
volatile float voltage = 0.0;
volatile uint32_t ADC_value = 0;

//ADC read function
uint16_t ADC_readRaw(void)
{
    ADC_forceSOC(adc_BASE, adc_SOC0);
    while (((ADC_getInterruptStatus(adc_BASE, ADC_INT_NUMBER1)) == FALSE))
        ;
    ADC_clearInterruptStatus(adc_BASE, ADC_INT_NUMBER1);
    uint16_t res = ADC_readResult(adc_RESULT_BASE, adc_SOC0);
    return res;
}

//voltage calculation function
float ADC_tovoltage(uint16_t rawval)
{
    return ((float)rawval / 4095.0f) * 3.3f;
}

//main function
void main(void)
{
    Device_init();
    Device_initGPIO();
    Board_init();
    EINT;
    ERTM;
    while (1)
    {
        rawval = ADC_readRaw();
        voltage = ADC_tovoltage(rawval);
        DEVICE_DELAY_US(100000);
        int a = rawval;
        float b = voltage;
    }
}

// End of File
```

**What you should see**

Ground input (0 V): rawval near 0 counts and voltage near 0.000 V, limited only by the noise floor of the converter.

Reference rail (3.3 V): rawval = 4095 counts and voltage = 3.300 V.

Determinism: Because the read is gated by the hardware End-of-Conversion flag, the value is guaranteed settled on every pass; no result depends on the accuracy of a software delay.

---

<a id="c5"></a>

### C5. Modbus RTU master (MANUAL A Exp 10: MODBUS)

**Aim**

To implement a Modbus RTU master on the TMS320F280049C using the libmodbus port supplied with C2000Ware, communicating with a sixteen-channel relay module over the SCI serial link at 9600 baud. The master alternately writes two complementary coil patterns at five-second intervals using function code 0x0F (Write Multiple Coils), reads the coil states back using function code 0x01 (Read Coils), and logs the read-back values over a second, independent SCI channel used as a diagnostic console.

**Config**

| SysConfig Item | relay_cntl (logging) | modbus (protocol link) |
| :-: | :-: | :-: |
| Module | /driverlib/sci.js | /driverlib/sci.js |
| Use Hardware | SCIA BP | SCIB BP |
| Baud rate (requested) | 115200 | 9600 |
| Baud rate (actual) | 115741 — 0.47 % error | 9586 — −0.146 % error |
| Word length / stop / parity | 8 / 1 / No parity | 8 / 1 / No parity |
| Use loopback mode | Disabled | Disabled |
| Use interrupt | Disabled | Disabled |
| Use FIFO | Enabled | Enabled |
| Use case | ALL | ALL |

Two independent SCI instances are used so that diagnostic traffic never touches the Modbus wire. Mixing the two on one link would corrupt the RTU framing, because arbitrary log text violates the silence-based frame delimiting rule.

**Steps**

1. Project setup: Open the MODBUS project targeting the TMS320F280049C and confirm that the libmodbus library folder is included in the build path.

2. SysConfig SCI setup: Add two SCI instances. Name the first relay_cntl bound to SCIA BP at 115200 baud for logging, and the second modbus bound to SCIB BP at 9600 baud for the protocol link. Enable the FIFO and disable interrupts on both.

3. Initialisation: In main() call Device_init(), Device_initGPIO() and Board_init(), then LOGGING_Init(relay_cntl_BASE) and modbus_SCI_init(modbus_BASE) before invoking test().

4. Context creation: Create the RTU context with modbus_new_rtu("SCIC", 9600, 'N', 8, 1), enable debug output, set the response timeout to 2 seconds, open the connection with modbus_connect() and select slave address 1 with modbus_set_slave(ctx, 1).

5. Coil write and read-back loop: Write the even pattern to sixteen coils, wait 5 seconds, write the odd pattern, wait 5 seconds, then read the sixteen coils back and log each value before the next iteration.

6. Wiring: Connect the Modbus SCI pins to the relay module through the RS-485 transceiver, observing A/B polarity and a common ground, and confirm that the module is configured for slave address 1 at 9600 baud, 8-N-1.

7. Build, flash and verify: Build with zero errors, flash the target, open the terminal emulator on the logging channel and observe both the relay actuation and the logged coil states.

**Code**

```c
// AUTHOR: IMMANUEL DAVID
// REF: GTE-FD-01
// PROJECT: MODBUS RTU RELAY CONTROL
#include "driverlib.h"
#include "device.h"
#include "board.h"
#include <errno.h>
#include "libraries/libmodbus/modbus.h"
#include "libraries/libmodbus/logging.h"
int test();

void main(void)
{
    Device_init();
    Device_initGPIO();
    Board_init();
    LOGGING_Init(relay_cntl_BASE);
    modbus_SCI_init(modbus_BASE);
    test();
}

int test()
{
    modbus_t *ctx;
    uint8_t tab_bits[32];
    int rc;
    int i;
    ctx = modbus_new_rtu("SCIC", 9600, 'N', 8, 1);
    if (ctx == NULL)
    {
        LOGE("Unable to create the libmodbus context\n");
        return -1;
    }
    modbus_set_debug(ctx, TRUE);
    modbus_set_response_timeout(ctx, 2, 0);
    if (modbus_connect(ctx) == -1)
    {
        LOGE("Connection failed: %s\n", modbus_strerror(errno));
        modbus_free(ctx);
        return -1;
    }
    modbus_set_slave(ctx, 1);
    while (1)
    {
        uint8_t even_bits[] = {0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1};
        uint8_t odd_bits[] = {1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0};
        modbus_write_bits(ctx, 0, 16, even_bits);
        DEVICE_DELAY_US(5000000);
        modbus_write_bits(ctx, 0, 16, odd_bits);
        DEVICE_DELAY_US(5000000);
        uint8_t dest[16];
        if (modbus_read_bits(ctx, 0, 16, dest) == -1)
        {
            LOGE("Cannot read coils");
        }
        else
        {
            int i;
            for (i = 0; i < 16; i++)
            {
                LOGI("Coil %d=%d\n", i, dest[i]);
            }
        }
        DEVICE_DELAY_US(5000000);
    }
    modbus_close(ctx);
    modbus_free(ctx);
    return 0;
}

// End of File
```

**What you should see**

Relay actuation: The sixteen relays adopt the alternating even pattern for 5 seconds, then the complementary odd pattern for 5 seconds, repeating indefinitely. Each transition is audible as a bank of simultaneous relay clicks and visible on the channel indicator LEDs.

Read-back log: After each pair of writes the diagnostic console prints sixteen lines of the form Coil 0=1, Coil 1=0, Coil 2=1 … reflecting the pattern most recently written.

Protocol debug trace: Because modbus_set_debug(ctx, TRUE) is enabled, libmodbus additionally prints the raw hexadecimal request and response frames, allowing the slave address, function code, data payload and CRC to be inspected directly.

Error paths: If the slave is absent, mis-addressed or set to a different baud rate, the read-back fails and Cannot read coils is logged, or the initial modbus_connect() reports a connection failure with the decoded errno string.

---

<a id="c6"></a>

### C6. CPU timers (MANUAL A Exp 7: TIMER)

**Aim**

To configure, initialise and operate two independent 32-bit hardware CPU timers (CPUTimer0 and CPUTimer1) on the TMS320F280049C using SysConfig and C2000Ware Driverlib, and thereby to achieve non-blocking, multi-rate task execution. CPUTimer0 is configured for a 2-second overflow period and CPUTimer1 for a 4-second overflow period; their overflow flags are polled in the main loop to toggle the red LED (GPIO 23) and the green LED (GPIO 34) respectively, without any blocking software delay.

**Config**

| SysConfig Item | CPUTimer0 | CPUTimer1 |
| :-: | :-: | :-: |
| Instance name | TIMER | TIMER1 |
| Timer base | CPUTIMER0_BASE | CPUTIMER1_BASE |
| Emulation mode | CPUTIMER_EMULATIONMODE_RUNFREE | CPUTIMER_EMULATIONMODE_RUNFREE |
| Prescaler | 9999 | 19999 |
| Period | 19999 | 19999 |
| Resulting overflow period | 2.0 s | 4.0 s |

The overflow period follows T = (Period + 1) × (Prescaler + 1) / SYSCLK with SYSCLK = 100 MHz. For CPUTimer0 this gives 20 000 × 10 000 / 100 × 10⁶ = 2.0 s, and for CPUTimer1 20 000 × 20 000 / 100 × 10⁶ = 4.0 s. Run-free emulation mode keeps both timers counting while the CPU is halted at a breakpoint.

**Steps**

1. Project setup: Open the TIMER project targeting the TMS320F280049C.

2. SysConfig timer setup: Add two CPUTIMER instances. Name the first TIMER (CPUTIMER0_BASE, prescaler 9999, period 19999) and the second TIMER1 (CPUTIMER1_BASE, prescaler 19999, period 19999). Set both to run-free emulation mode.

3. GPIO configuration: Configure GPIO 23 (red) and GPIO 34 (green) as standard push-pull outputs.

4. Start the timers: Call CPUTimer_startTimer(TIMER_BASE) and CPUTimer_startTimer(TIMER1_BASE), then set the initial LED states.

5. Polling loop: In the endless loop, test each timer overflow status in turn; on a set flag, clear it and toggle the corresponding LED.

6. Build, flash and verify: Build with zero errors, flash the target and time the two blink rates with a stopwatch or a logic analyser.

**Code**

```c
// AUTHOR: IMMANUEL DAVID
// REF: GTE-FD-01
// PROJECT: DUAL CPU TIMER
#include "driverlib.h"
#include "device.h"
#include "board.h"
#include "cputimer.h"

// Main
void main(void)
{
    Device_init();
    Device_initGPIO();
    Board_init();
    //GREEN LED INIT
    GPIO_setPadConfig(34U, GPIO_PIN_TYPE_STD);
    GPIO_setDirectionMode(34U, GPIO_DIR_MODE_OUT);
    //RED LED INIT
    GPIO_setPadConfig(23U, GPIO_PIN_TYPE_STD);
    GPIO_setDirectionMode(23U, GPIO_DIR_MODE_OUT);
    //SRATING TIMER
    CPUTimer_startTimer(TIMER_BASE);
    CPUTimer_startTimer(TIMER1_BASE);
    //SETTING BOTH LED GLOW
    GPIO_writePin(34U, 1);
    GPIO_writePin(23U, 0);
    while (1)
    {
        //2sec for RED LED
        if (CPUTimer_getTimerOverflowStatus(TIMER_BASE))
        {
            CPUTimer_clearOverflowFlag(TIMER_BASE);
            GPIO_togglePin(23U);
        }
        //4sec for GREEN LED
        if (CPUTimer_getTimerOverflowStatus(TIMER1_BASE))
        {
            CPUTimer_clearOverflowFlag(TIMER1_BASE);
            GPIO_togglePin(34U);
        }
    }
}

// End of File
```

**What you should see**

Red LED (GPIO 23): Changes state exactly every 2.0 s on CPUTimer0 overflow, giving a 4.0 s full blink cycle (0.25 Hz).

Green LED (GPIO 34): Changes state exactly every 4.0 s on CPUTimer1 overflow, giving an 8.0 s full blink cycle (0.125 Hz).

Phase relationship: Every second toggle of the red LED coincides with a toggle of the green LED, confirming zero relative drift between the two independent hardware timers.

CPU availability: Unlike Experiment 1, the CPU is never blocked. The main loop remains free to perform other work between overflow events.

---

<a id="c7"></a>

### C7. PWM (ePWM) (MANUAL A Exp 5: EPWM)

**Aim**

To configure, initialise and generate a symmetric centre-aligned pulse-width-modulated waveform using the Enhanced Pulse Width Modulator 6 (EPWM6) peripheral of the TMS320F280049C. The exercise covers configuration of the Time-Base submodule in up-down count mode, definition of the Counter-Compare A register through SysConfig, dynamic modification of the compare value from application code through the Driverlib API, and measurement of the resulting waveform on the output pin with a digital storage oscilloscope.

**Config**

| SysConfig Item | Value | Effect |
| :-: | :-: | :-: |
| Module / instance | EPWM6, instance name EPWM | Time-base clocked from SYSCLK = 100 MHz |
| High-speed clock divider | /2 | TBCLK = SYSCLK / (HSPCLKDIV × CLKDIV) = 50 MHz |
| Clock divider | /1 | — |
| Time-base period (TBPRD) | 5000 | f_PWM = TBCLK / (2 × TBPRD) = 5.0 kHz (T = 200 µs) |
| Counter mode | Up-down count mode | Symmetric triangular carrier, centre-aligned PWM |
| Counter-compare A (default) | 2500, shadow load enabled | Glitch-free updates at the period boundary |
| Action qualifier | Set EPWM6A high on the CMPA up-count match; clear low on the CMPA down-count match | Compare ratio CMPA / TBPRD fixes the transition point |
| Runtime CMPA (application) | 1000 | CMPA / TBPRD = 1000 / 5000 = 20 % |

**Steps**

1. Project setup: Open the ePWM project targeting the TMS320F280049C.

2. Time-base configuration: In lab_f28004x_launchpad.syscfg add an EPWM instance (EPWM6, named EPWM); set the high-speed clock divider to /2, the clock divider to /1, the period to 5000 and the counter mode to up-down count.

3. Compare and action-qualifier configuration: Set the default CMPA to 2500 with shadow loading enabled, and configure the action qualifier to set EPWM6A high on the CMPA up-count event and clear it low on the CMPA down-count event.

4. Source implementation: In main() call Device_init(), Device_initGPIO() and Board_init(), then set the runtime compare value with EPWM_setCounterCompareValue(EPWM_BASE, EPWM_COUNTER_COMPARE_A, 1000).

5. Build, flash and probe: Build with zero errors, start the debug session, load and run the program, then probe the EPWM6A pin with the oscilloscope and record frequency, period, high time and duty cycle.

**Code**

```c
// AUTHOR: IMMANUEL DAVID
// REF: GTE-FD-01
// PROJECT: ePWM LAB
#include "driverlib.h"
#include "device.h"
#include "board.h"

// Main
void main(void)
{
    //init
    Device_init();
    Device_initGPIO();
    Board_init();
    //STARTING PWM
    EPWM_setCounterCompareValue(EPWM_BASE, EPWM_COUNTER_COMPARE_A, 1000);
}

// End of File
```

**What you should see**

PWM frequency: Exactly 5.0 kHz (period T = 200 µs), derived from TBCLK = 50 MHz and TBPRD = 5000 in up-down count mode.

Compare ratio: CMPA / TBPRD = 1000 / 5000 = 20 %, which places the compare match at 20 % of the ramp. The action-qualifier polarity then decides which side of that match is the active-high segment, so the pin is high for either 20 % or 80 % of the period.

Pulse widths: The two segments measure 40 µs and 160 µs out of the 200 µs period.

Signal amplitude: 3.3 V CMOS logic levels on the EPWM6A pin.

---

<a id="c8"></a>

### C8. SCI: send ASCII text (MANUAL A Exp 8: SCI)

**Aim**

To configure the Serial Communication Interface (SCI) peripheral of the TMS320F280049C through SysConfig and to transmit an ASCII character string over the asynchronous serial link at regular two-second intervals, so that the message can be received and displayed on a host terminal emulator. The exercise covers SCI instantiation and pin-mux in SysConfig, the C2000 16-bit character storage convention, and the blocking transmit API SCI_writeCharArray().

**Config**

| SysConfig Item | Value |
| :-: | :-: |
| Module / instance | /driverlib/sci.js — instance name MSCI0 |
| Hardware binding | BoosterPack site 1 → SCI sub-component |
| Peripheral solution | SCIB |
| RX pin | boosterpack1.3 |
| TX pin | boosterpack1.4 |
| Baud rate (requested) | 115200 |
| Baud rate (actual) | 115741 — 0.47 % error |
| Frame format | 8 data bits, no parity, 1 stop bit (8-N-1) |
| Interrupts / FIFO | Interrupts disabled (polled transmit); FIFO enabled |

**Steps**

1. Project setup: Open the SCI project targeting the TMS320F280049C.

2. SysConfig SCI setup: Add an SCI instance, name it MSCI0 and bind it to the SCI sub-component of BoosterPack site 1. Confirm that the solver assigns SCIB with RX on boosterpack1.3 and TX on boosterpack1.4, and set the baud rate to 115200.

3. Source implementation: Call Device_init(), Device_initGPIO() and Board_init(); declare char arr[] = "hello world!"; and, in the endless loop, call SCI_writeCharArray(MSCI0_BASE, (uint16_t \*)arr, sizeof(arr)) followed by a 2-second delay.

4. Physical connection: Wire the SCI TX and RX pins to the USB-to-UART bridge, observing the TX-to-RX cross-over and a common ground reference.

5. Terminal setup: Open the terminal emulator on the corresponding COM port at 115200 baud with the 8-N-1 frame format.

6. Build, flash and verify: Build with zero errors, flash the target, run the program and observe the received text in the terminal window.

**Code**

```c
// AUTHOR: IMMANUEL DAVID
// REF: GTE-FD-01
// PROJECT: SCI SERIAL TRANSMISSION
#include "stdio.h"
#include "string.h"
#include "driverlib.h"
#include "device.h"
#include "board.h"

void main(void)
{
    Device_init();
    Device_initGPIO();
    Board_init();
    char arr[] = "hello world!";
    while (1)
    {
        SCI_writeCharArray(MSCI0_BASE, (uint16_t *)arr, sizeof(arr));
        DEVICE_DELAY_US(2000000);
    }
}

// End of File
```

**What you should see**

Terminal output: The string hello world! appears in the host terminal window once every 2 seconds, repeating indefinitely.

Line behaviour: Because no carriage return or line feed is transmitted, successive messages are concatenated on a single line until the terminal wraps.

Electrical observation: Probing the TX pin with an oscilloscope shows 3.3 V CMOS asynchronous frames in bursts, with a quiet idle-high line for the 2-second interval between bursts.

**Tip:** to see the text on the LaunchPad's own USB COM port (no extra USB-UART adapter), set **Use Hardware = SCIA [GPIO28/GPIO29] XDS** as in C12. The name in the code must then match the instance name (`MSCI0_BASE`).

---

<a id="c9"></a>

### C9. SCI with FIFO (MANUAL A Exp 9: SCI_FIFO)

**Aim**

To configure the Serial Communication Interface of the TMS320F280049C with its transmit and receive FIFOs enabled, and to implement a bidirectional echo terminal: the device announces itself on reset, then blocks on a single received character, formats it into a response string with snprintf() and transmits that string back to the host. The exercise contrasts the FIFO and non-FIFO blocking read APIs and shows how the hardware FIFO absorbs incoming characters while the application is busy.

**Config**

| SysConfig Item | Value |
| :-: | :-: |
| Module / instance | /driverlib/sci.js — instance name MSCI0 |
| Use Hardware | SCIB BP (BoosterPack SCI site) |
| Baud rate (requested) | 115200 |
| Baud rate (actual) | 115741 — 0.47 % error |
| Word length | 8 |
| Stop mode | 1 |
| Parity mode | No parity |
| Use loopback mode | Disabled |
| Use interrupt | Disabled — the application blocks on the read instead |
| Use FIFO | Enabled |
| Use case | ALL |

**Steps**

1. Project setup: Open the SCI_FIFO project targeting the TMS320F280049C.

2. SysConfig SCI setup: Add an SCI instance named MSCI0 bound to SCIB BP, set the baud rate to 115200 with 8 data bits, no parity and one stop bit, tick Use FIFO and leave Use Interrupt unticked. Save to regenerate board.c and board.h.

3. Announce on reset: After the initialisation calls, transmit the banner string "HI" with SCI_writeCharArray() so that the link can be verified before any input is sent.

4. Blocking read: In the endless loop call SCI_readCharBlockingNonFIFO(mySCI0_BASE) to wait for one character. The FIFO variant SCI_readCharBlockingFIFO() is retained as a commented alternative.

5. Format and echo: Format the received character into the local buffer with snprintf(buf, sizeof(buf), "recv:%c\\n", a) and transmit strlen(buf) words back with SCI_writeCharArray().

6. Build, flash and verify: Build with zero errors, flash the target, open the terminal emulator on the corresponding COM port and type characters one at a time.

**Code**

```c
// AUTHOR: IMMANUEL DAVID
// REF: GTE-FD-01
// PROJECT: SCI WITH FIFO
#include "driverlib.h"
#include "device.h"
#include "board.h"
#include <stdio.h>
#include <string.h>

//
void main(void)
{
    Device_init();
    Device_initGPIO();
    Board_init();
    char arr[] = "HI\n";
    SCI_writeCharArray(mySCI0_BASE, (uint16_t *)arr, sizeof(arr));
    char buf[20];
    while (1)
    {
        //uint16_t a = SCI_readCharBlockingFIFO(mySCI0_BASE);
        uint16_t a = SCI_readCharBlockingNonFIFO(mySCI0_BASE);
        snprintf(buf, sizeof(buf), "recv:%c\n", a);
        SCI_writeCharArray(mySCI0_BASE, (uint16_t *)buf, strlen(buf));
        DEVICE_DELAY_US(5000000);
    }
}

// End of File
```

**What you should see**

Banner: On reset the terminal shows HI followed by a newline, confirming that the transmit path and the baud rate are correct.

Echo response: Each character typed in the terminal is answered with a line of the form recv:X, where X is the character that was received.

Throttled response rate: Because of the five-second delay after each echo, responses appear at most once every five seconds even if characters are typed faster.

FIFO buffering: Characters typed during the delay are held in the receive FIFO and echoed on subsequent loop iterations instead of being discarded, up to the depth of the FIFO.

**Watch out (from the manual listing):** the SysConfig table says the instance is `MSCI0`, but the code uses `mySCI0_BASE`. They must be the same. Either name the instance `mySCI0`, or write `MSCI0_BASE` in the code.

#### C9b. Blocking and non-blocking read with the FIFO (NEW, compile-checked)

Your note said this one is not in your saved text. Same SysConfig as above (instance `mySCI0`, **Use FIFO = ON**, Use Interrupt = OFF). For the PC terminal over the USB cable use **Use Hardware = SCIA [GPIO28/GPIO29] XDS**.

| Call | Behaviour |
|---|---|
| `SCI_readCharBlockingFIFO(base)` | **Blocking.** Waits inside the call until the RX FIFO has at least 1 character. CPU does nothing else |
| `SCI_readCharBlockingNonFIFO(base)` | **Blocking**, for FIFO off: waits on the RXRDY flag |
| `SCI_readCharNonBlocking(base)` | **Non-blocking.** Returns the RX register at once. Call it only after `SCI_getRxFIFOStatus(base) != SCI_FIFO_RX0` |
| `SCI_writeCharBlockingFIFO(base, c)` | Blocking write: waits while the TX FIFO is full |
| `SCI_writeCharNonBlocking(base, c)` | Non-blocking write: puts the character in at once (lost if the FIFO is full) |
| `SCI_writeCharArray(base, arr, n)` | Blocking write of n characters |

Set `MODE` to 1 or 0 and rebuild. Proof on the board: in blocking mode the LED changes only when you press a key; in non-blocking mode it blinks all the time and the echo still works.

```c
// C2000 SCI FIFO: BLOCKING and NON-BLOCKING read  (LAUNCHXL-F280049C)
// SysConfig: SCI instance "mySCI0", SCIA on GPIO28/GPIO29 (XDS110 COM port),
//            115200 8-N-1, Use FIFO = ON, Use Interrupt = OFF.
// Terminal: 115200 8-N-1. Type characters: each comes back as "recv:x".
//
// MODE 1 = blocking    : CPU waits inside the read call, the LED is frozen.
// MODE 0 = non-blocking: CPU reads only if a character is waiting, the LED keeps blinking.

#include "driverlib.h"
#include "device.h"
#include "board.h"
#include <stdio.h>
#include <string.h>

#define MODE  0                 // 1 = blocking, 0 = non-blocking
#define LED   34U               // on-board LED, active low

static void sendText(const char *s)
{
    // C28x char is 16 bits wide, so a char array is already a uint16_t array
    SCI_writeCharArray(mySCI0_BASE, (const uint16_t *)s, strlen(s));
}

void main(void)
{
    char     buf[20];
    uint16_t rx;
    uint32_t loops = 0;

    Device_init();
    Device_initGPIO();
    Board_init();

    GPIO_setPadConfig(LED, GPIO_PIN_TYPE_STD);
    GPIO_setDirectionMode(LED, GPIO_DIR_MODE_OUT);

    sendText("SCI FIFO ready\r\n");

    while(1)
    {
#if MODE == 1
        // ---------- BLOCKING ----------
        // Waits here until at least one character is in the RX FIFO.
        rx = SCI_readCharBlockingFIFO(mySCI0_BASE);
        snprintf(buf, sizeof(buf), "recv:%c\r\n", rx);
        sendText(buf);
        GPIO_togglePin(LED);    // toggles only when a key is pressed
#else
        // ---------- NON-BLOCKING ----------
        // Look at the RX FIFO level first; read only when it is not empty.
        if(SCI_getRxFIFOStatus(mySCI0_BASE) != SCI_FIFO_RX0)
        {
            rx = SCI_readCharNonBlocking(mySCI0_BASE);
            snprintf(buf, sizeof(buf), "recv:%c\r\n", rx);
            sendText(buf);
        }

        // The CPU is free to do other work between characters
        DEVICE_DELAY_US(1000);
        if(++loops >= 500U)     // about every 0.5 s
        {
            loops = 0;
            GPIO_togglePin(LED);
        }
#endif
    }
}
```

---

<a id="c10"></a>

### C10. ePWM dead band, chopper, phase shift (NEW, compile-checked)

Not in the manuals. In class these were the TI examples (`epwm_ex8_deadband`, `epwm_ex10_chopper`, `epwm_ex3_synchronization`), which are **all SysConfig, with an almost empty main**. Both ways are given: (A) the SysConfig settings, (B) a main that sets everything in code and needs an empty SysConfig.

Numbers used everywhere: SYSCLK 100 MHz, HSPCLKDIV /2, CLKDIV /1 → **TBCLK = 50 MHz (20 ns per count)**.

#### (A) SysConfig way: main is the same for all three

```c
#include "driverlib.h"
#include "device.h"
#include "board.h"

void main(void)
{
    Device_init();
    Device_initGPIO();
    Interrupt_initModule();
    Interrupt_initVectorTable();

    SysCtl_disablePeripheral(SYSCTL_PERIPH_CLK_TBCLKSYNC);   // freeze the ePWM clocks
    Board_init();                                            // SysConfig ePWM setup
    SysCtl_enablePeripheral(SYSCTL_PERIPH_CLK_TBCLKSYNC);    // start all ePWMs together

    EINT;
    ERTM;
    while(1) { NOP; }
}
```

In the `.syscfg`: **(+) EPWM**, then fill these sections of the instance.

**Common part (do this for every ePWM instance)**

| Section | Field | Value |
|---|---|---|
| (top) | Name / Use Hardware | `myEPWM1`, EPWM1 (pins GPIO0 = A, GPIO1 = B) |
| Time Base | Time Base Clock Divider | /1 |
| Time Base | High Speed Clock Divider | /2 |
| Time Base | Time Base Period | 5000 |
| Time Base | Counter Mode | Up-down count |
| Counter Compare | CMPA | 2500 (50 %) |
| Action Qualifier → ePWMxA | "counter equals CMPA, counting up" | Set output high |
| Action Qualifier → ePWMxA | "counter equals CMPA, counting down" | Set output low |

Result so far: 50 MHz / (2 × 5000) = **5 kHz, 50 %** on ePWM1A.

**Dead band: add to the common part**

| Section: Dead-Band | Value |
|---|---|
| Rising Edge Delay Input / Falling Edge Delay Input | ePWMA / ePWMA |
| Enable Rising Edge Delay | ticked, Rising Edge Delay Value = **50** |
| Enable Falling Edge Delay | ticked, Falling Edge Delay Value = **50** |
| Rising Edge Delay Polarity | Active high |
| Falling Edge Delay Polarity | **Active low** (this inverts B = complementary pair) |

Dead time = 50 × 20 ns = **1 µs** on each edge. Scope A and B together: B is the inverse of A and both are low for 1 µs at every change. (Both active high = "AH"; RED high + FED low = "AHC", the one used for a half bridge; swap the polarities for "ALC".)

**Chopper: add to the common part**

| Section: PWM Chopper | Value | Meaning |
|---|---|---|
| Use Chopper | ticked | |
| Chopper Frequency | SYSCLK/8 ÷ 8 (value 7) | 12.5 MHz / 8 = **1.5625 MHz** carrier |
| Chopper Duty | 4/8 (value 3) | carrier duty (n+1)/8 = **50 %** |
| Chopper First Pulse Width | 16 × SYSCLK/8 (value 15) | first pulse (n+1) × 80 ns = **1.28 µs** |

The HIGH part of the 5 kHz PWM is now filled with a fast carrier. The wide first pulse gives a hard turn-on, the chopped rest keeps a pulse transformer from saturating. Zoom the scope to about 1 µs/div to see the carrier.

**Phase shift: two instances**

| Instance | Section: Time Base | Value |
|---|---|---|
| `myEPWM1` (master) | Counter Mode / Period / CMPA | Up count / 4999 / 2500 → 10 kHz |
| | Sync Out Pulse | Counter equals zero |
| | Enable Phase Shift Load | **not** ticked |
| `myEPWM2` (slave, EPWM2, GPIO2) | same period, mode and CMPA | |
| | Enable Phase Shift Load | **ticked** |
| | Phase Shift Value | **3750** for a 90° lag |

AQ for both: output high on counter = zero, low on CMPA up. Phase rule (up-count): the slave counter is loaded with TBPHS when the master is at zero, so the slave is **ahead** by TBPHS counts. For a lag of θ: **TBPHS = period × (1 − θ/360)**. 90° → 5000 × 0.75 = 3750 → 25 µs at 10 kHz.

#### (B) Code-only way: empty SysConfig, paste and run

**Dead band**

```c
// C2000 ePWM DEAD BAND  (LAUNCHXL-F280049C)
// ePWM1A = GPIO0 (BoosterPack pin 80), ePWM1B = GPIO1 (BoosterPack pin 79)
// 5 kHz, 50 % duty, complementary pair with 1 us dead time on both edges.
// Works with an EMPTY SysConfig file: everything is set in code.

#include "driverlib.h"
#include "device.h"

// TBCLK = SYSCLK / (HSPCLKDIV x CLKDIV) = 100 MHz / (2 x 1) = 50 MHz  (20 ns per count)
// Up-down count: f = TBCLK / (2 x TBPRD) = 50 MHz / (2 x 5000) = 5 kHz
#define PWM_TBPRD   5000U
#define PWM_CMPA    2500U      // 50 % duty
#define DEAD_COUNTS 50U        // 50 x 20 ns = 1 us  (watch / change in Expressions)

volatile uint16_t deadCounts = DEAD_COUNTS;

void main(void)
{
    Device_init();             // clocks: SYSCLK = 100 MHz, watchdog off
    Device_initGPIO();

    // Pin mux: GPIO0 -> EPWM1A, GPIO1 -> EPWM1B
    GPIO_setPadConfig(0U, GPIO_PIN_TYPE_STD);
    GPIO_setPinConfig(GPIO_0_EPWM1_A);
    GPIO_setPadConfig(1U, GPIO_PIN_TYPE_STD);
    GPIO_setPinConfig(GPIO_1_EPWM1_B);

    // Stop the time-base clock while we configure
    SysCtl_disablePeripheral(SYSCTL_PERIPH_CLK_TBCLKSYNC);

    // ---- Time base: 50 MHz, up-down, period 5000 ----
    EPWM_setClockPrescaler(EPWM1_BASE, EPWM_CLOCK_DIVIDER_1, EPWM_HSCLOCK_DIVIDER_2);
    EPWM_setTimeBasePeriod(EPWM1_BASE, PWM_TBPRD);
    EPWM_setTimeBaseCounter(EPWM1_BASE, 0U);
    EPWM_setTimeBaseCounterMode(EPWM1_BASE, EPWM_COUNTER_MODE_UP_DOWN);

    // ---- Counter compare: duty ----
    EPWM_setCounterCompareValue(EPWM1_BASE, EPWM_COUNTER_COMPARE_A, PWM_CMPA);

    // ---- Action qualifier: A high on CMPA up-count, low on CMPA down-count ----
    EPWM_setActionQualifierAction(EPWM1_BASE, EPWM_AQ_OUTPUT_A,
                                  EPWM_AQ_OUTPUT_HIGH, EPWM_AQ_OUTPUT_ON_TIMEBASE_UP_CMPA);
    EPWM_setActionQualifierAction(EPWM1_BASE, EPWM_AQ_OUTPUT_A,
                                  EPWM_AQ_OUTPUT_LOW, EPWM_AQ_OUTPUT_ON_TIMEBASE_DOWN_CMPA);

    // ---- Dead band: Active High Complementary (AHC) ----
    // Both delays take ePWM1A as input.
    //   A out = ePWM1A with its RISING  edge delayed by RED
    //   B out = INVERTED ePWM1A with its rising edge delayed by FED
    EPWM_setRisingEdgeDeadBandDelayInput(EPWM1_BASE, EPWM_DB_INPUT_EPWMA);
    EPWM_setFallingEdgeDeadBandDelayInput(EPWM1_BASE, EPWM_DB_INPUT_EPWMA);
    EPWM_setDeadBandDelayPolarity(EPWM1_BASE, EPWM_DB_RED, EPWM_DB_POLARITY_ACTIVE_HIGH);
    EPWM_setDeadBandDelayPolarity(EPWM1_BASE, EPWM_DB_FED, EPWM_DB_POLARITY_ACTIVE_LOW);
    EPWM_setDeadBandDelayMode(EPWM1_BASE, EPWM_DB_RED, true);
    EPWM_setDeadBandDelayMode(EPWM1_BASE, EPWM_DB_FED, true);
    EPWM_setRisingEdgeDelayCount(EPWM1_BASE, deadCounts);
    EPWM_setFallingEdgeDelayCount(EPWM1_BASE, deadCounts);

    // Start the time-base clock
    SysCtl_enablePeripheral(SYSCTL_PERIPH_CLK_TBCLKSYNC);

    while(1)
    {
        // Change deadCounts in the Expressions window: the gap moves on the scope
        EPWM_setRisingEdgeDelayCount(EPWM1_BASE, deadCounts);
        EPWM_setFallingEdgeDelayCount(EPWM1_BASE, deadCounts);
        DEVICE_DELAY_US(100000);
    }
}
```

**Chopper**

```c
// C2000 ePWM CHOPPER  (LAUNCHXL-F280049C)
// ePWM1A = GPIO0 (BoosterPack pin 80): 5 kHz, 50 % PWM whose HIGH time is chopped
// by a fast carrier (1.5625 MHz, 50 % duty), with a wider first pulse.
// Works with an EMPTY SysConfig file: everything is set in code.

#include "driverlib.h"
#include "device.h"

#define PWM_TBPRD   5000U      // 50 MHz / (2 x 5000) = 5 kHz (up-down)
#define PWM_CMPA    2500U      // 50 % duty

// Chopper numbers (SYSCLK = 100 MHz, so SYSCLK/8 = 12.5 MHz):
//   carrier frequency = 12.5 MHz / (CHOP_FREQ + 1)   -> 7 gives 1.5625 MHz
//   carrier duty      = (CHOP_DUTY + 1) / 8          -> 3 gives 50 %
//   first pulse width = (CHOP_FIRST + 1) x 80 ns     -> 15 gives 1.28 us
#define CHOP_FREQ   7U         // 0..7
#define CHOP_DUTY   3U         // 0..6
#define CHOP_FIRST  15U        // 0..15

void main(void)
{
    Device_init();
    Device_initGPIO();

    GPIO_setPadConfig(0U, GPIO_PIN_TYPE_STD);
    GPIO_setPinConfig(GPIO_0_EPWM1_A);
    GPIO_setPadConfig(1U, GPIO_PIN_TYPE_STD);
    GPIO_setPinConfig(GPIO_1_EPWM1_B);

    SysCtl_disablePeripheral(SYSCTL_PERIPH_CLK_TBCLKSYNC);

    // ---- Normal PWM first (same as the PWM experiment) ----
    EPWM_setClockPrescaler(EPWM1_BASE, EPWM_CLOCK_DIVIDER_1, EPWM_HSCLOCK_DIVIDER_2);
    EPWM_setTimeBasePeriod(EPWM1_BASE, PWM_TBPRD);
    EPWM_setTimeBaseCounter(EPWM1_BASE, 0U);
    EPWM_setTimeBaseCounterMode(EPWM1_BASE, EPWM_COUNTER_MODE_UP_DOWN);
    EPWM_setCounterCompareValue(EPWM1_BASE, EPWM_COUNTER_COMPARE_A, PWM_CMPA);

    EPWM_setActionQualifierAction(EPWM1_BASE, EPWM_AQ_OUTPUT_A,
                                  EPWM_AQ_OUTPUT_HIGH, EPWM_AQ_OUTPUT_ON_TIMEBASE_UP_CMPA);
    EPWM_setActionQualifierAction(EPWM1_BASE, EPWM_AQ_OUTPUT_A,
                                  EPWM_AQ_OUTPUT_LOW, EPWM_AQ_OUTPUT_ON_TIMEBASE_DOWN_CMPA);
    EPWM_setActionQualifierAction(EPWM1_BASE, EPWM_AQ_OUTPUT_B,
                                  EPWM_AQ_OUTPUT_HIGH, EPWM_AQ_OUTPUT_ON_TIMEBASE_UP_CMPA);
    EPWM_setActionQualifierAction(EPWM1_BASE, EPWM_AQ_OUTPUT_B,
                                  EPWM_AQ_OUTPUT_LOW, EPWM_AQ_OUTPUT_ON_TIMEBASE_DOWN_CMPA);

    // ---- PWM chopper submodule ----
    EPWM_setChopperFreq(EPWM1_BASE, CHOP_FREQ);
    EPWM_setChopperDutyCycle(EPWM1_BASE, CHOP_DUTY);
    EPWM_setChopperFirstPulseWidth(EPWM1_BASE, CHOP_FIRST);
    EPWM_enableChopper(EPWM1_BASE);

    SysCtl_enablePeripheral(SYSCTL_PERIPH_CLK_TBCLKSYNC);

    while(1)
    {
        NOP;                   // the hardware does everything
    }
}
```

**Phase shift**

```c
// C2000 ePWM PHASE SHIFT  (LAUNCHXL-F280049C)
// ePWM1 = MASTER -> ePWM1A on GPIO0 (BoosterPack pin 80)
// ePWM2 = SLAVE  -> ePWM2A on GPIO2 (BoosterPack pin 76), lags ePWM1 by phaseDeg degrees
// Both 10 kHz, 50 % duty, up-count. Works with an EMPTY SysConfig file.
// Change phaseDeg in the Expressions window while running: ePWM2 moves on the scope.

#include "driverlib.h"
#include "device.h"

// TBCLK = SYSCLK / (HSPCLKDIV x CLKDIV) = 100 MHz / (2 x 1) = 50 MHz
// Up-count: f = TBCLK / (TBPRD + 1) = 50 MHz / 5000 = 10 kHz
#define PERIOD_COUNTS  5000U
#define PWM_TBPRD      (PERIOD_COUNTS - 1U)
#define PWM_CMPA       (PERIOD_COUNTS / 2U)     // 50 %

volatile uint16_t phaseDeg   = 90U;             // wanted lag of ePWM2, 0..359
volatile uint16_t tbphsValue = 0U;              // what went into TBPHS
static   uint16_t appliedDeg = 0xFFFFU;

static void initEPWM(uint32_t base);
static void setSlavePhase(uint16_t deg);

void main(void)
{
    Device_init();
    Device_initGPIO();

    GPIO_setPadConfig(0U, GPIO_PIN_TYPE_STD);
    GPIO_setPinConfig(GPIO_0_EPWM1_A);
    GPIO_setPadConfig(2U, GPIO_PIN_TYPE_STD);
    GPIO_setPinConfig(GPIO_2_EPWM2_A);

    // Freeze all ePWM counters so both start at the same instant
    SysCtl_disablePeripheral(SYSCTL_PERIPH_CLK_TBCLKSYNC);

    initEPWM(EPWM1_BASE);
    initEPWM(EPWM2_BASE);

    // MASTER: ignores sync input, sends SYNCOUT each time its counter is zero
    EPWM_disablePhaseShiftLoad(EPWM1_BASE);
    EPWM_setSyncOutPulseMode(EPWM1_BASE, EPWM_SYNC_OUT_PULSE_ON_COUNTER_ZERO);

    // SLAVE: on every sync pulse its counter is loaded with TBPHS
    EPWM_enablePhaseShiftLoad(EPWM2_BASE);
    setSlavePhase(phaseDeg);

    SysCtl_enablePeripheral(SYSCTL_PERIPH_CLK_TBCLKSYNC);

    while(1)
    {
        if(phaseDeg != appliedDeg)
        {
            setSlavePhase(phaseDeg);
        }
    }
}

// Same frequency, duty and action for both modules
static void initEPWM(uint32_t base)
{
    EPWM_setClockPrescaler(base, EPWM_CLOCK_DIVIDER_1, EPWM_HSCLOCK_DIVIDER_2);
    EPWM_setTimeBasePeriod(base, PWM_TBPRD);
    EPWM_setTimeBaseCounter(base, 0U);
    EPWM_setTimeBaseCounterMode(base, EPWM_COUNTER_MODE_UP);

    EPWM_setCounterCompareValue(base, EPWM_COUNTER_COMPARE_A, PWM_CMPA);

    // A goes HIGH at counter = 0, LOW at counter = CMPA
    EPWM_setActionQualifierAction(base, EPWM_AQ_OUTPUT_A,
                                  EPWM_AQ_OUTPUT_HIGH, EPWM_AQ_OUTPUT_ON_TIMEBASE_ZERO);
    EPWM_setActionQualifierAction(base, EPWM_AQ_OUTPUT_A,
                                  EPWM_AQ_OUTPUT_LOW, EPWM_AQ_OUTPUT_ON_TIMEBASE_UP_CMPA);
}

// At each master zero the slave counter jumps to TBPHS, so the slave is
// AHEAD by TBPHS counts. To make it LAG by N counts: TBPHS = PERIOD - N.
// 90 deg: N = 5000 x 90 / 360 = 1250 -> TBPHS = 3750 -> 25 us lag at 10 kHz
static void setSlavePhase(uint16_t deg)
{
    uint32_t lag = ((uint32_t)PERIOD_COUNTS * (uint32_t)(deg % 360U)) / 360U;
    uint16_t tbphs = (uint16_t)((PERIOD_COUNTS - lag) % PERIOD_COUNTS);

    EPWM_setPhaseShift(EPWM2_BASE, tbphs);

    tbphsValue = tbphs;
    appliedDeg = deg;
}
```

Note: `c2000/old/noconfig.c` in this repo (your older phase-shift file) does **not build** for the F280049C: it calls `SysCtl_setEPWMClockDivider()`, which this chip does not have (on F28004x the ePWM clock is SYSCLK itself). The version above is the same idea with that fixed.

**Viva in one line each**
- Dead band: delay between turning one switch of a leg off and the other on, so both never conduct together (shoot-through).
- RED / FED: rising-edge delay / falling-edge delay, counted in TBCLK cycles.
- Chopper: a high-frequency carrier ANDed with the PWM, used to drive gates through a pulse transformer.
- Phase shift: SYNCOUT of the master loads TBPHS into the slave counter. Used in interleaved converters and phase-shifted full bridges.

---

<a id="c11"></a>

### C11. FreeRTOS multitasking (MANUAL A Exp 11: RTOS)

**Aim**

To create two concurrent FreeRTOS tasks on the TMS320F280049C through the SysConfig FreeRTOS configuration tool, to give them different priorities and different periods, and to make the resulting scheduling behaviour directly visible on the two on-board LEDs. Both tasks use vTaskDelayUntil() so that they wake on a fixed absolute schedule rather than a relative one, which removes the cumulative drift that a plain vTaskDelay() would introduce.

**Config**

| Kernel Parameter | Value |
| :-: | :-: |
| FreeRTOS instance | myFREERTOS0 |
| Start scheduler after initialization | Enabled |
| CPU clock | 100 000 000 Hz |
| Tick rate | 1000 Hz (1 ms tick) |
| Max priorities | 16 |
| Minimal stack size | 128 words |
| Max task name length | 16 |
| Queue registry size | 10 |
| Task notification array entries | 3 |
| Use preemption | Enabled |
| Use time slicing | Enabled |
| Use task notifications | Enabled |
| Heap type / allocation | Heap 4, static and dynamic allocation supported, application-allocated heap |

| Task | Priority | Stack | Allocation | LED | Period |
| :-: | :-: | :-: | :-: | :-: | :-: |
| LED_RedTask | 0 | 128 words | Static (task and TCB buffers) | myBoardLED1_GPIO | 500 ms |
| LED_GreenTask | 1 | 128 words | Static (task and TCB buffers) | myBoardLED0_GPIO | 50 ms |

**Steps**

1. Project setup: Open the RTOS project targeting the TMS320F280049C.

2. Enable FreeRTOS: In lab_f28004x_launchpad.syscfg open the FREERTOS configuration category, add the instance myFREERTOS0 and set the kernel parameters listed in Section 11.3.

3. Create the tasks: Under User Task Configurations add LED_RedTask at priority 0 and LED_GreenTask at priority 1, both with a 128-word stack and static allocation. Save to regenerate c2000_freertos.c and FreeRTOSConfig.h.

4. Configure the LEDs: Add the two GPIO instances myBoardLED0_GPIO and myBoardLED1_GPIO as digital push-pull outputs bound to the on-board user LEDs.

5. Device and interrupt initialisation: In main() call Device_init(), Interrupt_initModule(), Device_initGPIO(), disable interrupts with DINT, clear IER and IFR, call Interrupt_initVectorTable() and Board_init(), then hand control to FreeRTOS_init().

6. Task bodies: Implement each task as an endless loop that captures the tick count once with xTaskGetTickCount(), toggles its LED and then blocks with vTaskDelayUntil() for the required period.

7. Build, flash and observe: Build with zero errors, program the target and watch the two LEDs; optionally capture the two LED pins with a logic analyser to verify the periods.

**Code**

```c
// AUTHOR: IMMANUEL DAVID
// REF: GTE-FD-01
// PROJECT: FREERTOS TWO-TASK LED SCHEDULING
#include "driverlib.h"
#include "device.h"
#include "board.h"
#include "c2000_freertos.h"

//
// Main
//
void main(void)
{
    Device_init();
    Interrupt_initModule();
    Device_initGPIO();
    DINT;
    IER = 0x0000;
    IFR = 0x0000;
    Interrupt_initVectorTable();
    Board_init();
    FreeRTOS_init();
}

void LED_RedTask(void *pvparameters)
{
    (void)pvparameters;
    TickType_t xLastWakeTime = xTaskGetTickCount();
    while (1)
    {
        GPIO_togglePin(myBoardLED1_GPIO);
        vTaskDelayUntil(&xLastWakeTime, pdMS_TO_TICKS(500));
    }
}

void LED_GreenTask(void *pvparameters)
{
    (void)pvparameters;
    TickType_t xLastWakeTime = xTaskGetTickCount();
    while (1)
    {
        GPIO_togglePin(myBoardLED0_GPIO);
        vTaskDelayUntil(&xLastWakeTime, pdMS_TO_TICKS(50));
    }
}

//
// End of File
//
```

**What you should see**

Green LED (LED_GreenTask, priority 1): Toggles every 50 ms, giving a 100 ms full cycle at 10 Hz. At this rate the LED appears to flicker rapidly or, to the eye, to glow at partial brightness.

Red LED (LED_RedTask, priority 0): Toggles every 500 ms, giving a 1 s full cycle at 1 Hz — a clearly visible slow blink.

Priority behaviour: LED_GreenTask holds the higher priority, so whenever both tasks become ready in the same tick the green task runs first. Because both tasks only toggle a pin and then block, neither starves the other and both keep their exact periods.

Absolute scheduling: vTaskDelayUntil() wakes each task at a fixed multiple of its period measured from the captured xLastWakeTime, so the toggle instants do not drift even though the two tasks preempt each other.

---

<a id="c12"></a>

### C12. RTC over I2C (DS3231) (MANUAL A Exp 17: I2C)

**Aim**

To configure the Inter-Integrated Circuit module of the TMS320F280049C as a 100 kHz controller using SysConfig, and to drive a DS3231 real-time clock at slave address 0x68 over that bus. The application first writes a known date and time into the seven timekeeping registers, then reads all seven back once per second, converts each field from binary-coded decimal to binary, formats the result as an ISO-style timestamp and prints it on the serial console. The exercise covers register-pointer addressing, the combined write-then-read transaction that every I2C register device requires, acknowledgement checking, and BCD conversion.

**Config**

| SysConfig Item | Value |
| :-: | :-: |
| Module / instance | /driverlib/i2c.js — instance name i2c |
| Use Hardware | I2CA BP (BoosterPack I2C site) |
| I2C Device Mode | Controller Mode |
| Clock Duty Cycle | Clock duty cycle is 33% |
| Bit Rate | 100000 (100 kHz standard mode) |
| Default I2C Module Clock Frequency | Enabled |
| Initial Mode | Transmitter Mode |
| Bit Count | 8 bits per data byte |
| Data Count | 1 |
| Address Mode | 7-bit address |
| Target Address | 0x0 (set at run time to 0x68) |
| Own Address | 0x0 |
| Loopback Mode | Disabled |
| Use Interrupt | Enabled |
| Register Interrupt Handler | Disabled |
| Enabled Interrupts / FIFO Interrupts | None |
| FIFO Mode | Enabled |
| Transmit FIFO Interrupt Level | Transmit FIFO empty |
| Receive FIFO Interrupt Level | Receive FIFO empty |
| Emulation Mode | If SCL is low, keep it low; if high, stop when the transaction completes |
| Use Case | ALL |

A second SysConfig instance provides the console output. The application prints through SCI_writeCharArray() on mySCI0_BASE, so an SCI instance named mySCI0 is added alongside the I2C instance and bound to the SCI site that the terminal emulator is connected to.

| SysConfig Item | Value |
| :-: | :-: |
| Module / instance | /driverlib/sci.js — instance name mySCI0 |
| Use Hardware | SCIA [GPIO28 / GPIO29] XDS |
| Baud rate (requested) | 115200 |
| Baud rate (actual) | 115741 — 0.47 % error |
| Word Length | 8 |
| Stop Mode | 1 |
| Parity Mode | No parity |
| Use Loopback Mode | Disabled |
| Use Interrupt | Enabled |
| Use FIFO | Enabled |
| Enabled FIFO / Error Interrupts | None |
| Transmit FIFO Interrupt Level | Transmit interrupt empty |
| Receive FIFO Interrupt Level | Receive interrupt empty |
| SCI_RX / SCI_TX | GPIO28_BP / 43 and GPIO29_BP / 44 |
| Use Case | ALL |

**Steps**

1. Project setup: Open the I2C project targeting the TMS320F280049C in Code Composer Studio.

2. SysConfig I2C setup: Add an I2C instance named i2c bound to I2CA BP, set the device mode to Controller, the bit rate to 100000, the duty cycle to 33 %, the bit count to 8 bits per data byte, the address mode to 7-bit and enable the FIFO. Add an SCI instance named mySCI0 on SCIA at 115200 baud, 8-N-1, with the FIFO enabled for the console. Save the file so that board.c and board.h are regenerated.

3. Wiring: Connect the DS3231 SDA and SCL lines to the I2CA BoosterPack pins, supply the module from 3.3 V and join the grounds. Confirm that the pull-up resistors on the breakout are fitted, because the C2000 pins are open-drain and cannot drive the bus high.

4. Set the time: Populate a DS3231_Time structure with the date and time to be loaded — 11 September 2020, 13:30:00, day of week 5 — and call DS3231_SetTime(). The routine converts each field to BCD, prefixes the buffer with register pointer 0x00 and sends all eight bytes in one transaction.

5. Read the time: In the endless loop call DS3231_ReadTime(). The routine first writes the single byte 0x00 to reposition the register pointer, then issues a repeated transaction in receive mode and pops seven bytes out of the receive FIFO.

6. Convert and print: Mask off the control bits in each register, convert from BCD to binary, add 2000 to the year, format the timestamp with snprintf() and transmit it on the SCI console. Repeat once per second using DEVICE_DELAY_US(1000000).

7. Build, flash and verify: Build with zero errors, flash the target, open the terminal emulator and observe the timestamp advancing one second at a time.

**Code**

```c
// AUTHOR: IMMANUEL DAVID
// REF: GTE-FD-01
// PROJECT: I2C — DS3231 REAL-TIME CLOCK
#include "driverlib.h"
#include "device.h"
#include "board.h"
#include <stdio.h>
#include <string.h>
#define DS3231_I2C_ADDR 0x68

typedef struct
{
    uint8_t seconds;
    uint8_t minutes;
    uint8_t hours;
    uint8_t dayOfWeek;
    uint8_t date;
    uint8_t month;
    uint16_t year;
} DS3231_Time;

static inline uint8_t BCDToDec(uint8_t val)
{
    return ((val >> 4) * 10) + (val & 0x0F);
}

static inline uint8_t DecToBCD(uint8_t val)
{
    return ((val / 10) << 4) | (val % 10);
}

static void SCI_print(uint32_t base, const char *str)
{
    SCI_writeCharArray(base, (const uint16_t *const)str, (uint16_t)strlen(str));
}

static bool DS3231_CheckNack(uint32_t base, const char *where)
{
    if (I2C_getStatus(base) & I2C_STS_NO_ACK)
    {
        I2C_clearStatus(base, I2C_STS_NO_ACK);
        SCI_print(mySCI0_BASE, where);
        return true;
    }
    return false;
}

bool DS3231_ReadTime(DS3231_Time *time)
{
    uint8_t rawData[7];
    uint16_t i;
    while (I2C_getStopConditionStatus(i2c_BASE))
    {
    }
    I2C_setSlaveAddress(i2c_BASE, DS3231_I2C_ADDR);
    I2C_setDataCount(i2c_BASE, 1);
    I2C_putData(i2c_BASE, 0x00);
    I2C_setConfig(i2c_BASE, I2C_MASTER_SEND_MODE);
    I2C_sendStartCondition(i2c_BASE);
    I2C_sendStopCondition(i2c_BASE);
    while (I2C_getStopConditionStatus(i2c_BASE))
    {
    }
    if (DS3231_CheckNack(i2c_BASE, "RD ptr NACK\r\n"))
    {
        return false;
    }
    I2C_setDataCount(i2c_BASE, 7);
    I2C_setConfig(i2c_BASE, I2C_MASTER_RECEIVE_MODE);
    I2C_sendStartCondition(i2c_BASE);
    I2C_sendStopCondition(i2c_BASE);
    for (i = 0; i < 7; i++)
    {
        while (I2C_getRxFIFOStatus(i2c_BASE) == I2C_FIFO_RXEMPTY)
        {
        }
        rawData[i] = (uint8_t)I2C_getData(i2c_BASE);
    }
    while (I2C_getStopConditionStatus(i2c_BASE))
    {
    }
    if (DS3231_CheckNack(i2c_BASE, "RD data NACK\r\n"))
    {
        return false;
    }
    time->seconds = BCDToDec(rawData[0] & 0x7F);
    time->minutes = BCDToDec(rawData[1] & 0x7F);
    time->hours = BCDToDec(rawData[2] & 0x3F);
    time->dayOfWeek = BCDToDec(rawData[3] & 0x07);
    time->date = BCDToDec(rawData[4] & 0x3F);
    time->month = BCDToDec(rawData[5] & 0x1F);
    time->year = (uint16_t)BCDToDec(rawData[6]) + 2000;
    return true;
}

bool DS3231_SetTime(DS3231_Time *time)
{
    uint8_t txData[8];
    uint16_t i;
    uint8_t shortYear;
    while (I2C_getStopConditionStatus(i2c_BASE))
    {
    }
    txData[0] = 0x00;
    txData[1] = DecToBCD(time->seconds);
    txData[2] = DecToBCD(time->minutes);
    txData[3] = DecToBCD(time->hours);
    txData[4] = DecToBCD(time->dayOfWeek);
    txData[5] = DecToBCD(time->date);
    txData[6] = DecToBCD(time->month);
    shortYear = (time->year >= 2000) ? (uint8_t)(time->year - 2000)
                                     : (uint8_t)time->year;
    txData[7] = DecToBCD(shortYear);
    I2C_setSlaveAddress(i2c_BASE, DS3231_I2C_ADDR);
    I2C_setDataCount(i2c_BASE, 8);
    for (i = 0; i < 8; i++)
    {
        while (I2C_getTxFIFOStatus(i2c_BASE) == I2C_FIFO_TX16)
        {
        }
        I2C_putData(i2c_BASE, txData[i]);
    }
    I2C_setConfig(i2c_BASE, I2C_MASTER_SEND_MODE);
    I2C_sendStartCondition(i2c_BASE);
    I2C_sendStopCondition(i2c_BASE);
    while (I2C_getStopConditionStatus(i2c_BASE))
    {
    }
    if (DS3231_CheckNack(i2c_BASE, "WR NACK\r\n"))
    {
        return false;
    }
    return true;
}

void main(void)
{
    DS3231_Time now;
    DS3231_Time curr_time;
    char msg[64];
    Device_init();
    Device_initGPIO();
    Board_init();
    curr_time.date = 11;
    curr_time.month = 9;
    curr_time.year = 2020;
    curr_time.hours = 13;
    curr_time.minutes = 30;
    curr_time.seconds = 0;
    curr_time.dayOfWeek = 5;
    SCI_print(mySCI0_BASE, "Setting DS3231 time...\r\n");
    if (DS3231_SetTime(&curr_time))
    {
        SCI_print(mySCI0_BASE, "Set OK!\r\n");
    }
    else
    {
        SCI_print(mySCI0_BASE, "Set FAILED\r\n");
    }
    while (1)
    {
        if (DS3231_ReadTime(&now))
        {
            snprintf(msg, sizeof(msg), "%04u-%02u-%02u %02u:%02u:%02u\r\n",
                     now.year, now.month, now.date,
                     now.hours, now.minutes, now.seconds);
            SCI_print(mySCI0_BASE, msg);
        }
        else
        {
            SCI_print(mySCI0_BASE, "Read FAILED\r\n");
        }
        DEVICE_DELAY_US(1000000);
    }
}

// End of File
```

**What you should see**

Set confirmation: On reset the console shows "Setting DS3231 time..." followed by "Set OK!" once the eight-byte write has been acknowledged.

Timestamp stream: A timestamp of the form 2020-09-11 13:30:00 is printed and then advances by one second on every subsequent line.

Rollover: The minutes field increments and the seconds field returns to 00 after 59, confirming that the BCD-to-binary conversion and the register masks are correct.

Acknowledgement: Every phase of the transaction is acknowledged by the DS3231, so the timestamp stream continues uninterrupted.

---

<a id="c13"></a>

### C13. Temperature with RTD: PT100 + MAX31865 over SPI (REPO: `c2000/rtd.c`)

**Config (SysConfig, from your class screenshot)**

| SysConfig item | Value |
|---|---|
| Module / name | (+) SPI, name `mySPI0` |
| Use Hardware | SPIA BP (BoosterPack SPI site) |
| Mode | SPI controller |
| Transfer Protocol | **Mode 0: polarity 0, phase 0, rising edge without delay** (this is what the MAX31865 calls SPI mode 1) |
| Bit Rate (Hz) | 1000000 |
| Data Width | 8 |
| PTE Polarity | SPIPTE is active low (PTE pin = chip select) |
| Use FIFO | ticked |
| Use Interrupt | not ticked |

**Wiring:** MAX31865 board: VIN → 3.3 V, GND → GND, CLK → SPIA CLK, SDI → SPIA PICO (SIMO), SDO → SPIA POCI (SOMI), CS → SPIA PTE (STE). PT100 on the screw terminals; for a 3-wire RTD the board's 3-wire jumper must be closed (`RTD_3WIRE true` in the code).

**Steps**
1. Add the SPI instance as in the table, save.
2. Paste the code, build, debug, resume.
3. Add `g_rtdRaw`, `g_rtdOhms`, `g_tempC`, `g_fault` to Expressions with Continuous Refresh.

**Code**

```c
#include <stdint.h>
#include <stdbool.h>
#include <math.h>
#include "driverlib.h"
#include "device.h"
#include "board.h"
 
/* ================= User configuration ================= */
#define RTD_SPI_BASE     mySPI0_BASE
 
#define RTD_NOMINAL      100.0f     /* PT100 = 100, PT1000 = 1000            */
#define RTD_RREF         430.0f     /* Adafruit: 430 (PT100), 4300 (PT1000)  */
#define RTD_3WIRE        true       /* false for 2-wire or 4-wire            */
#define FILTER_50HZ      true       /* India mains = 50 Hz                   */
 
/* ================= MAX31865 definitions ================= */
#define REG_CONFIG       0x00U
#define REG_RTDMSB       0x01U
#define REG_HFAULTMSB    0x03U
#define REG_HFAULTLSB    0x04U
#define REG_LFAULTMSB    0x05U
#define REG_LFAULTLSB    0x06U
#define REG_FAULTSTAT    0x07U
 
#define CFG_BIAS         0x80U
#define CFG_MODEAUTO     0x40U
#define CFG_1SHOT        0x20U
#define CFG_3WIRE        0x10U
#define CFG_FAULTSTAT    0x02U
#define CFG_FILT50HZ     0x01U
 
#define FAULT_HIGHTHRESH 0x80U
#define FAULT_LOWTHRESH  0x40U
#define FAULT_REFINLOW   0x20U
#define FAULT_REFINHIGH  0x10U
#define FAULT_RTDINLOW   0x08U
#define FAULT_OVUV       0x04U
 
#define RTD_A            3.9083e-3f
#define RTD_B           -5.775e-7f
 
#define MAX_XFER_BYTES   3U         /* longest transaction: addr + 2 data */
 
/* ================= Watch in CCS Expressions ================= */
volatile uint16_t g_rtdRaw;
volatile float    g_rtdOhms;
volatile float    g_tempC;
volatile uint16_t g_fault;
 
/* ================= Low-level SPI (PTE as CS) ================= */
/*
 * One complete CS-low transaction. All TX bytes are queued in the FIFO
 * back-to-back so PTE stays asserted, then the same number of RX bytes
 * is collected. TX is left-justified (<< 8) for 8-bit characters;
 * RX is right-justified.
 */
static void spiTransaction(const uint16_t *tx, uint16_t *rx, uint16_t n)
{
    uint16_t i;
    uint16_t intState;
 
    SPI_resetRxFIFO(RTD_SPI_BASE);              /* discard stale bytes */
 
    intState = __disable_interrupts();          /* no gaps between bytes */
    for (i = 0U; i < n; i++)
    {
        SPI_writeDataNonBlocking(RTD_SPI_BASE, (tx[i] & 0xFFU) << 8);
    }
    __restore_interrupts(intState);
 
    while ((uint16_t)SPI_getRxFIFOStatus(RTD_SPI_BASE) < n) { }
 
    for (i = 0U; i < n; i++)
    {
        uint16_t v = SPI_readDataNonBlocking(RTD_SPI_BASE) & 0xFFU;
        if (rx != NULL)
        {
            rx[i] = v;
        }
    }
}
 
static void readRegisterN(uint16_t addr, uint16_t *buf, uint16_t n)
{
    uint16_t tx[MAX_XFER_BYTES];
    uint16_t rx[MAX_XFER_BYTES];
    uint16_t i;
 
    tx[0] = addr & 0x7FU;                       /* read: MSB = 0 */
    for (i = 1U; i <= n; i++)
    {
        tx[i] = 0xFFU;                          /* dummy clocks  */
    }
 
    spiTransaction(tx, rx, n + 1U);
 
    for (i = 0U; i < n; i++)
    {
        buf[i] = rx[i + 1U];                    /* rx[0] is junk during addr */
    }
}
 
static uint16_t readRegister8(uint16_t addr)
{
    uint16_t v = 0U;
    readRegisterN(addr, &v, 1U);
    return v;
}
 
static uint16_t readRegister16(uint16_t addr)
{
    uint16_t b[2] = {0U, 0U};
    readRegisterN(addr, b, 2U);
    return (uint16_t)((b[0] << 8) | b[1]);
}
 
static void writeRegister8(uint16_t addr, uint16_t data)
{
    uint16_t tx[2];
    tx[0] = addr | 0x80U;                       /* write: MSB = 1 */
    tx[1] = data & 0xFFU;
    spiTransaction(tx, NULL, 2U);
}
 
static void setConfigBit(uint16_t mask, bool set)
{
    uint16_t t = readRegister8(REG_CONFIG);
    t = set ? (t | mask) : (t & ~mask);
    writeRegister8(REG_CONFIG, t & 0xFFU);
}
 
/* ================= MAX31865 functions ================= */
static void MAX31865_clearFault(void)
{
    uint16_t t = readRegister8(REG_CONFIG);
    t &= ~0x2CU;
    t |= CFG_FAULTSTAT;
    writeRegister8(REG_CONFIG, t & 0xFFU);
}
 
/* Fault-detection cycle options (same as Adafruit max31865_fault_cycle_t).
 * Adafruit's readFault() defaults to FAULT_CYCLE_AUTO, and the example
 * sketch calls it with no argument, so the main loop uses AUTO. */
typedef enum {
    FAULT_CYCLE_NONE = 0,         /* just read FAULTSTAT                  */
    FAULT_CYCLE_AUTO,             /* run automatic open/short detection   */
    FAULT_CYCLE_MANUAL_RUN,
    FAULT_CYCLE_MANUAL_FINISH
} FaultCycle;
 
static uint16_t MAX31865_readFault(FaultCycle cycle)
{
    if (cycle != FAULT_CYCLE_NONE)
    {
        uint16_t cfg = readRegister8(REG_CONFIG) & 0x11U;  /* keep wire + filter bits */
 
        switch (cycle)
        {
            case FAULT_CYCLE_AUTO:
                writeRegister8(REG_CONFIG, cfg | 0x84U);   /* bias on + auto fault detect */
                DEVICE_DELAY_US(1000U);
                break;
            case FAULT_CYCLE_MANUAL_RUN:
                writeRegister8(REG_CONFIG, cfg | 0x88U);
                return 0U;
            case FAULT_CYCLE_MANUAL_FINISH:
                writeRegister8(REG_CONFIG, cfg | 0x8CU);
                return 0U;
            default:
                break;
        }
    }
    return readRegister8(REG_FAULTSTAT);
}
 
static void MAX31865_setThresholds(uint16_t lower, uint16_t upper)
{
    writeRegister8(REG_LFAULTLSB, lower & 0xFFU);
    writeRegister8(REG_LFAULTMSB, lower >> 8);
    writeRegister8(REG_HFAULTLSB, upper & 0xFFU);
    writeRegister8(REG_HFAULTMSB, upper >> 8);
}
 
static void MAX31865_init(void)
{
    /* Make sure FIFO mode is on with no inter-word delay,
       even if SysConfig was left at defaults */
    SPI_enableFIFO(RTD_SPI_BASE);
    SPI_setTxFifoTransmitDelay(RTD_SPI_BASE, 0U);
    SPI_resetTxFIFO(RTD_SPI_BASE);
    SPI_resetRxFIFO(RTD_SPI_BASE);
 
    setConfigBit(CFG_3WIRE, RTD_3WIRE);
    setConfigBit(CFG_BIAS, false);
    setConfigBit(CFG_MODEAUTO, false);
    setConfigBit(CFG_FILT50HZ, FILTER_50HZ);
    MAX31865_setThresholds(0x0000U, 0xFFFFU);
    MAX31865_clearFault();
}
 
/* One-shot conversion, returns 15-bit raw RTD code (blocks ~75 ms) */
static uint16_t MAX31865_readRTD(void)
{
    uint16_t rtd;
 
    MAX31865_clearFault();
    setConfigBit(CFG_BIAS, true);
    DEVICE_DELAY_US(10000U);                    /* bias settle 10 ms  */
 
    setConfigBit(CFG_1SHOT, true);
    DEVICE_DELAY_US(65000U);                    /* conversion 65 ms   */
 
    rtd = readRegister16(REG_RTDMSB);
    setConfigBit(CFG_BIAS, false);              /* reduce self-heating */
 
    return rtd >> 1;                            /* drop fault bit D0  */
}
 
/* Callendar-Van Dusen; polynomial fit below 0 degC */
static float MAX31865_calcTemp(uint16_t raw, float rNominal, float rRef)
{
    float Z1, Z2, Z3, Z4, Rt, temp, rpoly;
 
    Rt = ((float)raw / 32768.0f) * rRef;
 
    Z1 = -RTD_A;
    Z2 = RTD_A * RTD_A - (4.0f * RTD_B);
    Z3 = (4.0f * RTD_B) / rNominal;
    Z4 = 2.0f * RTD_B;
 
    temp = (sqrtf(Z2 + Z3 * Rt) + Z1) / Z4;
    if (temp >= 0.0f)
    {
        return temp;
    }
 
    Rt = (Rt / rNominal) * 100.0f;              /* normalise to 100 ohm */
    rpoly = Rt;
    temp  = -242.02f;
    temp += 2.2228f     * rpoly;  rpoly *= Rt;
    temp += 2.5859e-3f  * rpoly;  rpoly *= Rt;
    temp -= 4.8260e-6f  * rpoly;  rpoly *= Rt;
    temp -= 2.8183e-8f  * rpoly;  rpoly *= Rt;
    temp += 1.5243e-10f * rpoly;
    return temp;
}
 
/* ================= Main ================= */
void main(void)
{
    Device_init();
    Device_initGPIO();
    Interrupt_initModule();
    Interrupt_initVectorTable();
    Board_init();                               /* SysConfig SPI + pins */
    EINT;
    ERTM;
 
    MAX31865_init();
 
    for (;;)
    {
        g_rtdRaw  = MAX31865_readRTD();
        g_rtdOhms = RTD_RREF * ((float)g_rtdRaw / 32768.0f);
        g_tempC   = MAX31865_calcTemp(g_rtdRaw, RTD_NOMINAL, RTD_RREF);
 
        g_fault = MAX31865_readFault(FAULT_CYCLE_AUTO);   /* same as example -> break point */
        if (g_fault != 0U)
        {
            MAX31865_clearFault();
        }
 
        DEVICE_DELAY_US(500000U);               /* ~2 readings/sec */
    }
}
```

**What you should see:** at room temperature `g_rtdRaw` ≈ 8430, `g_rtdOhms` ≈ 110.7, `g_tempC` ≈ 27, `g_fault` = 0 (your class run: 8433 / 110.66 Ω / 27.39 °C). Hold the sensor: the temperature rises. `g_fault` not 0 = sensor wire open or wrong jumper.

**Key formulas:** R = raw / 32768 × Rref (Rref = 430 Ω for PT100). Quick estimate T ≈ (R − 100) / 0.385. The code uses the exact Callendar-Van Dusen equation. C28x SPI sends the top bits of the 16-bit register, so an 8-bit byte is written as `byte << 8`.

---

<a id="c14"></a>

### C14. Watchdog (REPO: `c2000/wdog.c`)

**Config:** no SysConfig settings are needed, everything is done in code (your CCS project only has an empty WATCHDOG instance `myWATCHDOG0`; you can leave the `.syscfg` empty). The code does not include `board.h`.

**Idea:** the watchdog is a counter that resets the chip when it overflows. The program must "service" it before that: write the keys 0x55 then 0xAA to WDKEY. `SysCtl_serviceWatchdog()` does both; in your file the pair `SysCtl_enableWatchdogReset()` (0x55) + `SysCtl_resetWatchdog()` (0xAA) is the same thing in two steps. Here it is put in **interrupt mode**: instead of resetting, it raises the WAKE interrupt, so you can see it fire in the debugger.

**Steps**
1. Paste the code, build, debug.
2. Add `result`, `wakeISRFlag` to Expressions. Put a breakpoint inside `wakeupISR`.
3. Resume. The ISR is hit about 13 ms after `SysCtl_enableWatchdog()` because nothing services the watchdog during the 15 ms delay.

**Code**

```c
#include "driverlib.h"
#include "device.h"

#define PASS 0U
#define FAIL 1U

uint32_t result = FAIL;
bool wakeISRFlag;
__interrupt void wakeupISR(void);
void main(void)
{
    uint16_t failCount;
    Device_init();
    Interrupt_initModule();
    Interrupt_initVectorTable();
    Interrupt_register(INT_WAKE, &wakeupISR);
    wakeISRFlag = false;
    failCount = 0U;
    SysCtl_setWatchdogMode(SYSCTL_WD_MODE_INTERRUPT);
    Interrupt_enable(INT_WAKE);
    EINT;
    ERTM;
    EALLOW;
    SysCtl_enableWatchdogReset();
    SysCtl_resetWatchdog();
    EDIS;
    SysCtl_setWatchdogWindowValue(0x20U);
    SysCtl_enableWatchdog();
    DEVICE_DELAY_US(15000U);
    if(wakeISRFlag != true)
    {
        failCount++;
    }
    wakeISRFlag = false;
    EALLOW;
    SysCtl_enableWatchdogReset();
    SysCtl_resetWatchdog();
    EDIS;
    EALLOW;
    SysCtl_enableWatchdogReset();
    SysCtl_resetWatchdog();
    EDIS;
    DEVICE_DELAY_US(1U);
    if(wakeISRFlag == true)
    {
        failCount++;
    }
    if(failCount != 0U)
    {
        result = FAIL;
    }
    else
    {
        result = PASS;
    }
    while(1);
}
__interrupt void
wakeupISR(void)
{
    wakeISRFlag = true;
    Interrupt_clearACKGroup(INTERRUPT_ACK_GROUP1);
}
```

**What you should see:** the breakpoint in `wakeupISR` is hit: the watchdog fired because nothing serviced it during the 15 ms delay (timeout ≈ 13.1 ms). After that the code services it twice and checks the flag again, then stops in `while(1)`. `result` = 0 means both checks went as the code expects. I could not run this one here, so read `result` on the board: because of the window value 0x20 the second check may also raise the interrupt and give `result` = 1.

#### C14b. Simple version: service it or not (NEW, compile-checked)

Easier to explain in a viva. One `#define` decides whether the loop services the watchdog.

```c
// C2000 WATCHDOG, simple demo  (LAUNCHXL-F280049C, empty SysConfig)
// SERVICE_DOG 1 : the loop services the watchdog -> wakeCount stays 0, LED blinks
// SERVICE_DOG 0 : nobody services it -> WAKE interrupt about every 13 ms, wakeCount climbs

#include "driverlib.h"
#include "device.h"

#define SERVICE_DOG  1
#define LED          34U           // active low

volatile uint32_t wakeCount = 0;   // number of watchdog interrupts
volatile uint32_t loopCount = 0;

__interrupt void wakeupISR(void);

void main(void)
{
    Device_init();                 // Device_init() switches the watchdog OFF
    Device_initGPIO();
    GPIO_setPadConfig(LED, GPIO_PIN_TYPE_STD);
    GPIO_setDirectionMode(LED, GPIO_DIR_MODE_OUT);

    Interrupt_initModule();
    Interrupt_initVectorTable();
    Interrupt_register(INT_WAKE, &wakeupISR);

    // Interrupt instead of reset, so the debugger stays connected.
    // For a real product use SYSCTL_WD_MODE_RESET.
    SysCtl_setWatchdogMode(SYSCTL_WD_MODE_INTERRUPT);
    Interrupt_enable(INT_WAKE);
    EINT;
    ERTM;

    SysCtl_serviceWatchdog();      // start from a full count
    SysCtl_enableWatchdog();       // timeout = 512 x 256 / 10 MHz = 13.1 ms

    while(1)
    {
        loopCount++;
        DEVICE_DELAY_US(5000);     // 5 ms of "work", shorter than the 13.1 ms timeout
#if SERVICE_DOG
        SysCtl_serviceWatchdog();  // writes 0x55 then 0xAA to WDKEY: counter back to 0
#endif
        if((loopCount % 100U) == 0U)
        {
            GPIO_togglePin(LED);
        }
    }
}

__interrupt void wakeupISR(void)
{
    wakeCount++;
    Interrupt_clearACKGroup(INTERRUPT_ACK_GROUP1);   // WAKE is in PIE group 1
}
```

Expressions: `wakeCount`, `loopCount`. With `SERVICE_DOG 1`: `loopCount` climbs, `wakeCount` stays 0, LED blinks about once a second. With `SERVICE_DOG 0`: `wakeCount` climbs (one interrupt per 13.1 ms).

**The lines to know**
- `SysCtl_setWatchdogMode(SYSCTL_WD_MODE_INTERRUPT)`: overflow gives an interrupt (use `SYSCTL_WD_MODE_RESET` for a real reset).
- `Interrupt_register(INT_WAKE, &wakeupISR); Interrupt_enable(INT_WAKE);` the watchdog interrupt is WAKE, PIE group 1, so the ISR ends with `Interrupt_clearACKGroup(INTERRUPT_ACK_GROUP1)`.
- `SysCtl_enableWatchdog()` starts it. Default timeout: 10 MHz INTOSC / 512 / 1 / 256 counts ≈ **13.1 ms**.
- Normal use in a product: call `SysCtl_serviceWatchdog();` once in every pass of the main loop. If the program hangs, the service stops and the chip resets.

---

<a id="c15"></a>

### C15. DAC triangle (MANUAL B Exp 1: DAC_TRIANGLE)

**Aim**

To configure the 12-bit buffered digital-to-analog converter DACA of the Texas Instruments TMS320F280049C through SysConfig and the C2000Ware Driverlib API, and to synthesise a symmetric triangular voltage on the DACA_OUT pin by stepping the DAC shadow register up and down in software at a fixed 25 µs update interval. The exercise introduces the DAC reference, load-mode and shadow-register model that the following three C2000 experiments reuse, and shows how the output frequency follows from the step size and the update interval.

**Config**

| SysConfig Item | Value |
| :-: | :-: |
| Module / instance | /driverlib/dac.js — instance name DAC0 |
| DAC Instance | DACA |
| Reference Voltage | VDAC reference voltage |
| Load Mode | Load on next SYSCLK |
| Shadow Value (initial) | 0 |
| Enable Output | Enabled |
| Lock DAC Registers | None |
| DAC Device Pin Name | 23: A0/B15/C15/DACA_OUT |

The same SysConfig set-up is used for all four C2000 DAC experiments (1 to 4); only the waveform code changes. The DAC output voltage is V_OUT = V_REF × DACVAL / 4096. DAC_setShadowValue() writes the shadow register DACVALS, and with the load mode set to "Load on next SYSCLK" the value moves to the active register DACVALA one system clock later, so every write appears at the pin almost immediately. SysConfig reports that the valid output range is 0.3 V to VDDA − 0.3 V; codes that map outside this window are compressed by the output buffer, which slightly rounds the corners of the waveform.

**Steps**

1. Project setup: Open Code Composer Studio and create the dac project targeting the TMS320F280049C with the C2000Ware Driverlib and SysConfig support packages enabled.

2. SysConfig setup: Open lab_f28004x_launchpad.syscfg, add one instance under ANALOG → DAC, select DACA, VDAC reference voltage and Load on next SYSCLK, set the shadow value to 0 and tick Enable Output. Rename the instance to DAC0, save, and confirm that board.c and board.h are regenerated without conflicts.

3. Waveform selection: In the application source (`c2000/dac.c` in the course repository) set #define WAVE WAVE_TRIANGLE. The file holds all four DAC programs; only the selected block is compiled.

4. Source implementation: Call Device_init(), Device_initGPIO(), Interrupt_initModule(), Interrupt_initVectorTable() and Board_init(). In the endless loop write dacValue to the shadow register, add dir × 32, reverse dir at 4095 and at 0, and wait 25 µs.

5. Build: Build the project and confirm zero errors and zero warnings.

6. Probe the output: Connect the oscilloscope probe tip to the DACA_OUT pin (shared with ADCINA0) and the ground clip to a LaunchPad GND pin. Set the channel attenuation to match the probe (10×).

7. Flash and verify: Launch the debug session, load the program, press Resume and record the shape, minimum and maximum voltage and frequency of the waveform.

**Code**

```c
// AUTHOR: IMMANUEL DAVID
// REF: GTE-FD-01
// PROJECT: DAC TRIANGLE WAVE — LAUNCHXL-F280049C (LAB 1)
#include "driverlib.h"
#include "device.h"
#include "board.h"
int32_t dacValue = 0;
int16_t dir = 1;

void main(void)
{
    Device_init();
    Device_initGPIO();
    Interrupt_initModule();
    Interrupt_initVectorTable();
    Board_init();
    while (1)
    {
        DAC_setShadowValue(DAC0_BASE, (uint16_t)dacValue);
        dacValue += dir * 32;
        if (dacValue >= 4095)
        {
            dacValue = 4095;
            dir = -1;
        }
        if (dacValue <= 0)
        {
            dacValue = 0;
            dir = 1;
        }
        DEVICE_DELAY_US(25);
    }
}

// End of File
```

**What you should see**

Waveform shape: A symmetric triangle: 128 rising steps of 32 LSB from code 0 to 4064, the clamped peak at 4095, then 127 falling steps back to 0.

Amplitude: From 0 V to the full-scale reference, each step being 32/4096 of V_REF (about 26 mV at 3.3 V) — too fine to be seen as a staircase at normal time-base settings. The extremes are slightly rounded by the 0.3 V / VDDA − 0.3 V output limits.

Frequency: About 256 updates per cycle × 25 µs ≈ 6.4 ms, i.e. close to 156 Hz. The shadow write and the comparisons add a little time to every update, so the measured frequency is slightly lower.

CPU behaviour: The CPU stays inside DEVICE_DELAY_US() for the whole waveform. Updating the DAC from a timer interrupt or an ePWM event would free it for other work.

---

<a id="c16"></a>

### C16. DAC sinusoidal (MANUAL B Exp 2: DAC_SINE)

**Aim**

To generate a sinusoidal voltage on the DACA output of the TMS320F280049C by evaluating 256 samples per cycle with the single-precision sinf() function, scaling them to the 12-bit range around the mid-scale code 2048, and writing each sample to the DAC shadow register at a fixed 25 µs interval. The exercise introduces amplitude and offset scaling of a bipolar signal for a unipolar converter, and shows the cost of computing trigonometric values at run time compared with a pre-computed look-up table.

**Config**

| SysConfig Item | Value |
| :-: | :-: |
| Module / instance | /driverlib/dac.js — instance name DAC0 |
| DAC Instance | DACA |
| Reference Voltage | VDAC reference voltage |
| Load Mode | Load on next SYSCLK |
| Shadow Value (initial) | 0 |
| Enable Output | Enabled |
| Lock DAC Registers | None |
| DAC Device Pin Name | 23: A0/B15/C15/DACA_OUT |

The same SysConfig set-up is used for all four C2000 DAC experiments (1 to 4); only the waveform code changes. The DAC output voltage is V_OUT = V_REF × DACVAL / 4096. DAC_setShadowValue() writes the shadow register DACVALS, and with the load mode set to "Load on next SYSCLK" the value moves to the active register DACVALA one system clock later, so every write appears at the pin almost immediately. SysConfig reports that the valid output range is 0.3 V to VDDA − 0.3 V; codes that map outside this window are compressed by the output buffer, which slightly rounds the corners of the waveform.

| Parameter | Value |
| :-: | :-: |
| Waveform selection | #define WAVE WAVE_SINE |
| Samples per cycle | 256 |
| Sample equation | DACVAL = 2048 + 2047 × sin(2π·i / 256), giving codes 1 to 4095 |
| Update interval | 25 µs delay plus the execution time of sinf() |
| Library | math.h — sinf() on the C28x FPU32 |

**Steps**

1. Project setup: Open the dac project in Code Composer Studio, targeting the TMS320F280049C with the C2000Ware Driverlib and SysConfig support packages enabled.

2. SysConfig check: Open lab_f28004x_launchpad.syscfg and confirm the DAC0 instance from Experiment 1 (DACA, VDAC reference, load on next SYSCLK, output enabled). Save and confirm that board.c and board.h are regenerated.

3. Waveform selection: In the application source (`c2000/dac.c` in the course repository) set #define WAVE WAVE_SINE. The file holds all four DAC programs; only the selected block is compiled.

4. Source implementation: Include math.h. For i = 0 … 255 compute 2048 + 2047 × sinf(2π·i/256), write the result to the DAC shadow register and wait 25 µs; repeat forever.

5. Build: Build the project and confirm zero errors and zero warnings.

6. Probe the output: Connect the oscilloscope probe tip to the DACA_OUT pin (shared with ADCINA0) and the ground clip to a LaunchPad GND pin. Set the channel attenuation to match the probe (10×).

7. Flash and verify: Launch the debug session, load the program, press Resume and record the shape, minimum and maximum voltage and frequency of the waveform.

**Code**

```c
// AUTHOR: IMMANUEL DAVID
// REF: GTE-FD-01
// PROJECT: DAC SINE WAVE — LAUNCHXL-F280049C (LAB 2)
#include "driverlib.h"
#include "device.h"
#include "board.h"
#include <math.h>

void main(void)
{
    Device_init();
    Device_initGPIO();
    Interrupt_initModule();
    Interrupt_initVectorTable();
    Board_init();
    uint16_t i;
    while (1)
    {
        for (i = 0; i < 256; i++)
        {
            DAC_setShadowValue(DAC0_BASE,
                               (uint16_t)(2048 + 2047 *
                                                     sinf(6.2831853f * i / 256)));
            DEVICE_DELAY_US(25);
        }
    }
}

// End of File
```

**What you should see**

Waveform shape: A sinusoid built from 256 discrete samples per cycle, centred on code 2048 (about V_REF / 2).

Amplitude: From code 1 to code 4095, i.e. close to the full reference range. The peaks are slightly flattened by the 0.3 V / VDDA − 0.3 V output limits.

Frequency: At most 1 / (256 × 25 µs) ≈ 156 Hz. Because sinf() is evaluated for every sample, each update takes longer than 25 µs and the measured frequency is somewhat lower. A table of 256 pre-computed codes removes this overhead.

Resolution: At fast time-base settings the 256 samples per cycle appear as individual points, showing that the DAC output is a sampled signal.

---

<a id="c17"></a>

### C17. DAC ramp (MANUAL B Exp 4: DAC_RAMP)

**Aim**

To generate a ramp (sawtooth) voltage on the DACA output of the TMS320F280049C by incrementing the DAC code by 4 LSB every 10 µs and resetting it to zero when it reaches full scale. The exercise contrasts the slow, software-paced rising edge with the abrupt falling edge, whose speed is limited only by the settling time of the converter.

**Config**

| SysConfig Item | Value |
| :-: | :-: |
| Module / instance | /driverlib/dac.js — instance name DAC0 |
| DAC Instance | DACA |
| Reference Voltage | VDAC reference voltage |
| Load Mode | Load on next SYSCLK |
| Shadow Value (initial) | 0 |
| Enable Output | Enabled |
| Lock DAC Registers | None |
| DAC Device Pin Name | 23: A0/B15/C15/DACA_OUT |

The same SysConfig set-up is used for all four C2000 DAC experiments (1 to 4); only the waveform code changes. The DAC output voltage is V_OUT = V_REF × DACVAL / 4096. DAC_setShadowValue() writes the shadow register DACVALS, and with the load mode set to "Load on next SYSCLK" the value moves to the active register DACVALA one system clock later, so every write appears at the pin almost immediately. SysConfig reports that the valid output range is 0.3 V to VDDA − 0.3 V; codes that map outside this window are compressed by the output buffer, which slightly rounds the corners of the waveform.

| Parameter | Value |
| :-: | :-: |
| Waveform selection | #define WAVE WAVE_RAMP |
| Code increment | 4 LSB per update |
| Update interval | 10 µs |
| Wrap condition | dacValue ≥ 4095 → 0 |

**Steps**

1. Project setup: Open the dac project in Code Composer Studio, targeting the TMS320F280049C with the C2000Ware Driverlib and SysConfig support packages enabled.

2. SysConfig check: Open lab_f28004x_launchpad.syscfg and confirm the DAC0 instance from Experiment 1 (DACA, VDAC reference, load on next SYSCLK, output enabled). Save and confirm that board.c and board.h are regenerated.

3. Waveform selection: In the application source (`c2000/dac.c` in the course repository) set #define WAVE WAVE_RAMP. The file holds all four DAC programs; only the selected block is compiled.

4. Source implementation: In the endless loop write dacValue to the shadow register, add 4, reset it to 0 once it reaches 4095, and wait 10 µs.

5. Build: Build the project and confirm zero errors and zero warnings.

6. Probe the output: Connect the oscilloscope probe tip to the DACA_OUT pin (shared with ADCINA0) and the ground clip to a LaunchPad GND pin. Set the channel attenuation to match the probe (10×).

7. Flash and verify: Launch the debug session, load the program, press Resume and record the shape, minimum and maximum voltage and frequency of the waveform.

**Code**

```c
// AUTHOR: IMMANUEL DAVID
// REF: GTE-FD-01
// PROJECT: DAC RAMP WAVE — LAUNCHXL-F280049C (LAB 4)
#include "driverlib.h"
#include "device.h"
#include "board.h"
uint16_t dacValue = 0;

void main(void)
{
    Device_init();
    Device_initGPIO();
    Interrupt_initModule();
    Interrupt_initVectorTable();
    Board_init();
    while (1)
    {
        DAC_setShadowValue(DAC0_BASE, dacValue);
        dacValue += 4;
        if (dacValue >= 4095)
            dacValue = 0;
        DEVICE_DELAY_US(10);
    }
}

// End of File
```

**What you should see**

Waveform shape: A sawtooth: a linear rise through 1024 codes (0, 4 … 4092) followed by an immediate return to 0.

Amplitude: From 0 V to almost the full-scale reference. Each step is 4 LSB (about 3.2 mV at 3.3 V), so the rising edge looks continuous.

Period: 1024 updates × 10 µs ≈ 10.24 ms, i.e. close to 97.7 Hz, slightly lower in practice because of the loop overhead.

Falling edge: The reset happens in a single update, so the fall time is set by the settling time of the DAC buffer (about a microsecond), not by software.

---

<a id="c18"></a>

### C18. DAC staircase (MANUAL B Exp 3: DAC_STAIRCASE)

**Aim**

To generate a rising and falling staircase voltage on the DACA output of the TMS320F280049C by stepping the DAC code in large increments of 256 LSB and holding each level for 500 µs. The exercise makes the quantisation of the converter directly visible, and relates the step height to the code increment and the reference voltage, and the step width to the software delay.

**Config**

| SysConfig Item | Value |
| :-: | :-: |
| Module / instance | /driverlib/dac.js — instance name DAC0 |
| DAC Instance | DACA |
| Reference Voltage | VDAC reference voltage |
| Load Mode | Load on next SYSCLK |
| Shadow Value (initial) | 0 |
| Enable Output | Enabled |
| Lock DAC Registers | None |
| DAC Device Pin Name | 23: A0/B15/C15/DACA_OUT |

The same SysConfig set-up is used for all four C2000 DAC experiments (1 to 4); only the waveform code changes. The DAC output voltage is V_OUT = V_REF × DACVAL / 4096. DAC_setShadowValue() writes the shadow register DACVALS, and with the load mode set to "Load on next SYSCLK" the value moves to the active register DACVALA one system clock later, so every write appears at the pin almost immediately. SysConfig reports that the valid output range is 0.3 V to VDDA − 0.3 V; codes that map outside this window are compressed by the output buffer, which slightly rounds the corners of the waveform.

| Parameter | Value |
| :-: | :-: |
| Waveform selection | #define WAVE WAVE_STAIR |
| Code increment | 256 LSB (V_REF / 16 per step) |
| Hold time per level | 500 µs |
| Turning points | Clamped to 4095 at the top and 0 at the bottom |

**Steps**

1. Project setup: Open the dac project in Code Composer Studio, targeting the TMS320F280049C with the C2000Ware Driverlib and SysConfig support packages enabled.

2. SysConfig check: Open lab_f28004x_launchpad.syscfg and confirm the DAC0 instance from Experiment 1 (DACA, VDAC reference, load on next SYSCLK, output enabled). Save and confirm that board.c and board.h are regenerated.

3. Waveform selection: In the application source (`c2000/dac.c` in the course repository) set #define WAVE WAVE_STAIR. The file holds all four DAC programs; only the selected block is compiled.

4. Source implementation: In the endless loop write dacValue to the shadow register, add dir × 256, clamp to 4095 and reverse at the top, clamp to 0 and reverse at the bottom, then wait 500 µs.

5. Build: Build the project and confirm zero errors and zero warnings.

6. Probe the output: Connect the oscilloscope probe tip to the DACA_OUT pin (shared with ADCINA0) and the ground clip to a LaunchPad GND pin. Set the channel attenuation to match the probe (10×).

7. Flash and verify: Launch the debug session, load the program, press Resume and record the shape, minimum and maximum voltage and frequency of the waveform.

**Code**

```c
// AUTHOR: IMMANUEL DAVID
// REF: GTE-FD-01
// PROJECT: DAC STAIRCASE WAVE — LAUNCHXL-F280049C (LAB 3)
#include "driverlib.h"
#include "device.h"
#include "board.h"
int32_t dacValue = 0;
int16_t dir = 1;

void main(void)
{
    Device_init();
    Device_initGPIO();
    Interrupt_initModule();
    Interrupt_initVectorTable();
    Board_init();
    while (1)
    {
        DAC_setShadowValue(DAC0_BASE, dacValue);
        dacValue += dir * 256;
        if (dacValue >= 4095)
        {
            dacValue = 4095;
            dir = -1;
        }
        if (dacValue <= 0)
        {
            dacValue = 0;
            dir = 1;
        }
        DEVICE_DELAY_US(500);
    }
}

// End of File
```

**What you should see**

Waveform shape: A symmetric staircase: 16 rising levels (codes 0, 256 … 3840), the clamped top level 4095, then 15 falling levels (3839 … 255) back to 0 — 32 levels per cycle.

Step height: 256/4096 × V_REF = V_REF / 16, about 206 mV at 3.3 V, with flat treads and sharp risers.

Period: 32 levels × 500 µs ≈ 16 ms, i.e. close to 62.5 Hz.

Transitions: Each riser is limited only by the settling time of the DAC buffer (a few microseconds), so the edges appear vertical at millisecond time-base settings.

---

<a id="stm32"></a>

## 2. STM32 Nucleo-F767ZI (STM32CubeIDE)

<a id="s1"></a>

### S1. LED blink (MANUAL A Exp 12: LED_BLINK)

**Aim**

To configure a general-purpose input/output pin of the STM32F767ZI as a push-pull digital output using the STM32CubeIDE Device Configuration Tool, and to drive the on-board green user LED (LD1 on PB0) in a continuous ON/OFF pattern with a five-second half-period generated by the HAL blocking delay function. The exercise establishes the base project structure — HAL initialisation, system clock configuration, generated peripheral initialisation and the application super-loop — that every subsequent experiment in this manual reuses.

**Config**

| Pin | User Label | GPIO Mode | Output Level | Pull-up / Pull-down |
| :-: | :-: | :-: | :-: | :-: |
| PB0 | LD1 [Green] | Output Push Pull | Low | No pull-up and no pull-down |
| PB7 | LD2 [Blue] | Output Push Pull | Low | No pull-up and no pull-down |
| PB14 | LD3 [Red] | Output Push Pull | Low | No pull-up and no pull-down |
| PC13 | USER_Btn [B1] | External Interrupt | n/a | No pull-up and no pull-down |
| PG6 | USB_PowerSwitchOn | Output Push Pull | Low | No pull-up and no pull-down |
| PG7 | USB_OverCurrent | Input mode | n/a | No pull-up and no pull-down |

Clock configuration: the 8 MHz HSE bypass supplied by the ST-LINK MCO drives the main PLL with PLLM = 4, PLLN = 96 and PLLP = 2, giving SYSCLK = 8 MHz / 4 × 96 / 2 = 96 MHz. AHB runs at 96 MHz, APB1 at 48 MHz and APB2 at 96 MHz, with three flash wait states. HAL_Init() configures SysTick for a 1 ms tick, which is what HAL_Delay() counts.

**Steps**

1. Project setup: In STM32CubeIDE create a new STM32 project, select the NUCLEO-F767ZI board and accept the default peripheral initialisation so that the LEDs, the user button, USART3 and the Ethernet interface are pre-configured.

2. Pin configuration: Open led.ioc, confirm that PB0 is set to Output Push Pull with the user label LD1, and save the file so that STM32CubeIDE regenerates main.c, gpio.c and the associated headers.

3. Application code: Inside the USER CODE BEGIN WHILE / END WHILE guards of the super-loop, set LD1, wait 5000 ms, reset LD1 and wait 5000 ms.

4. Build: Build the project and confirm zero errors and zero warnings.

5. Flash and verify: Connect the board over micro-USB, run the debug configuration to program the internal flash, resume execution and observe the green LED.

**Code**

The listing below shows the application-relevant part of main.c. The generated peripheral initialisation functions and the assert handler are omitted for brevity.

```c
/* PROJECT: LED_BLINK — NUCLEO-F767ZI */
#include "main.h"
#include "eth.h"
#include "usart.h"
#include "usb_otg.h"
#include "gpio.h"

int main(void)
{
    /* Reset of all peripherals, initialise the Flash interface and the Systick. */
    HAL_Init();
    /* Configure the system clock — 96 MHz from the 8 MHz HSE bypass */
    SystemClock_Config();
    /* Initialize all configured peripherals */
    MX_GPIO_Init();
    MX_ETH_Init();
    MX_USART3_UART_Init();
    MX_USB_OTG_FS_PCD_Init();
    /* Infinite loop */
    while (1)
    {
        HAL_GPIO_WritePin(LD1_GPIO_Port, LD1_Pin, GPIO_PIN_SET);
        HAL_Delay(5000);
        HAL_GPIO_WritePin(LD1_GPIO_Port, LD1_Pin, GPIO_PIN_RESET);
        HAL_Delay(5000);
    }
}

void SystemClock_Config(void)
{
    RCC_OscInitTypeDef RCC_OscInitStruct = {0};
    RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};
    HAL_PWR_EnableBkUpAccess();
    __HAL_RCC_PWR_CLK_ENABLE();
    __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE3);
    RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
    RCC_OscInitStruct.HSEState = RCC_HSE_BYPASS;
    RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
    RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
    RCC_OscInitStruct.PLL.PLLM = 4;
    RCC_OscInitStruct.PLL.PLLN = 96;
    RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
    RCC_OscInitStruct.PLL.PLLQ = 4;
    RCC_OscInitStruct.PLL.PLLR = 2;
    if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
    {
        Error_Handler();
    }
    if (HAL_PWREx_EnableOverDrive() != HAL_OK)
    {
        Error_Handler();
    }
    RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
    RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
    RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
    RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
    RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;
    if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_3) != HAL_OK)
    {
        Error_Handler();
    }
}

/* End of File */
```

**What you should see**

Blink pattern: The green LED LD1 illuminates for 5.0 s and extinguishes for 5.0 s, giving a 10.0 s full period (0.1 Hz).

Logic polarity: GPIO_PIN_SET illuminates the LED and GPIO_PIN_RESET extinguishes it, confirming the active-high LED wiring of the NUCLEO board.

CPU behaviour: The CPU spins inside HAL_Delay() for the entire interval. Only the SysTick interrupt runs during that time, which is exactly the limitation that Experiment 16 removes with an RTOS scheduler.

#### S1b. Push button (polled) (MANUAL A Exp 13: PUSH_BUTTON)

**Aim**

To read the logic state of the on-board user push button (B1 on PC13) of the NUCLEO-F767ZI with the HAL GPIO input API, and to gate the LED blink sequence of Experiment 12 on that reading, so that the green LED LD1 cycles only while the button is asserted. The exercise introduces polled digital input acquisition and the interaction between a blocking delay and an input that is only sampled once per loop iteration.

**Config**

The pin configuration is identical to Experiment 12 — the same .ioc pin assignment is reused. PC13 carries the user label USER_Btn [B1] and PB0 carries LD1 [Green]. B1 is wired to PC13 through an external pull-down and an RC network, so the pin reads logic 0 at rest and logic 1 while the button is pressed; no internal pull resistor is required.

| Pin | User Label | GPIO Mode | Pull-up / Pull-down |
| :-: | :-: | :-: | :-: |
| PC13 | USER_Btn [B1] | External Interrupt (read by polling in this experiment) | No pull-up and no pull-down |
| PB0 | LD1 [Green] | Output Push Pull | No pull-up and no pull-down |

**Steps**

1. Project setup: Open the push_button project in STM32CubeIDE, targeting the NUCLEO-F767ZI.

2. Pin configuration: Confirm in the .ioc file that PC13 is assigned to USER_Btn and PB0 to LD1, then save so that the sources are regenerated.

3. Application code: Inside the super-loop, wrap the LED sequence of Experiment 12 in an if statement conditioned on HAL_GPIO_ReadPin() of the user button.

4. Build: Build the project and confirm zero errors and zero warnings.

5. Flash and verify: Program the board, resume execution, then press and hold the blue user button and observe the green LED.

**Code**

```c
/* PROJECT: PUSH_BUTTON — NUCLEO-F767ZI */
#include "main.h"
#include "eth.h"
#include "usart.h"
#include "usb_otg.h"
#include "gpio.h"

int main(void)
{
    HAL_Init();
    SystemClock_Config();
    MX_GPIO_Init();
    MX_ETH_Init();
    MX_USART3_UART_Init();
    MX_USB_OTG_FS_PCD_Init();
    /* Infinite loop */
    while (1)
    {
        if (HAL_GPIO_ReadPin(USER_Btn_GPIO_Port, USER_Btn_Pin))
        {
            HAL_GPIO_WritePin(LD1_GPIO_Port, LD1_Pin, GPIO_PIN_SET);
            HAL_Delay(5000);
            HAL_GPIO_WritePin(LD1_GPIO_Port, LD1_Pin, GPIO_PIN_RESET);
            HAL_Delay(5000);
        }
    }
}

/* SystemClock_Config() is identical to Experiment 12 */
/* End of File */
```

**What you should see**

Button pressed: The green LED LD1 runs one 5 s ON / 5 s OFF cycle and keeps repeating while the button remains held.

Button released: The LED stays off, because the if-condition evaluates false and the loop spins without touching the pin.

Latency: Because the button is sampled only once per ten-second cycle, a press made just after the test has been evaluated is not acted on until the current cycle completes. This lag is expected and is the teaching point of the experiment.

---

<a id="s2"></a>

### S2. PWM (TIM1 CH1) (MANUAL A Exp 14: PWM)

**Aim**

To configure the advanced-control timer TIM1 of the STM32F767ZI as a pulse-width modulator using the STM32CubeIDE Device Configuration Tool, to compute the resulting carrier frequency and duty cycle from the prescaler, auto-reload and compare values, and to start the modulated output on channel 1 from application code with a single HAL call. The waveform is then measured on the corresponding output pin with a digital storage oscilloscope.

**Config**

| Parameter | Value | Effect |
| :-: | :-: | :-: |
| Clock Source | Internal Clock | TIM1 kernel clock = APB2 timer clock = 96 MHz |
| Channel 1 | PWM Generation CH1 | TIM1_CH1 driven as a PWM output |
| Prescaler (PSC) | 2 | Counter clock = 96 MHz / 3 = 32 MHz |
| Counter Mode | Up | Edge-aligned PWM |
| Counter Period (ARR) | 65535 | PWM period = 65536 / 32 MHz = 2.048 ms (488.28 Hz) |
| Internal Clock Division (CKD) | Division by 4 | Filter and dead-time sampling clock only |
| Repetition Counter (RCR) | 0 | Update event on every counter overflow |
| auto-reload preload | Disable | ARR writes take effect immediately |
| PWM Mode | PWM mode 1 | Output active while CNT \< CCR1 |
| Pulse (CCR1) | 20000 | Duty cycle = 20000 / 65536 = 30.52 % |
| Output compare preload | Enable | CCR1 updates are shadowed to the next update event |
| CH Polarity | High | Active level is logic high |

**Steps**

1. Project setup: Open the pwm project in STM32CubeIDE, targeting the NUCLEO-F767ZI.

2. Timer mode: In pwm.ioc select TIM1, set the Clock Source to Internal Clock and set Channel1 to PWM Generation CH1.

3. Timer parameters: Under Parameter Settings set the prescaler to 2, the counter mode to Up, the counter period to 65535 and the internal clock division to Division by 4.

4. Channel parameters: Under PWM Generation Channel 1 set the mode to PWM mode 1, the pulse to 20000, output compare preload to Enable and the channel polarity to High. Save the file to regenerate tim.c.

5. Application code: Add MX_TIM1_Init() to the peripheral initialisation block and start the modulator with HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_1) inside the USER CODE BEGIN 2 guard.

6. Build, flash and probe: Build with zero errors, program the board, then probe the TIM1_CH1 pin with the oscilloscope and record the frequency, period, high time and duty cycle.

**Code**

```c
/* PROJECT: PWM — NUCLEO-F767ZI */
#include "main.h"
#include "eth.h"
#include "tim.h"
#include "usart.h"
#include "usb_otg.h"
#include "gpio.h"

int main(void)
{
    HAL_Init();
    SystemClock_Config();
    /* Initialize all configured peripherals */
    MX_GPIO_Init();
    MX_ETH_Init();
    MX_USART3_UART_Init();
    MX_USB_OTG_FS_PCD_Init();
    MX_TIM1_Init();
    /* USER CODE BEGIN 2 */
    HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_1);
    /* USER CODE END 2 */
    /* Infinite loop */
    while (1)
    {
    }
}

/* SystemClock_Config() is identical to Experiment 12 */
/* End of File */
```

**What you should see**

PWM frequency: 488.28 Hz (period T = 2.048 ms), derived from a 32 MHz counter clock and ARR = 65535.

Duty cycle: 30.52 % — an active time of approximately 625 µs and an inactive time of approximately 1.423 ms, set by CCR1 = 20000.

Signal amplitude: 3.3 V CMOS logic levels on the TIM1_CH1 pin.

Stability: The waveform is generated entirely in hardware, so the frequency and duty cycle are free of software jitter and are unaffected by anything running on the CPU.

---

<a id="s3"></a>

### S3. UART with ring buffer (command line) (MANUAL A Exp 15: UART)

**Aim**

To configure USART3 of the STM32F767ZI as an asynchronous 115200 baud 8-N-1 serial port routed to the ST-LINK virtual COM port, and to build a non-blocking command-line interface on top of it. Reception is interrupt-driven and each received byte is deposited into a 256-byte circular buffer by the interrupt service routine; the main loop drains that buffer, assembles complete lines with echo and backspace handling, and dispatches simple text commands — while an unrelated heartbeat LED keeps blinking to prove that the input path never blocks the application.

**Config**

| Parameter | Value |
| :-: | :-: |
| Mode | Asynchronous |
| Hardware Flow Control (RS232) | Disable |
| Baud Rate | 115200 Bits/s |
| Word Length | 8 Bits (including parity) |
| Parity | None |
| Stop Bits | 1 |
| Data Direction | Receive and Transmit |
| Over Sampling | 16 Samples |
| Single Sample | Disable |
| Overrun | Enable |
| DMA on RX Error | Enable |
| NVIC | USART3 global interrupt enabled |

**Steps**

1. Project setup: Open the uart project in STM32CubeIDE, targeting the NUCLEO-F767ZI.

2. USART3 configuration: In uart.ioc select USART3, set the mode to Asynchronous and the baud rate to 115200 with 8 data bits, no parity and one stop bit. Under NVIC Settings enable the USART3 global interrupt, then save to regenerate usart.c.

3. Ring buffer: Declare a 256-byte volatile buffer with volatile head and tail indices and a dropped-byte counter, together with the single-byte landing slot used by HAL_UART_Receive_IT().

4. Interrupt callbacks: Implement HAL_UART_RxCpltCallback() to push the received byte into the ring and re-arm reception, and HAL_UART_ErrorCallback() to clear the error flags and re-arm.

5. Line assembly and commands: Implement uart_poll_line() to drain the ring, echo printable characters, handle backspace and return a completed line on Enter; then dispatch the line in process_command().

6. Application loop: Start reception, print the banner and help text, then loop: poll for a line, process it, and toggle LD2 every 500 ms as a heartbeat.

7. Build, flash and verify: Build with zero errors, program the board, open the terminal emulator on the ST-LINK virtual COM port at 115200 8-N-1, and exercise each command.

**Code**

The listing below shows the application code of main.c. The generated peripheral initialisation functions, Error_Handler() and the assert handler are omitted for brevity.

```c
/* PROJECT: USART3 RING-BUFFER RECEIVER — NUCLEO-F767ZI
* PD8 = USART3_TX, PD9 = USART3_RX -> ST-Link virtual COM.
* Terminal: 115200 8N1, no flow control.
* SYSCLK 96 MHz, APB1 (USART3 clock) 48 MHz. */
#include "main.h"
#include "usart.h"
#include "gpio.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
/* Power of two so the wrap is a mask, not a modulo (no division in the ISR). */
#define RX_RING_SIZE 256U
#define RX_RING_MASK (RX_RING_SIZE - 1U)
#define LINE_MAX 64U
/* head is written only by the ISR, tail only by main(). Single producer,
single consumer, single aligned word each -> no critical section needed. */
static volatile uint8_t rx_ring[RX_RING_SIZE];
static volatile uint16_t rx_head = 0;
static volatile uint16_t rx_tail = 0;
static volatile uint32_t rx_dropped = 0;
static uint8_t rx_byte; /* landing slot for Receive_IT */
static char line_buf[LINE_MAX];
static uint16_t line_len = 0;

/* ---------------------------- Receive path ---------------------------- */
static void uart_start_rx(void)
{
    HAL_UART_Receive_IT(&huart3, &rx_byte, 1);
}

static uint16_t uart_available(void)
{
    return (uint16_t)((rx_head - rx_tail) & RX_RING_MASK);
}

static int uart_getchar(uint8_t *c)
{
    if (rx_head == rx_tail)
    {
        return 0;
    }
    *c = rx_ring[rx_tail];
    rx_tail = (uint16_t)((rx_tail + 1U) & RX_RING_MASK);
    return 1;
}

/* Runs in interrupt context. Keep it short. */
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance == USART3)
    {
        uint16_t next = (uint16_t)((rx_head + 1U) & RX_RING_MASK);
        if (next != rx_tail)
        {
            rx_ring[rx_head] = rx_byte;
            rx_head = next;
        }
        else
        {
            rx_dropped++;
        }
        /* Re-arm. Without this, reception stops after one byte. */
        HAL_UART_Receive_IT(&huart3, &rx_byte, 1);
    }
}

/* Recovers RX after overrun / framing / noise. */
void HAL_UART_ErrorCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance == USART3)
    {
        __HAL_UART_CLEAR_OREFLAG(huart);
        __HAL_UART_CLEAR_NEFLAG(huart);
        __HAL_UART_CLEAR_FEFLAG(huart);
        __HAL_UART_CLEAR_PEFLAG(huart);
        huart->ErrorCode = HAL_UART_ERROR_NONE;
        HAL_UART_Receive_IT(&huart3, &rx_byte, 1);
    }
}

/* -------------------------- Transmit helpers -------------------------- */
static void uart_write(const uint8_t *data, uint16_t len)
{
    HAL_UART_Transmit(&huart3, (uint8_t *)data, len, HAL_MAX_DELAY);
}

static void uart_puts(const char *s)
{
    uart_write((const uint8_t *)s, (uint16_t)strlen(s));
}

/* Retarget printf() to USART3. */
int _write(int file, char *ptr, int len)
{
    (void)file;
    uart_write((uint8_t *)ptr, (uint16_t)len);
    return len;
}

/* ---------------------------- Line assembly --------------------------- */
static int uart_poll_line(char *out, uint16_t out_size)
{
    uint8_t c;
    while (uart_getchar(&c))
    {
        if (c == '\r' || c == '\n')
        {
            if (line_len == 0) /* swallow the second half of CRLF */
            {
                continue;
            }
            uart_puts("\r\n");
            memcpy(out, line_buf, line_len);
            out[line_len] = '\0';
            int len = (int)line_len;
            line_len = 0;
            return len;
        }
        else if (c == '\b' || c == 0x7F) /* backspace or delete */
        {
            if (line_len > 0)
            {
                line_len--;
                uart_puts("\b \b");
            }
        }
        else if (c >= 0x20 && c < 0x7F) /* printable ASCII */
        {
            if (line_len < (out_size - 1U) && line_len < (LINE_MAX - 1U))
            {
                line_buf[line_len++] = (char)c;
                uart_write(&c, 1); /* echo */
            }
        }
        /* control chars and escape sequences are discarded */
    }
    return -1;
}

/* --------------------------- Command handling ------------------------- */
static void print_help(void)
{
    uart_puts("\r\nCommands:\r\n"
              " help this text\r\n"
              " led on|off control LD1 (PB0, green)\r\n"
              " led toggle toggle LD1\r\n"
              " stats buffer usage and dropped bytes\r\n"
              " <number> echoed back as an integer\r\n"
              " <anything> echoed back as text\r\n\r\n");
}

static void process_command(const char *cmd)
{
    if (strcmp(cmd, "help") == 0 || strcmp(cmd, "?") == 0)
    {
        print_help();
    }
    else if (strcmp(cmd, "led on") == 0)
    {
        HAL_GPIO_WritePin(LD1_GPIO_Port, LD1_Pin, GPIO_PIN_SET);
        uart_puts("LD1 on\r\n");
    }
    else if (strcmp(cmd, "led off") == 0)
    {
        HAL_GPIO_WritePin(LD1_GPIO_Port, LD1_Pin, GPIO_PIN_RESET);
        uart_puts("LD1 off\r\n");
    }
    else if (strcmp(cmd, "led toggle") == 0)
    {
        HAL_GPIO_TogglePin(LD1_GPIO_Port, LD1_Pin);
        uart_puts("LD1 toggled\r\n");
    }
    else if (strcmp(cmd, "stats") == 0)
    {
        printf("in buffer: %u byte(s), capacity: %u, dropped: %lu\r\n",
               (unsigned)uart_available(),
               (unsigned)(RX_RING_SIZE - 1U),
               (unsigned long)rx_dropped);
    }
    else
    {
        /* strtol tells us whether the whole string was a number; atoi cannot. */
        char *end;
        long value = strtol(cmd, &end, 0);
        if (end != cmd && *end == '\0')
        {
            printf("number: %ld (0x%lX)\r\n", value, (unsigned long)value);
        }
        else
        {
            printf("text: \"%s\" (%u chars)\r\n", cmd, (unsigned)strlen(cmd));
        }
    }
}

/* -------------------------------- main -------------------------------- */
int main(void)
{
    char line[LINE_MAX];
    uint32_t last_blink = 0;
    /* Cortex-M7 caches: big speed win on F7. */
    SCB_EnableICache();
    SCB_EnableDCache();
    HAL_Init();
    SystemClock_Config();
    MX_GPIO_Init();
    MX_USART3_UART_Init();
    /* Turn on reception. From here the ISR fills the ring buffer on its own. */
    uart_start_rx();
    uart_puts("\r\n=== USART3 ring-buffer receiver ready ===\r\n");
    print_help();
    uart_puts("> ");
    while (1)
    {
        /* --- Handle user input, without ever blocking on it --- */
        int len = uart_poll_line(line, sizeof(line));
        if (len >= 0)
        {
            process_command(line);
            uart_puts("> ");
        }
        /* --- Unrelated work keeps running while input is idle --- */
        if ((HAL_GetTick() - last_blink) >= 500U)
        {
            last_blink = HAL_GetTick();
            HAL_GPIO_TogglePin(LD2_GPIO_Port, LD2_Pin); /* PB7 blue heartbeat */
        }
    }
}

/* End of File */
```

**What you should see**

Banner: On reset the terminal shows "=== USART3 ring-buffer receiver ready ===" followed by the command list and the "\> " prompt.

Echo and editing: Typed characters appear as they are entered; backspace erases the previous character on screen and in the buffer; Enter terminates the line and dispatches it.

Command responses: led on, led off and led toggle drive LD1 and acknowledge in text. stats prints the number of unread bytes, the buffer capacity (255) and the dropped-byte count. A purely numeric line is echoed in decimal and hexadecimal; anything else is echoed as quoted text with its length.

Heartbeat: The blue LED LD2 toggles every 500 ms throughout, including while a command is being typed, which demonstrates that the receive path never blocks the main loop.

Overrun behaviour: Pasting a block larger than 255 bytes in one burst increments the dropped counter visible under stats, while reception continues without needing a reset.

---

<a id="s4"></a>

### S4. ADC by polling (REPO: `stm/old/adc.c`)

**Config (.ioc)**

| Where | Setting | Value |
|---|---|---|
| Pinout | PA3 | `ADC1_IN3` (Arduino A0, CN9 pin 1) |
| Analog → ADC1 | IN3 | ticked |
| ADC1 → Parameter Settings | Clock Prescaler | PCLK2 divided by 4 |
| | Resolution | 12 bits (0…4095) |
| | Data Alignment | Right |
| | Scan / Continuous / Discontinuous | all Disabled |
| | External Trigger | Regular Conversion launched by software |
| | Number Of Conversion | 1 |
| | Rank 1 | Channel 3, Sampling Time 3 Cycles |
| NVIC | ADC interrupt | not needed (polling) |

**Wiring:** potentiometer ends to 3.3 V and GND, wiper to A0 (PA3). Never more than 3.3 V on the pin.

**Steps**
1. New project from the Board Selector (NUCLEO-F767ZI), set the table above, save → Generate Code.
2. Type the USER CODE parts below, build, **Debug**.
3. Add `rawVal` and `voltage` to **Live Expressions**, resume, turn the pot.

**Code** (your class file had `ADC_toVoltage()` written inside `main`; it is moved above `main` here, the logic is the same)

```c
/* STM32F767ZI ADC by polling: ADC1 channel 3 on PA3 (Arduino A0, CN9 pin 1).
 * CubeMX generates the rest of main.c; type only the USER CODE parts. */

/* USER CODE BEGIN PV */
volatile uint16_t rawVal  = 0;      /* 0..4095, watch in Live Expressions */
volatile float    voltage = 0.0f;   /* 0..3.3 V */
/* USER CODE END PV */

/* USER CODE BEGIN 0 */
static float ADC_toVoltage(uint16_t raw)
{
  return ((float)raw / 4095.0f) * 3.3f;
}
/* USER CODE END 0 */

int main(void)
{
  HAL_Init();
  SystemClock_Config();
  MX_GPIO_Init();
  MX_USART3_UART_Init();
  MX_ADC1_Init();

  while (1)
  {
    /* USER CODE BEGIN 3 */
    HAL_ADC_Start(&hadc1);                              /* 1. start one conversion      */

    if (HAL_ADC_PollForConversion(&hadc1, 10) == HAL_OK) /* 2. wait for EOC, max 10 ms  */
    {
      rawVal  = (uint16_t)HAL_ADC_GetValue(&hadc1);     /* 3. read the 12-bit result    */
      voltage = ADC_toVoltage(rawVal);                  /* 4. convert to volts          */
    }

    HAL_ADC_Stop(&hadc1);
    HAL_Delay(100);
  }
  /* USER CODE END 3 */
}
```

**What you should see:** 0 V → `rawVal` ≈ 0; 3.3 V → 4095, `voltage` ≈ 3.3. Formula: V = raw / 4095 × 3.3, 1 LSB = 0.806 mV.

**Viva:** `HAL_ADC_Start` starts one conversion, `HAL_ADC_PollForConversion` waits for the EOC flag (with a timeout, so no hang), `HAL_ADC_GetValue` reads the data register. Interrupt version: `HAL_ADC_Start_IT` + `HAL_ADC_ConvCpltCallback`.

---

<a id="s5"></a>

### S5. FreeRTOS multitasking (MANUAL A Exp 16: MULTITASKING)

**Aim**

To create four concurrent FreeRTOS threads on the STM32F767ZI through the CMSIS-RTOS v1 wrapper, to assign them four different priorities, and to make the resulting scheduling behaviour directly visible on the three on-board LEDs. Each task deliberately mixes blocking delays with genuine CPU-bound work, so that preemption, starvation and the difference between "blocked" and "ready" can be observed rather than merely described.

**Task Design**

| Task | Priority | LED | Behaviour | Effect |
| :-: | :-: | :-: | :-: | :-: |
| task0 | osPriorityIdle | — | osDelay(500) forever | Blocks only; never starves the idle task |
| task1 | osPriorityHigh | LD1 green (PB0) | osDelay(1000), LED on, burn 200 ms, LED off | Preempts every other task |
| task3 | osPriorityAboveNormal | LD2 blue (PB7) | osDelay(1500), LED on, burn 300 ms, LED off | Preempts task4 and task0; loses to task1 |
| task4 | osPriorityNormal | LD3 red (PB14) | LED on, burn 3000 ms, LED off, osDelay(500) | Interrupted by task1 and task3 |

**Config**

| Parameter | Value |
| :-: | :-: |
| Middleware | FREERTOS |
| Interface | CMSIS_V1 |
| Tasks | task0, task1, task3, task4 |
| Stack size (each) | 256 words |
| Allocation | Dynamic |
| Queues | None |
| Entry functions | StartDefaultTask, StartTask02, StartTask03, StartTask04 |

**Steps**

1. Project setup: Open the multitask project in STM32CubeIDE, targeting the NUCLEO-F767ZI.

2. Enable FreeRTOS: In rtos.ioc open Middleware and Software Packs, select FREERTOS and set the interface to CMSIS_V1.

3. Create the tasks: Under Tasks and Queues add task0, task1, task3 and task4 with the priorities listed in Section 5.4, a stack size of 256 words and dynamic allocation. Save to regenerate the sources.

4. Task bodies: Fill in each StartTaskxx() body with the delay-then-burn sequence for its LED, using osDelay() for the blocking part and burn_cpu_ms() for the CPU-bound part.

5. Helper function: Implement burn_cpu_ms() at file scope inside the USER CODE BEGIN 4 guard, spinning on osKernelSysTick().

6. Build, flash and observe: Build with zero errors, program the board, and watch the three LEDs. Optionally attach a logic analyser to PB0, PB7 and PB14 to capture the exact scheduling timeline.

**Code**

The listing below shows the application-relevant part of main.c. The generated peripheral initialisation functions, Error_Handler() and the assert handler are omitted for brevity.

```c
/* PROJECT: FREERTOS MULTITASKING — NUCLEO-F767ZI */
#include "main.h"
#include "string.h"
#include "cmsis_os.h"
osThreadId task0Handle;
osThreadId task1Handle;
osThreadId task3Handle;
osThreadId task4Handle;
void StartDefaultTask(void const *argument);
void StartTask02(void const *argument);
void StartTask03(void const *argument);
void StartTask04(void const *argument);
static void burn_cpu_ms(uint32_t ms);

int main(void)
{
    HAL_Init();
    SystemClock_Config();
    MX_GPIO_Init();
    MX_ETH_Init();
    MX_USART3_UART_Init();
    MX_USB_OTG_FS_PCD_Init();
    /* Create the thread(s) */
    osThreadDef(task0, StartDefaultTask, osPriorityIdle, 0, 256);
    task0Handle = osThreadCreate(osThread(task0), NULL);
    osThreadDef(task1, StartTask02, osPriorityHigh, 0, 256);
    task1Handle = osThreadCreate(osThread(task1), NULL);
    osThreadDef(task3, StartTask03, osPriorityAboveNormal, 0, 256);
    task3Handle = osThreadCreate(osThread(task3), NULL);
    osThreadDef(task4, StartTask04, osPriorityNormal, 0, 256);
    task4Handle = osThreadCreate(osThread(task4), NULL);
    /* Start scheduler */
    osKernelStart();
    /* We should never get here as control is now taken by the scheduler */
    while (1)
    {
    }
}

/**
* @brief Occupies the CPU for ms milliseconds.
* Does NOT block and does NOT yield - the task stays Running/Ready,
* so it can only lose the CPU to a HIGHER priority task.
*/
static void burn_cpu_ms(uint32_t ms)
{
    uint32_t start = osKernelSysTick();
    while ((osKernelSysTick() - start) < ms)
    {
        __NOP();
    }
}

/**
* @brief task0 - osPriorityIdle. Blocks only, never busy-waits, so the
* FreeRTOS idle task is not starved.
*/
void StartDefaultTask(void const *argument)
{
    for (;;)
    {
        osDelay(500);
    }
}

/**
* @brief task1 - osPriorityHigh -> LD1. Sleeps 1 s, then holds the CPU for
* 200 ms. Preempts every other task.
*/
void StartTask02(void const *argument)
{
    for (;;)
    {
        osDelay(1000); /* blocked -> lower tasks run */
        HAL_GPIO_WritePin(LD1_GPIO_Port, LD1_Pin, GPIO_PIN_SET);
        burn_cpu_ms(200); /* steals the CPU from task4 */
        HAL_GPIO_WritePin(LD1_GPIO_Port, LD1_Pin, GPIO_PIN_RESET);
    }
}

/**
* @brief task3 - osPriorityAboveNormal -> LD2. Sleeps 1.5 s, then holds the
* CPU for 300 ms. Preempts task4 and task0, loses to task1.
*/
void StartTask03(void const *argument)
{
    for (;;)
    {
        osDelay(1500); /* blocked -> lower tasks run */
        HAL_GPIO_WritePin(LD2_GPIO_Port, LD2_Pin, GPIO_PIN_SET);
        burn_cpu_ms(300); /* steals the CPU from task4 */
        HAL_GPIO_WritePin(LD2_GPIO_Port, LD2_Pin, GPIO_PIN_RESET);
    }
}

/**
* @brief task4 - osPriorityNormal -> LD3. Wants 3 s of solid CPU work, but
* gets interrupted by task1 and task3, so LD3 stays on for about 4 s.
*/
void StartTask04(void const *argument)
{
    for (;;)
    {
        HAL_GPIO_WritePin(LD3_GPIO_Port, LD3_Pin, GPIO_PIN_SET);
        burn_cpu_ms(3000); /* 3 s of real CPU work */
        HAL_GPIO_WritePin(LD3_GPIO_Port, LD3_Pin, GPIO_PIN_RESET);
        osDelay(500); /* release the CPU */
    }
}

/* End of File */
```

**What you should see**

Green LD1 (task1, highest priority): Flashes for 200 ms once every 1.2 s. It always wins the CPU immediately when its delay expires, so its timing is essentially exact.

Blue LD2 (task3): Flashes for 300 ms once every 1.8 s, except when task1 is running — those flashes are stretched by up to 200 ms.

Red LD3 (task4): Stays on for roughly 4 s rather than the 3 s of work it requests, because task1 and task3 steal about 1 s of CPU time during each burn. It then goes off for 500 ms.

Overlap: LD1 and LD2 are seen illuminated on top of LD3, which is the visual signature of a higher-priority task preempting a CPU-bound lower-priority one.

Priority inversion of appearance: The lowest-priority task, task0, produces no visible output at all — it only sleeps, which is precisely why it never disturbs the others.

---

<a id="s6"></a>

### S6. Actuator through an I2C DAC: GP8403, 0-10 V output (REPO: class GP8403 test for the Nucleo-144)

The Nucleo's own DAC gives only 0-3.3 V. A valve / damper actuator wants a 0-10 V control signal, so the kit's "Actuator Interface" has a **GP8403** 12-bit DAC (I2C in, 0-5 V or 0-10 V out, powered from 24 V).

**Config (.ioc)**

| Where | Setting | Value |
|---|---|---|
| Connectivity → I2C1 | Mode | I2C |
| Pinout | PB8 / PB9 | `I2C1_SCL` / `I2C1_SDA` (click the pins: CubeMX picks PB6/PB7 by default). These are D15 / D14 on CN7 |
| I2C1 → Parameter Settings | Speed Mode / Frequency | Standard Mode / 100 kHz |
| | Addressing | 7-bit |
| Connectivity → USART3 | already on from the board default | 115200 8-N-1 (log on the ST-LINK COM port) |
| GPIO | LD1 PB0, LD3 PB14 | outputs (board default) |

**Wiring:** kit SDA → PB9 (D14), SCL → PB8 (D15), GND → GND. The kit needs its own 24 V supply. VOUT0 → actuator control input (0-10 V), actuator mode switch on "0…10 V".

**Device facts:** I2C address **0x5F** on the kit (0x58…0x5F by the 3 address switches). Register 0x01 = range (0x00 = 5 V, 0x11 = 10 V). Register 0x02 = channel 0, 0x04 = channel 1: two data bytes, **low byte first**, 12-bit code shifted left by 4. Vout = code / 4095 × range.

**Steps**
1. Set the table, save → Generate Code.
2. Type the USER CODE parts (everything outside them is what CubeMX already generated), build, run.
3. Open a terminal at 115200. The output steps 0 → 2.5 → 5 → 7.5 → 10 V, 3 s each. Check VOUT0 with a multimeter and watch the actuator move.

**Code**

```c
/* USER CODE BEGIN Includes */
#include <stdio.h>
#include <stdbool.h>
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
typedef enum {
 GP8403_RANGE_5V  = 0x00U,
 GP8403_RANGE_10V = 0x11U
} GP8403_Range;
typedef enum {
 GP8403_CH0  = 0U,
 GP8403_CH1  = 1U,
 GP8403_BOTH = 2U
} GP8403_Channel;
/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define DAC_I2C             hi2c1
#define DAC_I2C_ADDR        0x5FU          /* 7-bit address                   */
#define DAC_I2C_TIMEOUT_MS  10U
#define LOG_UART            huart3         /* Nucleo-144 ST-LINK virtual COM  */
/* ---- GP8403 registers ---- */
#define GP8403_REG_OUTPUT_RANGE  0x01U
#define GP8403_REG_CH0           0x02U     /* channel 1 = 0x02 << 1 = 0x04    */
#define GP8403_REG_CH1           0x04U
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */
/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

ETH_TxPacketConfig TxConfig;

ETH_HandleTypeDef heth;

I2C_HandleTypeDef hi2c1;

UART_HandleTypeDef huart3;

PCD_HandleTypeDef hpcd_USB_OTG_FS;

/* USER CODE BEGIN PV */
volatile bool     g_dacOk;       /* chip ACKs its address                 */
volatile uint16_t g_rangemV;     /* 5000 or 10000                         */
volatile uint16_t g_ch0_mV;      /* last value written to channel 0       */
volatile uint16_t g_ch1_mV;      /* last value written to channel 1       */
volatile uint32_t g_i2cErrors;   /* failed I2C transfers */
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_ETH_Init(void);
static void MX_USART3_UART_Init(void);
static void MX_USB_OTG_FS_PCD_Init(void);
static void MX_I2C1_Init(void);
/* USER CODE BEGIN PFP */
static bool     GP8403_isPresent(void);
static bool     GP8403_init(GP8403_Range range);
static bool     GP8403_setRange(GP8403_Range range);
static bool     GP8403_setRaw(uint16_t code12, GP8403_Channel ch);
static bool     GP8403_setVoltage(uint16_t mV, GP8403_Channel ch);
static void     logStatus(void);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
/* ======================= Low-level I2C ======================= */
static bool i2cWrite(const uint8_t *data, uint16_t len)
{
 if (HAL_I2C_Master_Transmit(&DAC_I2C, (uint16_t)(DAC_I2C_ADDR << 1),
                             (uint8_t *)data, len, DAC_I2C_TIMEOUT_MS) != HAL_OK)
 {
   g_i2cErrors++;
   return false;
 }
 return true;
}
/* ======================= GP8403 functions ======================= */
/* "Read": does the chip answer at its address? (same test as begin()) */
static bool GP8403_isPresent(void)
{
 uint8_t reg = GP8403_REG_OUTPUT_RANGE;
 return i2cWrite(&reg, 1U);
}
/* 0-5 V or 0-10 V output range, applies to both channels */
static bool GP8403_setRange(GP8403_Range range)
{
 uint8_t buf[2] = { GP8403_REG_OUTPUT_RANGE, (uint8_t)range };
 g_rangemV = (range == GP8403_RANGE_5V) ? 5000U : 10000U;
 return i2cWrite(buf, 2U);
}
/* Raw 12-bit code 0..4095 */
static bool GP8403_setRaw(uint16_t code12, GP8403_Channel ch)
{
 uint8_t  buf[5];
 uint16_t word;
 if (code12 > 4095U) { code12 = 4095U; }
 word = (uint16_t)(code12 << 4);          /* chip expects left-aligned data */
 if (ch == GP8403_BOTH)
 {
   buf[0] = GP8403_REG_CH0;
   buf[1] = (uint8_t)(word & 0xFFU);      /* LSB first */
   buf[2] = (uint8_t)(word >> 8);
   buf[3] = (uint8_t)(word & 0xFFU);
   buf[4] = (uint8_t)(word >> 8);
   return i2cWrite(buf, 5U);
 }
 buf[0] = (ch == GP8403_CH0) ? GP8403_REG_CH0 : GP8403_REG_CH1;
 buf[1] = (uint8_t)(word & 0xFFU);
 buf[2] = (uint8_t)(word >> 8);
 return i2cWrite(buf, 3U);
}
/* Output voltage in millivolts (0..5000 or 0..10000) */
static bool GP8403_setVoltage(uint16_t mV, GP8403_Channel ch)
{
 uint16_t code;
 bool ok;
 if (mV > g_rangemV) { mV = g_rangemV; }
 code = (uint16_t)(((float)mV / (float)g_rangemV) * 4095.0f);
 ok = GP8403_setRaw(code, ch);
 if (ok)
 {
   if (ch != GP8403_CH1) { g_ch0_mV = mV; }
   if (ch != GP8403_CH0) { g_ch1_mV = mV; }
 }
 return ok;
}
static bool GP8403_init(GP8403_Range range)
{
 g_ch0_mV = 0U;
 g_ch1_mV = 0U;
 g_dacOk = GP8403_isPresent();
 if (g_dacOk)
 {
   g_dacOk = GP8403_setRange(range);
 }
 return g_dacOk;
}
/* ======================= UART3 output via printf ======================= */
/* Redirect printf() to USART3 (ST-LINK virtual COM port, 115200 8N1).
* newlib calls _write() for every printf. */
int _write(int file, char *ptr, int len)
{
 (void)file;
 HAL_UART_Transmit(&LOG_UART, (uint8_t *)ptr, (uint16_t)len, HAL_MAX_DELAY);
 return len;
}
/* Print mV as "V.VVV" without needing float printf support */
static void printVolts(uint32_t mV)
{
 printf("%lu.%03lu V", (unsigned long)(mV / 1000U), (unsigned long)(mV % 1000U));
}
static void logStatus(void)
{
 static uint32_t sample = 0U;
 printf("[%5lu] DAC: %s", (unsigned long)sample++, g_dacOk ? "OK" : "NOT FOUND");
 if (g_dacOk)
 {
   printf(" | CH0 set: ");      printVolts(g_ch0_mV);
   printf(" | CH1 set: ");      printVolts(g_ch1_mV);
 }
 printf(" | I2C errors: %lu\r\n", (unsigned long)g_i2cErrors);
}
/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */
    static const uint16_t steps_mV[] = { 0U, 2500U, 5000U, 7500U, 10000U };
      uint32_t step = 0U;
  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */
  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */
  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_ETH_Init();
  MX_USART3_UART_Init();
  MX_USB_OTG_FS_PCD_Init();
  MX_I2C1_Init();
  /* USER CODE BEGIN 2 */
 setvbuf(stdout, NULL, _IONBF, 0);          /* send each printf immediately */
   printf("\r\n==== GP8403 DAC test (I2C1 PB8/PB9, addr 0x%02X) ====\r\n",
          (unsigned)DAC_I2C_ADDR);
   if (GP8403_init(GP8403_RANGE_10V))
   {
     printf("GP8403 found, range 0-10 V\r\n");
   }
   else
   {
     printf("GP8403 NOT found - check wiring, power and DIP address\r\n");
   }
   GP8403_setVoltage(3300U, GP8403_CH1);
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
   while (1)
     {
       g_dacOk = GP8403_isPresent();
       if (!g_dacOk)
       {
         GP8403_init(GP8403_RANGE_10V);         /* retry, e.g. module reconnected */
       }
       else
       {
         /* Channel 0: 0 -> 2.5 -> 5 -> 7.5 -> 10 V, 3 s each */
         GP8403_setVoltage(steps_mV[step], GP8403_CH0);
         step = (step + 1U) % (sizeof(steps_mV) / sizeof(steps_mV[0]));
       }
       HAL_GPIO_TogglePin(GPIOB, g_dacOk ? LD1_Pin : LD3_Pin);   /* green = OK, red = no DAC */
       logStatus();
       HAL_Delay(3000);                         /* 3 s per step: time to read the multimeter */
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
 }
  /* USER CODE END 3 */
}
```

**What you should see:** terminal: `GP8403 found, range 0-10 V`, then a status line every 3 s with the CH0 voltage. Green LD1 toggles = DAC answering; red LD3 = no ACK (wrong address, no 24 V, SDA/SCL swapped).

**Viva:** I2C write = START, address + W, register, data…, STOP; the DAC ACKs each byte. `HAL_I2C_Master_Transmit` wants the address shifted left by 1. Why 0-10 V: it is the standard analogue control signal of building-automation actuators (also 4-20 mA).

---

<a id="s7"></a>

### S7. RTC over I2C: DS3231 (NEW, compile-checked)

Not in the manuals for the STM32 (the manual has it on the C2000, see C12). Same device and same idea, with the HAL.

**Config (.ioc)**

| Where | Setting | Value |
|---|---|---|
| Connectivity → I2C1 | Mode | I2C |
| Pinout | PB8 / PB9 | `I2C1_SCL` / `I2C1_SDA` (click the pins; default would be PB6/PB7). D15 / D14 on CN7 |
| I2C1 → Parameter Settings | Speed | Standard Mode, 100 kHz |
| Connectivity → USART3 | board default | 115200 8-N-1 |

**Wiring:** DS3231 module VCC → 3.3 V, GND → GND, SDA → PB9 (D14), SCL → PB8 (D15). The module has the pull-up resistors.

**Device facts:** address **0x68** (write byte 0xD0, read byte 0xD1). Registers 0x00…0x06 = seconds, minutes, hours, day, date, month, year, all in **BCD**.

**Steps**
1. Set the table, save → Generate Code.
2. Type the USER CODE parts, build, run, open a terminal at 115200.
3. After the first run, comment out `DS3231_SetTime(&set);` and flash again: the time now survives a reset (the module's coin cell keeps it running).

**Code**

```c
/* STM32F767ZI + DS3231 RTC over I2C1 (PB8 = SCL, PB9 = SDA), time printed on USART3.
 * CubeMX generates the rest of main.c; type only the USER CODE parts. */

/* USER CODE BEGIN Includes */
#include <stdio.h>
/* USER CODE END Includes */

/* USER CODE BEGIN PD */
#define DS3231_ADDR   (0x68 << 1)   /* 7-bit address 0x68, HAL wants it shifted left by 1 */
#define DS3231_REG_SECONDS  0x00    /* registers 0x00..0x06 = sec min hour day date month year */
/* USER CODE END PD */

/* USER CODE BEGIN PV */
typedef struct
{
  uint8_t  sec, min, hour;          /* 24-hour clock */
  uint8_t  day;                     /* day of week 1..7 */
  uint8_t  date, month;
  uint16_t year;                    /* 2000..2099 */
} RTC_Time;

RTC_Time now;                       /* watch in Live Expressions */
volatile uint32_t i2c_errors = 0;
/* USER CODE END PV */

/* USER CODE BEGIN 0 */
/* printf -> USART3 (ST-LINK virtual COM port, 115200 8-N-1) */
int _write(int file, char *ptr, int len)
{
  (void)file;
  HAL_UART_Transmit(&huart3, (uint8_t *)ptr, (uint16_t)len, HAL_MAX_DELAY);
  return len;
}

/* The DS3231 stores every value in BCD: 0x59 means 59 */
static uint8_t bcd2dec(uint8_t b) { return (uint8_t)((b >> 4) * 10U + (b & 0x0FU)); }
static uint8_t dec2bcd(uint8_t d) { return (uint8_t)(((d / 10U) << 4) | (d % 10U)); }

/* Write 7 registers starting at 0x00: START, 0xD0, 0x00, 7 data bytes, STOP */
static HAL_StatusTypeDef DS3231_SetTime(const RTC_Time *t)
{
  uint8_t buf[7];
  buf[0] = dec2bcd(t->sec);
  buf[1] = dec2bcd(t->min);
  buf[2] = dec2bcd(t->hour);                    /* bit 6 = 0 -> 24-hour mode */
  buf[3] = dec2bcd(t->day);
  buf[4] = dec2bcd(t->date);
  buf[5] = dec2bcd(t->month);
  buf[6] = dec2bcd((uint8_t)(t->year - 2000U));
  return HAL_I2C_Mem_Write(&hi2c1, DS3231_ADDR, DS3231_REG_SECONDS,
                           I2C_MEMADD_SIZE_8BIT, buf, 7, 100);
}

/* Read 7 registers: START, 0xD0, 0x00, repeated START, 0xD1, 7 bytes, NACK, STOP */
static HAL_StatusTypeDef DS3231_ReadTime(RTC_Time *t)
{
  uint8_t buf[7];
  if (HAL_I2C_Mem_Read(&hi2c1, DS3231_ADDR, DS3231_REG_SECONDS,
                       I2C_MEMADD_SIZE_8BIT, buf, 7, 100) != HAL_OK)
  {
    i2c_errors++;
    return HAL_ERROR;
  }
  t->sec   = bcd2dec(buf[0] & 0x7FU);
  t->min   = bcd2dec(buf[1] & 0x7FU);
  t->hour  = bcd2dec(buf[2] & 0x3FU);           /* mask the 12/24 bits */
  t->day   = bcd2dec(buf[3] & 0x07U);
  t->date  = bcd2dec(buf[4] & 0x3FU);
  t->month = bcd2dec(buf[5] & 0x1FU);           /* mask the century bit */
  t->year  = (uint16_t)(2000U + bcd2dec(buf[6]));
  return HAL_OK;
}
/* USER CODE END 0 */

int main(void)
{
  HAL_Init();
  SystemClock_Config();
  MX_GPIO_Init();
  MX_USART3_UART_Init();
  MX_I2C1_Init();

  /* USER CODE BEGIN 2 */
  printf("\r\n--- DS3231 RTC on I2C1 ---\r\n");

  if (HAL_I2C_IsDeviceReady(&hi2c1, DS3231_ADDR, 3, 100) != HAL_OK)
  {
    printf("DS3231 not found: check SDA/SCL, 3.3 V, GND and pull-ups\r\n");
  }

  /* Set the time once. Comment these lines out after the first run,
     or the clock goes back to this value at every reset. */
  RTC_Time set = { .sec = 0, .min = 30, .hour = 13, .day = 5,
                   .date = 11, .month = 9, .year = 2020 };
  DS3231_SetTime(&set);
  /* USER CODE END 2 */

  while (1)
  {
    /* USER CODE BEGIN 3 */
    if (DS3231_ReadTime(&now) == HAL_OK)
    {
      printf("%02u-%02u-%04u  %02u:%02u:%02u\r\n",
             now.date, now.month, now.year, now.hour, now.min, now.sec);
      HAL_GPIO_TogglePin(GPIOB, GPIO_PIN_0);          /* LD1 green = reading OK */
    }
    else
    {
      printf("I2C read error\r\n");
      HAL_GPIO_TogglePin(GPIOB, GPIO_PIN_14);         /* LD3 red = no answer */
    }
    HAL_Delay(1000);
  }
  /* USER CODE END 3 */
}
```

**What you should see:** one line per second, `11-09-2020  13:30:00`, `13:30:01`, … Pull the SDA wire: `I2C read error` and the red LED.

**Viva:** BCD to decimal = (x >> 4) × 10 + (x & 0x0F). `HAL_I2C_Mem_Read` does: START, address + W, register 0x00, repeated START, address + R, 7 bytes, NACK on the last, STOP. Why pull-ups: I2C pins are open-drain, they only pull low. (The STM32 also has an internal RTC, but that is a different peripheral and needs no I2C.)

---

<a id="s8"></a>

### S8. Hardware interrupt from the push button: EXTI (REPO: `stm/int.c`)

**Config (.ioc)**

| Where | Setting | Value |
|---|---|---|
| Pinout | PC13 (blue button B1) | `GPIO_EXTI13` (the board default already sets this) |
| System Core → GPIO → PC13 | GPIO mode | External Interrupt Mode with **Rising edge** trigger detection |
| | Pull-up/Pull-down | No pull (the board has its own pull-down; pressed = 1) |
| System Core → **NVIC** | EXTI line[15:10] interrupts | **ticked** (this is the step people forget: without it the callback never runs) |
| GPIO | PB0 (LD1) | output (board default) |
| USART3 | board default | 115200 8-N-1 |

**Steps**
1. Set the table, save → Generate Code. CubeMX adds `EXTI15_10_IRQHandler()` in `stm32f7xx_it.c`, which calls `HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_13)`, which calls your callback.
2. Type the USER CODE parts, build, run, open a terminal at 115200.

**Code**

```c
/* USER CODE BEGIN Includes */
#include <stdio.h>
#include <string.h>
/* USER CODE END Includes */
```

```c
/* USER CODE BEGIN PV */
volatile uint8_t  button_flag = 0;     // set by ISR, cleared by main loop
volatile uint32_t press_count = 0;
volatile uint32_t last_press_tick = 0; // for debounce
/* USER CODE END PV */

  /* USER CODE BEGIN 2 */
  char start_msg[] = "\r\n--- EXTI Button Demo: press the blue button ---\r\n";
  HAL_UART_Transmit(&huart3, (uint8_t*)start_msg, strlen(start_msg), HAL_MAX_DELAY);
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */
      if (button_flag)
      {
          button_flag = 0;

          char msg[64];
          int len = snprintf(msg, sizeof(msg),
                             "Button pressed! Count = %lu\r\n", press_count);
          HAL_UART_Transmit(&huart3, (uint8_t*)msg, len, HAL_MAX_DELAY);

          HAL_GPIO_TogglePin(GPIOB, GPIO_PIN_0);   // LD1 toggle
      }
    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */

/* USER CODE BEGIN 4 */
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
    if (GPIO_Pin == GPIO_PIN_13)            // PC13 = user button
    {
        uint32_t now = HAL_GetTick();
        if ((now - last_press_tick) > 200)  // 200 ms software debounce
        {
            last_press_tick = now;
            press_count++;
            button_flag = 1;                // tell main loop to print
        }
    }
}
/* USER CODE END 4 */
```

**What you should see:** every press prints `Button pressed! Count = N` and toggles the green LED at once (no polling delay). The 200 ms check in the callback is the software debounce: one press = one count.

**Viva:** the ISR only sets a flag; the slow work (printing) is done in the main loop. `volatile` because the variable changes inside an interrupt. Chain: pin edge → EXTI line 13 → NVIC `EXTI15_10_IRQn` → `EXTI15_10_IRQHandler` → `HAL_GPIO_EXTI_IRQHandler` (clears the pending bit) → `HAL_GPIO_EXTI_Callback`.

---

<a id="s9"></a>

### S9. DAC triangle (MANUAL B Exp 5: DAC_TRIANGLE)

**Aim**

To configure channel 1 of the 12-bit digital-to-analog converter of the STMicroelectronics STM32F767ZI using the STM32CubeIDE Device Configuration Tool, and to generate a triangular voltage on PA4 (DAC_OUT1) by writing 12-bit right-aligned codes with HAL_DAC_SetValue() in 1-LSB steps and no software delay. The exercise introduces the STM32 DAC with its output buffer and software trigger, and shows that a delay-free loop gives the finest possible resolution but a frequency that depends entirely on the execution speed of the code.

**Config**

| Parameter | Value | Effect |
| :-: | :-: | :-: |
| Mode | OUT1 Configuration | DAC channel 1 output on PA4 (DAC_OUT1) |
| OUT2 / External Trigger | Disabled | Channel 2 and external trigger input unused |
| Output Buffer | Enable | Low output impedance; usable swing about 0.2 V to VDDA − 0.2 V |
| Trigger | None | Each value written to DHR12R1 moves to the output register one APB1 clock later |
| Data alignment (code) | DAC_ALIGN_12B_R | 12-bit right-aligned codes 0 to 4095 |
| System clock | HSE bypass 8 MHz → PLL (M 4, N 216, P 2) | SYSCLK = 216 MHz, APB1 = 54 MHz, APB2 = 108 MHz |

The same Device Configuration Tool set-up is used for all four STM32 DAC experiments (5 to 8); only the waveform code changes.

**Steps**

1. Project setup: Create a new STM32CubeIDE project for the NUCLEO-F767ZI (or open the existing DAC project).

2. DAC mode: In the .ioc file open Analog → DAC and tick OUT1 Configuration. Leave OUT2 and External Trigger unticked.

3. DAC parameters: Under Parameter Settings → DAC Out1 Settings set Output Buffer to Enable and Trigger to None. Confirm that PA4 is assigned to DAC_OUT1 in the pinout view.

4. Clock: In Clock Configuration select the 8 MHz HSE bypass input from the ST-LINK and set the PLL for SYSCLK = 216 MHz (APB1 ÷ 4, APB2 ÷ 2). Save to regenerate the code.

5. Waveform selection: In Core/Src/main.c (`stm/dac.c` in the course repository) set #define WAVE WAVE_TRIANGLE. The file holds all four DAC programs; only the selected block is compiled.

6. Application code: Start the converter with HAL_DAC_Start(&hdac, DAC_CHANNEL_1) inside USER CODE BEGIN 2, then in the loop write dacValue, increment it to 4095 and decrement it back to 0.

7. Build, flash and probe: Build with zero errors, program the board, connect the oscilloscope probe to PA4 with the channel attenuation matched to the probe (10×), and record the waveform.

**Code**

```c
/* AUTHOR: IMMANUEL DAVID
REF: GTE-FD-01
PROJECT: DAC TRIANGLE WAVE — NUCLEO-F767ZI (LAB 5) */
#include "main.h"
DAC_HandleTypeDef hdac;
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_DAC_Init(void);

int main(void)
{
    HAL_Init();
    SystemClock_Config();
    /* Initialize all configured peripherals */
    MX_GPIO_Init();
    MX_DAC_Init();
    /* USER CODE BEGIN 2 */
    HAL_DAC_Start(&hdac, DAC_CHANNEL_1);
    /* USER CODE END 2 */
    /* USER CODE BEGIN WHILE */
    uint32_t dacValue = 0;
    int direction = 1;
    while (1)
    {
        HAL_DAC_SetValue(&hdac,
                         DAC_CHANNEL_1,
                         DAC_ALIGN_12B_R,
                         dacValue);
        if (direction == 1)
        {
            dacValue++;
            if (dacValue >= 4095)
            {
                dacValue = 4095;
                direction = -1;
            }
        }
        else
        {
            dacValue--;
            if (dacValue == 0)
            {
                direction = 1;
            }
        }
    }
    /* USER CODE END WHILE */
}

void SystemClock_Config(void)
{
    RCC_OscInitTypeDef RCC_OscInitStruct = {0};
    RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};
    __HAL_RCC_PWR_CLK_ENABLE();
    __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);
    RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
    RCC_OscInitStruct.HSEState = RCC_HSE_BYPASS;
    RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
    RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
    RCC_OscInitStruct.PLL.PLLM = 4;
    RCC_OscInitStruct.PLL.PLLN = 216;
    RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
    RCC_OscInitStruct.PLL.PLLQ = 9;
    RCC_OscInitStruct.PLL.PLLR = 2;
    if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
    {
        Error_Handler();
    }
    if (HAL_PWREx_EnableOverDrive() != HAL_OK)
    {
        Error_Handler();
    }
    RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
    RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
    RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
    RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV4;
    RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV2;
    if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_7) != HAL_OK)
    {
        Error_Handler();
    }
}

static void MX_DAC_Init(void)
{
    DAC_ChannelConfTypeDef sConfig = {0};
    hdac.Instance = DAC;
    if (HAL_DAC_Init(&hdac) != HAL_OK)
    {
        Error_Handler();
    }
    sConfig.DAC_Trigger = DAC_TRIGGER_NONE;
    sConfig.DAC_OutputBuffer = DAC_OUTPUTBUFFER_ENABLE;
    if (HAL_DAC_ConfigChannel(&hdac, &sConfig, DAC_CHANNEL_1) != HAL_OK)
    {
        Error_Handler();
    }
}

/* MX_GPIO_Init() enables the GPIOA and GPIOH clocks only */
/* End of File */
```

**What you should see**

Waveform shape: A symmetric triangle with 4095 rising and 4095 falling steps of 1 LSB — 8190 updates per cycle.

Amplitude: Close to 0 V to 3.3 V, limited by the buffered output to about 0.2 V to 3.1 V, so the corners are slightly flattened. One step is about 0.8 mV, so the edges are perfectly smooth.

Frequency: There is no delay, so the period is set only by the execution time of HAL_DAC_SetValue() and the loop, a fraction of a microsecond per update at 216 MHz. The frequency changes with the compiler optimisation level and the core clock.

CPU behaviour: The CPU runs the loop continuously. A timer-triggered DAC with DMA would produce the same waveform at a fixed rate with no CPU load.

---

<a id="s10"></a>

### S10. DAC sinusoidal (MANUAL B Exp 6: DAC_SINE)

**Aim**

To generate a sinusoidal voltage on PA4 (DAC_OUT1) of the STM32F767ZI by computing 100 samples per cycle with sinf(), scaling them around the mid-scale code 2047.5, and pacing the samples with HAL_Delay(1). The exercise shows how the SysTick-based HAL delay fixes the sample rate independently of the CPU speed, and how its one-tick guard time affects the resulting frequency.

**Config**

| Parameter | Value | Effect |
| :-: | :-: | :-: |
| Mode | OUT1 Configuration | DAC channel 1 output on PA4 (DAC_OUT1) |
| OUT2 / External Trigger | Disabled | Channel 2 and external trigger input unused |
| Output Buffer | Enable | Low output impedance; usable swing about 0.2 V to VDDA − 0.2 V |
| Trigger | None | Each value written to DHR12R1 moves to the output register one APB1 clock later |
| Data alignment (code) | DAC_ALIGN_12B_R | 12-bit right-aligned codes 0 to 4095 |
| System clock | HSE bypass 8 MHz → PLL (M 4, N 216, P 2) | SYSCLK = 216 MHz, APB1 = 54 MHz, APB2 = 108 MHz |

The same Device Configuration Tool set-up is used for all four STM32 DAC experiments (5 to 8); only the waveform code changes.

| Parameter | Value |
| :-: | :-: |
| Waveform selection | #define WAVE WAVE_SINE |
| Samples per cycle | SAMPLES = 100 |
| Sample equation | DACVAL = 2047.5 + 2047.5 × sin(2π·i / 100), giving codes 0 to 4095 |
| Sample pacing | HAL_Delay(1) — SysTick at 1 kHz |
| Library | math.h — sinf() on the Cortex-M7 single-precision FPU |

**Steps**

1. Project setup: Open the DAC project in STM32CubeIDE, targeting the NUCLEO-F767ZI.

2. Configuration check: In the .ioc file confirm the DAC settings of Experiment 5 (OUT1 Configuration ticked, Output Buffer Enable, Trigger None).

3. Waveform selection: In Core/Src/main.c (`stm/dac.c` in the course repository) set #define WAVE WAVE_SINE. Only the selected block is compiled.

4. Source implementation: Include math.h and define SAMPLES = 100 and PI. For i = 0 … 99 compute angle = 2π·i/100 and 2047.5 + 2047.5 × sinf(angle), write the code with HAL_DAC_SetValue() and call HAL_Delay(1); repeat forever.

5. Build: Build the project and confirm zero errors.

6. Probe the output: Connect the oscilloscope probe to PA4 (DAC_OUT1) on the board header and the ground clip to GND. Set the channel attenuation to match the probe (10×).

7. Flash and verify: Program the board, run it and record the shape, minimum and maximum voltage and period of the waveform.

**Code**

```c
/* AUTHOR: IMMANUEL DAVID
REF: GTE-FD-01
PROJECT: DAC SINE WAVE — NUCLEO-F767ZI (LAB 6) */
#include "main.h"
#include <math.h>
#include <stdint.h>
#define SAMPLES 100
#define PI 3.14159265f
DAC_HandleTypeDef hdac;
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_DAC_Init(void);

int main(void)
{
    HAL_Init();
    SystemClock_Config();
    /* Initialize all configured peripherals */
    MX_GPIO_Init();
    MX_DAC_Init();
    /* USER CODE BEGIN 2 */
    HAL_DAC_Start(&hdac, DAC_CHANNEL_1);
    /* USER CODE END 2 */
    /* USER CODE BEGIN WHILE */
    while (1)
    {
        for (uint32_t i = 0; i < SAMPLES; i++)
        {
            float angle = (2.0f * PI * i) / SAMPLES;
            uint32_t dacValue =
                (uint32_t)(2047.5f + 2047.5f * sinf(angle));
            HAL_DAC_SetValue(&hdac,
                             DAC_CHANNEL_1,
                             DAC_ALIGN_12B_R,
                             dacValue);
            HAL_Delay(1);
        }
    }
    /* USER CODE END WHILE */
}

/* SystemClock_Config(), MX_DAC_Init() and MX_GPIO_Init() are identical to Experiment 5 */
/* End of File */
```

**What you should see**

Waveform shape: A sinusoid of 100 discrete levels per cycle, centred on about 1.65 V. At a short time base each sample is seen as a flat step.

Amplitude: Codes 0 to 4095, limited at both peaks to about 0.2 V and 3.1 V by the buffered output.

Frequency: HAL_Delay(1) adds one tick of guard time, so each sample is held for close to 2 ms. The period is therefore about 200 ms (about 5 Hz).

Stability: The sample rate comes from SysTick, so — unlike Experiment 5 — the frequency does not change with the optimisation level or the time taken by sinf().

---

<a id="s11"></a>

### S11. DAC ramp (MANUAL B Exp 8: DAC_RAMP)

**Aim**

To generate a ramp (sawtooth) voltage on PA4 (DAC_OUT1) of the STM32F767ZI by writing every code from 0 to 4095 in turn with no delay and then resetting the output to zero. The exercise measures how long the HAL write loop takes per update, and compares the result with the delay-paced ramp of Experiment 4.

**Config**

| Parameter | Value | Effect |
| :-: | :-: | :-: |
| Mode | OUT1 Configuration | DAC channel 1 output on PA4 (DAC_OUT1) |
| OUT2 / External Trigger | Disabled | Channel 2 and external trigger input unused |
| Output Buffer | Enable | Low output impedance; usable swing about 0.2 V to VDDA − 0.2 V |
| Trigger | None | Each value written to DHR12R1 moves to the output register one APB1 clock later |
| Data alignment (code) | DAC_ALIGN_12B_R | 12-bit right-aligned codes 0 to 4095 |
| System clock | HSE bypass 8 MHz → PLL (M 4, N 216, P 2) | SYSCLK = 216 MHz, APB1 = 54 MHz, APB2 = 108 MHz |

The same Device Configuration Tool set-up is used for all four STM32 DAC experiments (5 to 8); only the waveform code changes.

| Parameter | Value |
| :-: | :-: |
| Waveform selection | #define WAVE WAVE_RAMP |
| Code sequence | 0, 1, 2 … 4095, then 0 |
| Update pacing | None — limited by the execution time of the loop |

**Steps**

1. Project setup: Open the DAC project in STM32CubeIDE, targeting the NUCLEO-F767ZI.

2. Configuration check: In the .ioc file confirm the DAC settings of Experiment 5 (OUT1 Configuration ticked, Output Buffer Enable, Trigger None).

3. Waveform selection: In Core/Src/main.c (`stm/dac.c` in the course repository) set #define WAVE WAVE_RAMP. Only the selected block is compiled.

4. Source implementation: In the endless loop write every code from 0 to 4095 with HAL_DAC_SetValue(), then write 0 to reset the output.

5. Build: Build the project and confirm zero errors.

6. Probe the output: Connect the oscilloscope probe to PA4 (DAC_OUT1) on the board header and the ground clip to GND. Set the channel attenuation to match the probe (10×).

7. Flash and verify: Program the board, run it and record the shape, minimum and maximum voltage and period of the waveform.

**Code**

```c
/* AUTHOR: IMMANUEL DAVID
REF: GTE-FD-01
PROJECT: DAC RAMP WAVE — NUCLEO-F767ZI (LAB 8) */
#include "main.h"
DAC_HandleTypeDef hdac;
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_DAC_Init(void);

int main(void)
{
    HAL_Init();
    SystemClock_Config();
    /* Initialize all configured peripherals */
    MX_GPIO_Init();
    MX_DAC_Init();
    /* USER CODE BEGIN 2 */
    HAL_DAC_Start(&hdac, DAC_CHANNEL_1);
    /* USER CODE END 2 */
    /* USER CODE BEGIN WHILE */
    uint32_t dacValue = 0;
    while (1)
    {
        uint32_t i;
        /* RISING RAMP: 0 TO 4095 */
        for (i = 0; i <= 4095; i++)
        {
            dacValue = i;
            HAL_DAC_SetValue(&hdac,
                             DAC_CHANNEL_1,
                             DAC_ALIGN_12B_R,
                             dacValue);
        }
        /* SUDDENLY RESET TO ZERO */
        dacValue = 0;
        HAL_DAC_SetValue(&hdac,
                         DAC_CHANNEL_1,
                         DAC_ALIGN_12B_R,
                         dacValue);
    }
    /* USER CODE END WHILE */
}

/* SystemClock_Config(), MX_DAC_Init() and MX_GPIO_Init() are identical to Experiment 5 */
/* End of File */
```

**What you should see**

Waveform shape: A sawtooth: a linear rise through all 4096 codes followed by an immediate return to zero.

Amplitude: Close to 0 V to 3.3 V, limited by the buffered output to about 0.2 V to 3.1 V.

Period: Set only by 4096 executions of the loop body, so it depends on the core clock and the compiler optimisation level. Dividing the measured period by 4096 gives the time per HAL_DAC_SetValue() call.

Falling edge: The reset is a single write, so the fall is limited only by the settling time of the DAC buffer.

---

<a id="s12"></a>

### S12. DAC staircase (MANUAL B Exp 7: DAC_STAIRCASE)

**Aim**

To generate a staircase voltage on PA4 (DAC_OUT1) of the STM32F767ZI by stepping the DAC code in increments of 512 LSB, holding each level for 100 ms, and descending again from full scale. The slow step rate makes every level visible and lets the exact sequence of codes produced by the program be compared directly with the waveform on the oscilloscope.

**Config**

| Parameter | Value | Effect |
| :-: | :-: | :-: |
| Mode | OUT1 Configuration | DAC channel 1 output on PA4 (DAC_OUT1) |
| OUT2 / External Trigger | Disabled | Channel 2 and external trigger input unused |
| Output Buffer | Enable | Low output impedance; usable swing about 0.2 V to VDDA − 0.2 V |
| Trigger | None | Each value written to DHR12R1 moves to the output register one APB1 clock later |
| Data alignment (code) | DAC_ALIGN_12B_R | 12-bit right-aligned codes 0 to 4095 |
| System clock | HSE bypass 8 MHz → PLL (M 4, N 216, P 2) | SYSCLK = 216 MHz, APB1 = 54 MHz, APB2 = 108 MHz |

The same Device Configuration Tool set-up is used for all four STM32 DAC experiments (5 to 8); only the waveform code changes.

| Parameter | Value |
| :-: | :-: |
| Waveform selection | #define WAVE WAVE_STAIR |
| Code increment | 512 LSB (V_REF / 8 per step, about 412 mV at 3.3 V) |
| Hold time per level | HAL_Delay(100) — about 101 ms |
| Top level | Clamped to 4095 |

**Steps**

1. Project setup: Open the DAC project in STM32CubeIDE, targeting the NUCLEO-F767ZI.

2. Configuration check: In the .ioc file confirm the DAC settings of Experiment 5 (OUT1 Configuration ticked, Output Buffer Enable, Trigger None).

3. Waveform selection: In Core/Src/main.c (`stm/dac.c` in the course repository) set #define WAVE WAVE_STAIR. Only the selected block is compiled.

4. Source implementation: In the outer loop write dacValue, add 512 and wait 100 ms. When the value reaches 4095, clamp it and enter the inner loop, which writes the value, waits 100 ms and subtracts 512 until it reaches 0.

5. Build: Build the project and confirm zero errors.

6. Probe the output: Connect the oscilloscope probe to PA4 (DAC_OUT1) on the board header and the ground clip to GND. Set the channel attenuation to match the probe (10×).

7. Flash and verify: Program the board, run it and record the shape, minimum and maximum voltage and period of the waveform.

**Code**

```c
/* AUTHOR: IMMANUEL DAVID
REF: GTE-FD-01
PROJECT: DAC STAIRCASE WAVE — NUCLEO-F767ZI (LAB 7) */
#include "main.h"
DAC_HandleTypeDef hdac;
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_DAC_Init(void);

int main(void)
{
    HAL_Init();
    SystemClock_Config();
    /* Initialize all configured peripherals */
    MX_GPIO_Init();
    MX_DAC_Init();
    /* USER CODE BEGIN 2 */
    HAL_DAC_Start(&hdac, DAC_CHANNEL_1);
    /* USER CODE END 2 */
    /* USER CODE BEGIN WHILE */
    uint32_t dacValue = 0;
    while (1)
    {
        // Set current DAC output
        HAL_DAC_SetValue(&hdac, DAC_CHANNEL_1,
                         DAC_ALIGN_12B_R, dacValue);
        // Increase staircase
        dacValue = dacValue + 512;
        // If maximum is reached, start decreasing
        if (dacValue >= 4095)
        {
            dacValue = 4095;
            while (dacValue > 0)
            {
                HAL_DAC_SetValue(&hdac, DAC_CHANNEL_1,
                                 DAC_ALIGN_12B_R, dacValue);
                HAL_Delay(100);
                if (dacValue >= 512)
                    dacValue -= 512;
                else
                    dacValue = 0;
            }
            dacValue = 0;
        }
        HAL_Delay(100);
    }
    /* USER CODE END WHILE */
}

/* SystemClock_Config(), MX_DAC_Init() and MX_GPIO_Init() are identical to Experiment 5 */
/* End of File */
```

**What you should see**

Rising part: Seven levels — codes 0, 512, 1024, 1536, 2048, 2560 and 3072 — each held for about 100 ms.

Top step: Code 3584 is written but replaced by 4095 within microseconds, because the outer loop clamps and enters the inner loop before any delay. The last rising step is therefore twice as tall (3072 → 4095).

Falling part: Eight levels — 4095, 3583, 3071, 2559, 2047, 1535, 1023 and 511 — each held for about 100 ms. Level 511 is held for about 200 ms because the outer loop waits once more before writing 0.

Period: 16 delays of about 101 ms, i.e. about 1.6 s (about 0.62 Hz). The rising and falling levels are offset by one code (for example 3072 against 3071), so the staircase is not exactly symmetric.

---

<a id="mpu"></a>

## 3. MPU: STM32MP135 (Linux, Python)

<a id="m1"></a>

### M1. Wi-Fi configuration (wlan0) (NEW: standard OpenSTLinux steps, same files your board uses)

No program here: you make two small config files and start two services. Do it on the board's serial console (`minicom -D /dev/ttyACM0 -b 115200`, login `root`), because there is no network yet.

**Step 1. See the Wi-Fi interface and scan**
```sh
ip link                          # wlan0 must be in the list
ip link set wlan0 up             # switch the radio on (old style: ifconfig wlan0 up)
iw dev wlan0 scan | grep SSID    # your network must appear (the board is 2.4 GHz only)
```

**Step 2. Tell systemd-networkd to use DHCP on wlan0**
```sh
cat > /lib/systemd/network/51-wireless.network << 'EOT'
[Match]
Name=wlan0

[Network]
DHCP=ipv4
EOT
```

**Step 3. Put the network name and password in the wpa_supplicant file**
```sh
mkdir -p /etc/wpa_supplicant
cat > /etc/wpa_supplicant/wpa_supplicant-wlan0.conf << 'EOT'
ctrl_interface=/var/run/wpa_supplicant
eapol_version=1
ap_scan=1
fast_reauth=1
EOT
wpa_passphrase "YOUR_SSID" "YOUR_PASSWORD" >> /etc/wpa_supplicant/wpa_supplicant-wlan0.conf
cat /etc/wpa_supplicant/wpa_supplicant-wlan0.conf      # check: a network={ ssid="..." psk=... } block was added
```

**Step 4. Start it now and at every boot**
```sh
systemctl enable wpa_supplicant@wlan0.service
systemctl restart systemd-networkd.service
systemctl restart wpa_supplicant@wlan0.service
```

**Step 5. Check**
```sh
iw dev wlan0 link                # "Connected to xx:xx... SSID: YOUR_SSID"
ip addr show wlan0               # an "inet 192.168.x.x" line = you got an IP address
ping -c 3 8.8.8.8
```
From the PC you can now use `ssh root@<that ip>` and WinSCP.

**The config file you are asked about** is `/etc/wpa_supplicant/wpa_supplicant-wlan0.conf`. After step 3 it looks like:
```
ctrl_interface=/var/run/wpa_supplicant
eapol_version=1
ap_scan=1
fast_reauth=1
network={
	ssid="YOUR_SSID"
	#psk="YOUR_PASSWORD"
	psk=2f6c...long hex key...
}
```

**If it does not connect**
- Network not in the scan: it is 5 GHz. Switch the hotspot to **2.4 GHz** (this happened on your friend's board on 24 Nov).
- Hidden network: add `scan_ssid=1` inside the `network={ }` block.
- Wrong password: `journalctl -u wpa_supplicant@wlan0 | tail` shows `WRONG_KEY`.
- A second network: run the `wpa_passphrase … >>` line again; the board joins whichever is in range.
- After editing the file: `systemctl restart wpa_supplicant@wlan0.service`.

**Viva:** wpa_supplicant does the WPA2 handshake (authentication); systemd-networkd then asks for an IP address by DHCP. `wlan0` is the name of the first wireless interface; `wpa_passphrase` turns SSID + password into the 256-bit PSK.

---

<a id="m2"></a>

### M2. GTK window (MANUAL A Exp 20: GTK)

**Aim**

To build and run a graphical user interface on the STM32MP135 under OpenSTLinux using GTK 3 through the PyGObject bindings, and to display it on the board’s own panel under the Weston compositor. The application presents a window containing a prompt label, a single-line text entry and a Submit button; pressing the button reads the text out of the entry and echoes it back into a result label rendered in blue using Pango markup. The exercise establishes the signal-and-callback model that every GTK application is built on, and shows that an application processor running a full Linux graphics stack can host a local operator interface without any external display hardware.

**Config**

No peripheral configuration is required on the target. The only preparation is to install the library used by this experiment into the activated virtual environment:

pip install PyGObject

**Steps**

1. Network connection: Power the board. Once the Wi-Fi link is up the board joins the network automatically; note the IP address it has been given.

2. SSH session: From Windows PowerShell open a shell on the target with ssh root@\<ip\>.

3. File transfer session: Open WinSCP and connect to the same target, entering root as the user name and \<ip\> as the host name.

4. Create the virtual environment: In the PowerShell session create the environment for this experiment with python3 -m venv gtk.

5. Activate the virtual environment: Activate it with source gtk/bin/activate, so that the introspection bindings installed in it are on the import path.

6. Create the source file: In WinSCP create GTK.py inside the project folder, open it in the editor, enter the listing of section 20.5 and save it.

7. Select the toolkit version: Call gi.require_version("Gtk", "3.0") before importing Gtk, so that the introspection layer binds to GTK 3 and not to any other version present on the system.

8. Build the window: Derive STM32App from Gtk.Window, set the title, the default size of 350 x 200 and a border width of 10, and add a vertical Gtk.Box as the single child.

9. Add the widgets: Pack the prompt label, the entry, the Submit button and the empty result label into the box in that order, and enable Pango markup on the result label with set_use_markup(True).

10. Connect the signal: Connect the button’s "clicked" signal to on_submit_clicked, which reads the entry with get_text() and writes the formatted markup into the result label with set_markup().

11. Enter the main loop: Instantiate the window, connect its "destroy" signal to Gtk.main_quit, make the widgets visible with win.show_all() and hand control to the toolkit with Gtk.main().

12. Run and verify: In the PowerShell session run python3 GTK.py, type text into the entry on the board panel and press Submit.

**Code**

`GTK.py`

```python
import gi
gi.require_version("Gtk", "3.0")
from gi.repository import Gtk
 
class STM32App(Gtk.Window):
    def __init__(self):
        Gtk.Window.__init__(self, title="STM32 GTK Test")
        self.set_default_size(350, 200)
        self.set_border_width(10)
 
        vbox = Gtk.Box(orientation=Gtk.Orientation.VERTICAL, spacing=10)
        self.add(vbox)
 
        label = Gtk.Label(label="Enter something:")
        vbox.pack_start(label, False, False, 0)
 
        self.entry = Gtk.Entry()
        vbox.pack_start(self.entry, False, False, 0)
 
        button = Gtk.Button(label="Submit")
        button.connect("clicked", self.on_submit_clicked)
        vbox.pack_start(button, False, False, 0)
 
        self.result_label = Gtk.Label(label="")
        self.result_label.set_use_markup(True)
        vbox.pack_start(self.result_label, False, False, 0)
 
    def on_submit_clicked(self, widget):
        text = self.entry.get_text()
        self.result_label.set_markup(
            f'<span foreground="blue">You typed: {text}</span>'
        )
 
win = STM32App()
win.connect("destroy", Gtk.main_quit)
win.show_all()
Gtk.main()
```

**What you should see**

Window: A 350 x 200 window titled "STM32 GTK Test" appears on the board panel, containing the prompt "Enter something:", an empty text entry and a Submit button.

Echo: After typing into the entry and pressing Submit, the line "You typed: " followed by the entered text appears below the button in blue.

Repeat: Changing the text and pressing Submit again replaces the previous result rather than adding to it, because set_markup() overwrites the label contents.

Exit: Closing the window ends the program cleanly, because the "destroy" signal is connected to Gtk.main_quit.

---

<a id="m3"></a>

### M3. MQTT publish / subscribe (MANUAL A Exp 21: MQTT)

**Aim**

To publish and subscribe to messages from the STM32MP135 over MQTT using the Eclipse Paho Python client and a public broker, establishing the publish-subscribe pattern that carries telemetry from an edge device to a cloud or plant-floor application. Two programs are written. The publisher connects to the broker, waits for the connection callback and sends a payload to a topic at quality of service 1, printing the message identifier returned by the broker acknowledgement. The subscriber connects to the same broker, subscribes to its topic from inside the connect callback and then prints the topic and payload of every message it receives.

**Config**

No peripheral configuration is required on the target. The only preparation is to install the library used by this experiment into the activated virtual environment:

pip install paho-mqtt

**Steps**

1. Network connection: Power the board. Once the Wi-Fi link is up the board joins the network automatically; note the IP address it has been given.

2. SSH session: From Windows PowerShell open a shell on the target with ssh root@\<ip\>.

3. File transfer session: Open WinSCP and connect to the same target, entering root as the user name and \<ip\> as the host name.

4. Create the virtual environment: In the PowerShell session create the environment for this experiment with python3 -m venv mqtt.

5. Activate the virtual environment: Activate it with source mqtt/bin/activate, so that the paho package installed in it is on the import path.

6. Create the source files: In WinSCP create mqtt_client.py and mqtt_sub.py inside the project folder, open each in the editor, enter the listings of section 21.5 and save them.

7. Define the connection: Set the broker hostname, the port and the topic as module-level constants at the top of each script.

8. Write the callbacks: Define on_connect to report success when the reason code is zero and the failure code otherwise, and on_publish to print the message identifier of each acknowledged publication. In the subscriber, call client.subscribe() from inside on_connect so that the subscription is re-established automatically after any reconnection.

9. Create the client: Instantiate mqtt.Client with CallbackAPIVersion.VERSION2 and the client identifier, then attach the callbacks to the on_connect, on_publish and on_message attributes.

10. Connect: Call client.connect(BROKER, PORT, keepalive=60).

11. Run the network loop: In the publisher start the background network thread with loop_start(), publish the payload at qos=1, and stop the loop and disconnect in the finally block. In the subscriber call loop_forever(), which blocks and dispatches incoming messages.

12. Verify: In the PowerShell session run the subscriber first, then the publisher, and confirm the connection and publication messages on the console. A third-party MQTT client subscribed to the same topic can be used to confirm that the payload reached the broker.

**Code**

`mqtt_client.py (publisher)`

```python
import paho.mqtt.client as mqtt
import time
 
BROKER ="broker.hivemq.com"
PORT = 1883
TOPIC ="testing/PES"
 
def on_connect(client, userdata, flags, reason_code, properties):
        if reason_code==0:
                print("Connected to broker")
        else:
                print(f"Connect faild:{reason_code}")
 
def on_publish(client, userdata, mid, reason_code, properties):
        print(f"Pblished, mid={mid}")
 
client =mqtt.Client(mqtt.CallbackAPIVersion.VERSION2, client_id="plc-publisher")
client.on_connect=on_connect
client.on_publish =on_publish
 
client.connect(BROKER, PORT, keepalive=60)
client.loop_start()
 
try:
        payload ="hello from emo"
        client.publish(TOPIC, payload, qos=1)
except KeyboardInterrupt:
        pass
finally:
        client.loop_stop()
        client.disconnect()
```

`mqtt_sub.py (subscriber)`

```python
import paho.mqtt.client as mqtt
 
BROKER ="broker.hivemq.com"
PORT =1883
TOPIC ="testing/PES/Sub"
 
def on_connect(client, userdata, flags, reason_code, properties):
        if reason_code==0:
                print("connected to broker")
                client.subscribe(TOPIC, qos=1)
        else:
                print(f"commect failed: {reason_code}")
 
def on_message(client, userdata, msg):
        print(msg.topic, msg.payload.decode())
 
client = mqtt.Client(mqtt.CallbackAPIVersion.VERSION2, client_id="plc-subscriber")
client.on_connect =on_connect
client.on_message = on_message
 
client.connect(BROKER, PORT, keepalive=60)
client.loop_forever()
```

**What you should see**

Connection: The publisher prints "Connected to broker" once the broker accepts the session with reason code zero.

Publication acknowledgement: The on_publish callback prints "Pblished, mid=1" when the broker acknowledges the first message of the session at quality of service 1.

Subscriber: The subscriber prints "connected to broker" and then one line per received message containing the topic followed by the decoded payload.

**Tips for the demo**
- Start the **subscriber first**, then the publisher, in two SSH windows.
- The two class files use different topics (`testing/PES` and `testing/PES/Sub`), so the subscriber will not show the publisher's message. For an end-to-end demo make `TOPIC` the same in both.
- The publisher sends immediately after `loop_start()`, sometimes before the connection is up, and then exits. If nothing arrives, add `time.sleep(2)` after `client.loop_start()` and again after `client.publish(...)`.
- Needs internet (public broker `broker.hivemq.com`, port 1883): do M1 (Wi-Fi) first. `pip install paho-mqtt` gives version 2, which is why `mqtt.CallbackAPIVersion.VERSION2` is in `Client(...)`.

---

<a id="m4"></a>

### M4. Snap7: read a Siemens S7 PLC over Ethernet (REPO: `mpu/plc.py`)

**Config (no file to generate; 3 things must match the PLC)**

| Item | Value |
|---|---|
| Library | `pip install python-snap7` (in the venv) |
| PLC address | `PLC_IP = "192.168.0.1"`, `RACK = 0`, `SLOT = 1` (S7-1200 / S7-1500: rack 0, slot 1) |
| Board address | same subnet as the PLC, e.g. `ip addr add 192.168.0.50/24 dev end0` (`ip link` shows the Ethernet name: `end0` or `eth0`), then `ping 192.168.0.1` |
| PLC side (TIA Portal) | Protection → "Permit access with PUT/GET" ticked; the data block has "Optimized block access" **un**ticked |
| Port | S7 protocol = TCP port **102** |

**Steps**
1. Ethernet cable board ↔ PLC (or the same switch), set the board IP, `ping` the PLC.
2. `python3 -m venv snap7env && source snap7env/bin/activate && pip install python-snap7`
3. Save the code as **`plc_read.py`** (not `snap7.py`, or `import snap7` imports your own file) and run `python3 plc_read.py`.

**Short version (the whole idea in 12 lines)**
```python
import snap7
from snap7.util import get_int, get_dint, get_real

client = snap7.client.Client()
client.connect("192.168.0.1", 0, 1)          # ip, rack, slot
print("connected:", client.get_connected())

data = client.db_read(2, 0, 60)              # DB number 2, start byte 0, 60 bytes
print("Int  at byte 0 :", get_int(data, 0))  # INT  = 2 bytes
print("DInt at byte 20:", get_dint(data, 20))# DINT = 4 bytes
print("Real at byte 52:", get_real(data, 52))# REAL = 4 bytes, IEEE float
client.disconnect()
```

**Full class code** (reads DB2 = settings and DB3 = live data of the mixing plant and prints every tag)

```python
import snap7
from snap7.util import get_int, get_real, get_dint

# PLC Connection Parameters
PLC_IP = "192.168.0.1"
RACK = 0
SLOT = 1

def get_plc_data():
    client = snap7.client.Client()

    try:
        client.connect(PLC_IP, RACK, SLOT)
        if not client.get_connected():
            print(f"Failed to connect to PLC at {PLC_IP}")
            return

        print(f"Connected to {PLC_IP}. Fetching data...")

        # --- READ DB2 (Configurations) ---
        # Size per datasheet: offset 56 (Real, 4 bytes) + 4 = 60 bytes
        db2_raw = client.db_read(2, 0, 60)
        db2_data = {
            "MixingRatio_Height_RawMatTk1":  (get_int(db2_raw, 0),  "mm"),
            "MixingRatio_Height_RawMatTk2":  (get_int(db2_raw, 2),  "mm"),
            "MixingRatio_Height_RawMatTk3":  (get_int(db2_raw, 4),  "mm"),
            "MixingRatio_Height_RawMatTk4":  (get_int(db2_raw, 6),  "mm"),
            "MixingRatio_Height_HotWaterTk": (get_int(db2_raw, 8),  "mm"),
            "MixingRatio_Perc_RawMatTk1":    (get_int(db2_raw, 10), "%"),
            "MixingRatio_Perc_RawMatTk2":    (get_int(db2_raw, 12), "%"),
            "MixingRatio_Perc_RawMatTk3":    (get_int(db2_raw, 14), "%"),
            "MixingRatio_Perc_RawMatTk4":    (get_int(db2_raw, 16), "%"),
            "MixingRatio_Perc_HotWaterTk":   (get_int(db2_raw, 18), "%"),
            "DelayBetweenSequence":          (get_dint(db2_raw, 20), "ms"),
            "MixingTk_Agitator_On":          (get_dint(db2_raw, 24), "ms"),
            "HotReacDeepTk_Agitator_On":     (get_dint(db2_raw, 28), "ms"),
            "ColdReacDeepTk_Agitator_On":    (get_dint(db2_raw, 32), "ms"),
            "MixingTk_Pump_On":              (get_dint(db2_raw, 36), "ms"),
            "HotWaterTk_DirectPump_On":      (get_dint(db2_raw, 40), "ms"),
            "HotWaterTk_CondPump_On":        (get_dint(db2_raw, 44), "ms"),
            "ReturnLine_Pump_On":            (get_dint(db2_raw, 48), "ms"),
            "GeyserSetPoint_Temp":           (get_real(db2_raw, 52), "C"),
            "GeyserSetPoint_Differential":   (get_real(db2_raw, 56), "C"),
        }

        # --- READ DB3 (Full Data) ---
        # Size per datasheet: last field (Elapsed_HotWaterTk_ReturnPump_On)
        # is a DInt at offset 320 -> 320 + 4 = 324 bytes
        db3_raw = client.db_read(3, 0, 324)
        db3_data = {
            # Current Levels
            "Lvl_Height_RawMatTk1":  (get_int(db3_raw, 0),  "mm"),
            "Lvl_Height_RawMatTk2":  (get_int(db3_raw, 2),  "mm"),
            "Lvl_Height_RawMatTk3":  (get_int(db3_raw, 4),  "mm"),
            "Lvl_Height_RawMatTk4":  (get_int(db3_raw, 6),  "mm"),
            "Lvl_Height_HotwaterTk": (get_int(db3_raw, 8),  "mm"),
            "Lvl_Perc_RawMatTk1":    (get_int(db3_raw, 10), "%"),
            "Lvl_Perc_RawMatTk2":    (get_int(db3_raw, 12), "%"),
            "Lvl_Perc_RawMatTk3":    (get_int(db3_raw, 14), "%"),
            "Lvl_Perc_RawMatTk4":    (get_int(db3_raw, 16), "%"),
            "Lvl_Perc_HotwaterTk":   (get_int(db3_raw, 18), "%"),

            # Pressures
            "Press_MixingTk":     (get_real(db3_raw, 20), "bar"),
            "Press_ReacDeepTk1":  (get_real(db3_raw, 24), "bar"),
            "Press_ReacDeepTk2":  (get_real(db3_raw, 28), "bar"),
            "Press_ReturnLine":   (get_real(db3_raw, 32), "bar"),

            # Temperatures
            "Temp_PHE_In":            (get_real(db3_raw, 36), "C"),
            "Temp_PHE_Out":           (get_real(db3_raw, 40), "C"),
            "Temp_ShellTube_In":      (get_real(db3_raw, 44), "C"),
            "Temp_ShellTube_Out":     (get_real(db3_raw, 48), "C"),
            "Temp_HotReacDeepTk_In":  (get_real(db3_raw, 52), "C"),
            "Temp_Geyser_Out":        (get_real(db3_raw, 56), "C"),

            # Previous Levels (Height)
            "Prev_Height_RawMatTk1":   (get_int(db3_raw, 60), "mm"),
            "Prev_Height_RawMatTk2":   (get_int(db3_raw, 62), "mm"),
            "Prev_Height_RawMatTk3":   (get_int(db3_raw, 64), "mm"),
            "Prev_Height_RawMatTk4":   (get_int(db3_raw, 66), "mm"),
            "Prev_Height_HotwaterTk":  (get_int(db3_raw, 68), "mm"),

            # Previous Levels (Percentage)
            # NOTE: datasheet lists Tk3=68 and Tk4=72 (duplicate offsets,
            # almost certainly a typo). Continuing the sequence at 74/76/78
            # until confirmed with the PLC programmer.
            "Prev_Perc_RawMatTk1":    (get_int(db3_raw, 70), "%"),
            "Prev_Perc_RawMatTk2":    (get_int(db3_raw, 72), "%"),
            "Prev_Perc_RawMatTk3":    (get_int(db3_raw, 74), "%"),   # UNCONFIRMED - see note
            "Prev_Perc_RawMatTk4":    (get_int(db3_raw, 76), "%"),   # UNCONFIRMED - see note
            "Prev_Perc_HotwaterTk":   (get_int(db3_raw, 78), "%"),   # UNCONFIRMED - see note

            # Main Energy Meter
            "Main_Energy": (get_real(db3_raw, 80),  "Wh"),
            "Main_V_R":    (get_real(db3_raw, 84),  "V"),
            "Main_V_Y":    (get_real(db3_raw, 88),  "V"),
            "Main_V_B":    (get_real(db3_raw, 92),  "V"),
            "Main_I_R":    (get_real(db3_raw, 96),  "A"),
            "Main_I_Y":    (get_real(db3_raw, 100), "A"),
            "Main_I_B":    (get_real(db3_raw, 104), "A"),
            "Main_PF_R":   (get_real(db3_raw, 108), "-"),
            "Main_PF_Y":   (get_real(db3_raw, 112), "-"),
            "Main_PF_B":   (get_real(db3_raw, 116), "-"),
            "Main_P_R":    (get_real(db3_raw, 120), "W"),
            "Main_P_Y":    (get_real(db3_raw, 124), "W"),
            "Main_P_B":    (get_real(db3_raw, 128), "W"),

            # Stage 1 Energy Meter
            "S1_Energy": (get_real(db3_raw, 132), "Wh"),
            "S1_V_R":    (get_real(db3_raw, 136), "V"),
            "S1_V_Y":    (get_real(db3_raw, 140), "V"),
            "S1_V_B":    (get_real(db3_raw, 144), "V"),
            "S1_I_R":    (get_real(db3_raw, 148), "A"),
            "S1_I_Y":    (get_real(db3_raw, 152), "A"),
            "S1_I_B":    (get_real(db3_raw, 156), "A"),
            "S1_PF_R":   (get_real(db3_raw, 160), "-"),
            "S1_PF_Y":   (get_real(db3_raw, 164), "-"),
            "S1_PF_B":   (get_real(db3_raw, 168), "-"),
            "S1_P_R":    (get_real(db3_raw, 172), "W"),
            "S1_P_Y":    (get_real(db3_raw, 176), "W"),
            "S1_P_B":    (get_real(db3_raw, 180), "W"),

            # Stage 2 Energy Meter
            "S2_Energy": (get_real(db3_raw, 184), "Wh"),
            "S2_V_R":    (get_real(db3_raw, 188), "V"),
            "S2_V_Y":    (get_real(db3_raw, 192), "V"),
            "S2_V_B":    (get_real(db3_raw, 196), "V"),
            "S2_I_R":    (get_real(db3_raw, 200), "A"),
            "S2_I_Y":    (get_real(db3_raw, 204), "A"),
            "S2_I_B":    (get_real(db3_raw, 208), "A"),
            "S2_PF_R":   (get_real(db3_raw, 212), "-"),
            "S2_PF_Y":   (get_real(db3_raw, 216), "-"),
            "S2_PF_B":   (get_real(db3_raw, 220), "-"),
            "S2_P_R":    (get_real(db3_raw, 224), "W"),
            "S2_P_Y":    (get_real(db3_raw, 228), "W"),
            "S2_P_B":    (get_real(db3_raw, 232), "W"),

            # Config Snapshot (echoed from DB2, read-only verification)
            "Snap_MixHeight_RawMatTk1":  (get_int(db3_raw, 236), "mm"),
            "Snap_MixHeight_RawMatTk2":  (get_int(db3_raw, 238), "mm"),
            "Snap_MixHeight_RawMatTk3":  (get_int(db3_raw, 240), "mm"),
            "Snap_MixHeight_RawMatTk4":  (get_int(db3_raw, 242), "mm"),
            "Snap_MixHeight_HotwaterTk": (get_int(db3_raw, 244), "mm"),
            "Snap_MixPerc_RawMatTk1":    (get_int(db3_raw, 246), "%"),
            "Snap_MixPerc_RawMatTk2":    (get_int(db3_raw, 248), "%"),
            "Snap_MixPerc_RawMatTk3":    (get_int(db3_raw, 250), "%"),
            "Snap_MixPerc_RawMatTk4":    (get_int(db3_raw, 252), "%"),
            "Snap_MixPerc_HotwaterTk":   (get_int(db3_raw, 254), "%"),
            "Snap_DelayBetweenSequence":         (get_dint(db3_raw, 256), "ms"),
            "Snap_MixingTk_Agitator_On":         (get_dint(db3_raw, 260), "ms"),
            "Snap_HotReacDeepTk_Agitator_On":    (get_dint(db3_raw, 264), "ms"),
            "Snap_ColdReacDeepTk_Agitator_On":   (get_dint(db3_raw, 268), "ms"),
            "Snap_MixingTk_Pump_On":             (get_dint(db3_raw, 272), "ms"),
            "Snap_HotWaterTk_DirectPump_On":     (get_dint(db3_raw, 276), "ms"),
            "Snap_HotWaterTk_CondPump_On":       (get_dint(db3_raw, 280), "ms"),
            "Snap_ReturnLine_Pump_On":           (get_dint(db3_raw, 284), "ms"),

            # Elapsed Times
            "Elapsed_DelayBetweenSequence":         (get_dint(db3_raw, 288), "ms"),
            "Elapsed_MixingTk_Agitator_On":         (get_dint(db3_raw, 292), "ms"),
            "Elapsed_HotReacDeepTk_Agitator_On":    (get_dint(db3_raw, 296), "ms"),
            "Elapsed_ColdReacDeepTk_Agitator_On":   (get_dint(db3_raw, 300), "ms"),
            "Elapsed_MixingTk_Pump_On":             (get_dint(db3_raw, 304), "ms"),
            "Elapsed_HotWaterTk_DirectPump_On":     (get_dint(db3_raw, 308), "ms"),
            "Elapsed_HotWaterTk_CondPump_On":       (get_dint(db3_raw, 312), "ms"),
            "Elapsed_ReturnLine_Pump_On":           (get_dint(db3_raw, 316), "ms"),
            "Elapsed_HotWaterTk_ReturnPump_On":     (get_dint(db3_raw, 320), "ms"),
        }

        # --- OUTPUT ---
        print("\n=== [DB2 CONFIGURATIONS] ===")
        for key, (val, unit) in db2_data.items():
            print(f"{key:35} : {val} {unit}")

        print("\n=== [DB3 LIVE DATA] ===")
        for key, (val, unit) in db3_data.items():
            print(f"{key:35} : {val} {unit}")

    except Exception as e:
        print(f"Error: {e}")

    finally:
        if client.get_connected():
            client.disconnect()

if __name__ == "__main__":
    get_plc_data()
```

**What you should see**
```
Connected to 192.168.0.1. Fetching data...

=== [DB2 CONFIGURATIONS] ===
MixingRatio_Height_RawMatTk1        : 50 mm
MixingRatio_Height_RawMatTk2        : 30 mm
...
=== [DB3 LIVE DATA] ===
...
```

**Viva:** `db_read(db, start, size)` returns raw bytes; S7 data is **big-endian**, and `get_int` / `get_dint` / `get_real` decode it at a byte offset taken from the DB layout in TIA Portal (INT 2 bytes, DINT 4, REAL 4). Snap7 speaks the S7 protocol (ISO-on-TCP, port 102). `Error: ... unreachable peer` = wrong IP / cable; `function refused by CPU` = PUT/GET not enabled.

---

<a id="m5"></a>

### M5. LED blink (libgpiod) (MANUAL A Exp 19: LED_BLINK)

**Aim**

To drive a general-purpose output pin of the STM32MP135 from user space under OpenSTLinux using the libgpiod version 2 Python bindings, and to blink the attached LED with a half-second half-period. Unlike the bare-metal experiments earlier in this manual, no register is written directly: the kernel owns the GPIO controller, and the application requests a line from the character device /dev/gpiochip9, declares the direction it wants and then sets the logical value. The exercise establishes the user-space GPIO model — request, configure, drive, release — and the context manager that guarantees the line is handed back to the kernel when the program ends.

**Config**

No peripheral configuration is required on the target. The only preparation is to install the library used by this experiment into the activated virtual environment:

pip install gpiod

**Steps**

1. Network connection: Power the board. Once the Wi-Fi link is up the board joins the network automatically; note the IP address it has been given.

2. SSH session: From Windows PowerShell open a shell on the target with ssh root@\<ip\>.

3. File transfer session: Open WinSCP and connect to the same target, entering root as the user name and \<ip\> as the host name.

4. Create the virtual environment: In the PowerShell session create the environment for this experiment with python3 -m venv led_blink.

5. Activate the virtual environment: Activate it with source led_blink/bin/activate, so that the gpiod module installed in it is on the import path.

6. Create the source file: In WinSCP create led_blink.py inside the project folder, open it in the editor, enter the listing of section 19.5 and save it.

7. Identify the line: On the target run gpiodetect to list the GPIO character devices and gpioinfo /dev/gpiochip9 to confirm that line 15 is free and unclaimed.

8. Wire the LED: Connect the anode of the LED through a series resistor to the pin that line 15 of gpiochip9 maps to, and the cathode to ground.

9. Request the line: Call gpiod.request_lines() with the chip path, a consumer label and a config dictionary mapping the tuple (15,) to LineSettings(direction=Direction.OUTPUT), inside a with statement so that the request is released automatically.

10. Blink: In the endless loop set the line ACTIVE, sleep 0.5 s, set it INACTIVE and sleep 0.5 s again, and catch KeyboardInterrupt to drive the line INACTIVE when the script is stopped with Ctrl-C.

11. Run and verify: In the PowerShell session run python3 led_blink.py and observe the LED.

**Code**

`led_blink.py`

```python
import gpiod
import time
from gpiod.line import Direction, Value
 
with gpiod.request_lines(
    '/dev/gpiochip9',
    consumer="blink",
    config={
        (15,): gpiod.LineSettings(direction=Direction.OUTPUT)
    }
) as request:
    try:
        while True:
            request.set_value(15, Value.ACTIVE)
            time.sleep(0.5)
            request.set_value(15, Value.INACTIVE)
            time.sleep(0.5)
    except KeyboardInterrupt:
        request.set_value(15, Value.INACTIVE)
```

**What you should see**

Steady blink: The LED alternates on and off with a half-second in each state, giving a 1 Hz blink at 50 % duty cycle.

Continuous operation: The pattern continues indefinitely because the loop has no exit condition other than an interrupt.

Clean stop: Pressing Ctrl-C leaves the LED off rather than frozen in the on state, and the line is released back to the kernel.

Line ownership: While the script is running, gpioinfo reports line 15 as used with the consumer label "blink".

---

<a id="m6"></a>

### M6. pymodbus (Modbus RTU master) (MANUAL A Exp 22: PYMODBUS)

**Aim**

To implement a Modbus RTU master on the STM32MP135 in Python using the pymodbus library, writing a pattern of coils to a slave device over a serial link and reading the coil states back for verification. The experiment is the Linux counterpart of the C2000 Modbus exercise earlier in this manual: the same protocol, the same function codes and the same relay module, reached through a high-level library and a Linux tty device instead of a driverlib SCI instance, which makes the contrast between a bare-metal and an application-processor implementation of the same task explicit.

**Config**

No peripheral configuration is required on the target. The only preparation is to install the library used by this experiment into the activated virtual environment:

pip install pymodbus

**Steps**

1. Network connection: Power the board. Once the Wi-Fi link is up the board joins the network automatically; note the IP address it has been given.

2. SSH session: From Windows PowerShell open a shell on the target with ssh root@\<ip\>.

3. File transfer session: Open WinSCP and connect to the same target, entering root as the user name and \<ip\> as the host name.

4. Create the virtual environment: In the PowerShell session create the environment for this experiment with python3 -m venv pymodbus.

5. Activate the virtual environment: Activate it with source pymodbus/bin/activate, so that the pymodbus package installed in it is on the import path.

6. Create the source file: In WinSCP create pymodbus.py inside the project folder, open it in the editor, enter the listing of section 22.5 and save it.

7. Connect the adapter: Plug the USB-to-RS-485 adapter into the board and confirm with dmesg or ls /dev/ttyUSB\* that it enumerates as /dev/ttyUSB0. Ensure the user running the script has access to the device, either through membership of the dialout group or by running as root.

8. Wire the bus: Connect A and B of the adapter to the corresponding terminals of the relay module observing polarity, join the grounds, and confirm that the module is set to slave address 1 at 9600 baud 8-N-1.

9. Create the client: Instantiate ModbusSerialClient with the port, baud rate, parity, stop bits, byte size and timeout that match the slave configuration.

10. Open the connection: Call client.connect() and confirm that it returns True, which indicates that the serial port has been opened.

11. Write the coils: Call write_coils() with start address 0, the alternating value list and device_id=1, which the library encodes as a single function code 0x0F request.

12. Read back and verify: Call read_coils() with start address 0, a count of 16 and device_id=1, then test result.isError() and print result.bits to confirm the pattern. Close the port with client.close() when finished.

13. Run and verify: In the PowerShell session run python3 pymodbus.py and observe the relay module.

**Code**

`modbus_relay.py`

```python
from pymodbus.client import ModbusSerialClient
 
client = ModbusSerialClient(port="/dev/ttyUSB0", baudrate=9600, parity="N",
                            stopbits=1, bytesize=8, timeout=1)   # Create client object
client.connect()
 
client.write_coils(address=0, values=[0,1,0,1,0,1,0,1,0,1,0,1], device_id=1)
 
result = client.read_coils(address=0, count=16, device_id=1)
```

**What you should see**

Port opened: client.connect() returns True and the adapter transmit indicator flickers as each request is sent.

Coil actuation: The relay module actuates the alternating pattern on coils 0 to 11 — the even-numbered coils off and the odd-numbered coils on — which is audible as the relays operate.

Read-back: read_coils() returns a response whose bits attribute holds sixteen boolean values, the first twelve matching the pattern that was written.

**Tips for the demo**
- **Do not save the file as `pymodbus.py`** (the manual's procedure says so, but Python would then import your own file instead of the library: `No module named 'pymodbus.client'`). Use `modbus_relay.py`.
- The listing sends the frames but prints nothing. To show the result add at the end:
  ```python
  print(result.bits)
  client.close()
  ```
- `device_id=1` is the keyword of pymodbus 3.10 and newer. On an older pymodbus use `slave=1`.
- Check the adapter: `ls /dev/ttyUSB*` must show `/dev/ttyUSB0`. Relay board: address 1, 9600 8-N-1, A to A and B to B.

---

<a id="can"></a>

## 4. CAN training kit (STM32F103C8)

<a id="n1"></a>

### N1. CAN front light node (MANUAL B Exp 9: CAN_FRONT_LIGHT)

**Aim**

To implement the front-light node of the CAN Communication Training Kit on an STM32F103C8T6: a receive-only bxCAN node at 500 kbit/s that accepts the front-light command (standard identifier 0x106, one data byte) from the kit's master node and drives the active-low front light on PB4 from the FIFO 1 receive interrupt. The exercise covers bit-timing calculation, acceptance-filter set-up, interrupt-driven reception and verification of the frame on the bus with a logic analyser.

**Message Definition**

| Field | Value | Meaning |
| :-: | :-: | :-: |
| Identifier | 0x106 (standard, 11-bit) | Front-light command |
| DLC | 1 | One data byte |
| Data[0] = 0x01 | Light ON | PB4 driven low |
| Data[0] = any other value | Light OFF | PB4 driven high |
| Other identifiers | Ignored | Accepted by the filter but discarded in software |

**Config**

| Parameter | Value | Effect |
| :-: | :-: | :-: |
| SYS → Debug | Serial Wire | Releases PB4 (JTAG NJTRST) for use as a GPIO |
| RCC / clock | HSE 8 MHz crystal → PLL × 9 | SYSCLK = 72 MHz, APB1 = 36 MHz (CAN kernel clock) |
| CAN pins | PA11 = CAN_RX, PA12 = CAN_TX | Connected to the transceiver |
| Prescaler | 4 | Time quantum = 4 / 36 MHz = 111.1 ns |
| Time Quanta in Bit Segment 1 | 15 tq | Sample point = (1 + 15) / 18 = 88.9 % |
| Time Quanta in Bit Segment 2 | 2 tq | Bit time = 1 + 15 + 2 = 18 tq = 2 µs → 500 kbit/s |
| ReSynchronization Jump Width | 1 tq | Resynchronisation step |
| Operating Mode | Normal | Node takes part in arbitration and acknowledgement |
| Automatic Bus-Off Management | Enable | Node recovers from bus-off without software |
| Automatic Retransmission | Enable | Default bxCAN behaviour |
| NVIC | CAN RX1 interrupt enabled | FIFO 1 message pending → HAL_CAN_RxFifo1MsgPendingCallback() |
| Filter bank 0 (in code) | 32-bit ID/mask, ID = 0, mask = 0, FIFO 1 | Accepts every frame into FIFO 1 |
| PB4 | GPIO_Output, push-pull, initial level High | Front light OFF at reset (active low) |

The bxCAN peripheral of the STM32F103 receives nothing until at least one acceptance filter is active, so the code sets up filter bank 0 in ID/mask mode with an all-zero mask. Every identifier is accepted into FIFO 1 and the callback checks the identifier and length in software.

The screenshot is taken from the front-door node project of the same training kit (CAN_frontdoor.ioc). Its CAN settings are identical to the front-light node; only the GPIO assignment differs (the front light uses PB4).

**Steps**

1. Project setup: Create an STM32CubeIDE project for the STM32F103C8T6.

2. System core: Under SYS set Debug to Serial Wire. Under RCC set the High Speed Clock to Crystal/Ceramic Resonator, and in Clock Configuration select HSE → PLL × 9 for SYSCLK = 72 MHz with APB1 ÷ 2 (36 MHz).

3. CAN: Enable CAN (PA11/PA12). Set Prescaler 4, Bit Segment 1 = 15 tq, Bit Segment 2 = 2 tq, SJW = 1 tq, Operating Mode Normal, and enable Automatic Bus-Off Management and Automatic Retransmission. Confirm that the tool reports a baud rate of 500 000 bit/s. Under NVIC Settings tick CAN RX1 interrupt.

4. GPIO: Set PB4 to GPIO_Output with an initial output level of High. Save to regenerate the code.

5. Filter: In USER CODE BEGIN CAN_Init 2 configure filter bank 0 in 32-bit ID/mask mode with ID and mask 0, assigned to FIFO 1, and call HAL_CAN_ConfigFilter().

6. Start and receive: In USER CODE BEGIN 2 call HAL_CAN_Start() and HAL_CAN_ActivateNotification(&hcan, CAN_IT_RX_FIFO1_MSG_PENDING). Implement HAL_CAN_RxFifo1MsgPendingCallback() to read the frame and set PB4 low for data 0x01 or high otherwise when the identifier is 0x106 and the DLC is 1.

7. Build and flash: Build with zero errors and program the node through the ST-LINK.

8. Connect and test: Connect the node to the kit's CAN bus (CANH, CANL, GND), operate the front-light switch on the master panel, and capture the bus traffic with the logic analyser.

**Code**

```c
/* AUTHOR: IMMANUEL DAVID
REF: GTE-FD-01
PROJECT: CAN FRONT LIGHT NODE — STM32F103C8T6 (LAB 9)
CAN 500 kbit/s on PA11/PA12, ID 0x106, data 1 = light ON; light on PB4, active low */
#include "main.h"
CAN_HandleTypeDef hcan;
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_CAN_Init(void);
/* USER CODE BEGIN 0 */
CAN_RxHeaderTypeDef RxHeader;
uint8_t RxData[8];
uint8_t frontlight = 0;

void HAL_CAN_RxFifo1MsgPendingCallback(CAN_HandleTypeDef *hcan)
{
    if (HAL_CAN_GetRxMessage(hcan, CAN_RX_FIFO1, &RxHeader, RxData) == HAL_OK)
    {
        if (RxHeader.StdId == 0x106 && RxHeader.DLC == 1)
        {
            frontlight = RxData[0];
            if (frontlight == 1)
            {
                HAL_GPIO_WritePin(GPIOB, GPIO_PIN_4, GPIO_PIN_RESET);
            }
            else
            {
                HAL_GPIO_WritePin(GPIOB, GPIO_PIN_4, GPIO_PIN_SET);
            }
        }
    }
}

/* USER CODE END 0 */
int main(void)
{
    HAL_Init();
    /* Configure the system clock */
    SystemClock_Config();
    /* Initialize all configured peripherals */
    MX_GPIO_Init();
    MX_CAN_Init();
    /* USER CODE BEGIN 2 */
    HAL_CAN_Start(&hcan);
    HAL_CAN_ActivateNotification(&hcan, CAN_IT_RX_FIFO1_MSG_PENDING);
    /* USER CODE END 2 */
    /* Infinite loop */
    /* USER CODE BEGIN WHILE */
    while (1)
    {
        /* USER CODE END WHILE */
        /* USER CODE BEGIN 3 */
    }
    /* USER CODE END 3 */
}

void SystemClock_Config(void)
{
    RCC_OscInitTypeDef RCC_OscInitStruct = {0};
    RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};
    RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
    RCC_OscInitStruct.HSEState = RCC_HSE_ON;
    RCC_OscInitStruct.HSEPredivValue = RCC_HSE_PREDIV_DIV1;
    RCC_OscInitStruct.HSIState = RCC_HSI_ON;
    RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
    RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
    RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL9;
    if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
    {
        Error_Handler();
    }
    RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
    RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
    RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
    RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
    RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;
    if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
    {
        Error_Handler();
    }
}

static void MX_CAN_Init(void)
{
    hcan.Instance = CAN1;
    hcan.Init.Prescaler = 4;
    hcan.Init.Mode = CAN_MODE_NORMAL;
    hcan.Init.SyncJumpWidth = CAN_SJW_1TQ;
    hcan.Init.TimeSeg1 = CAN_BS1_15TQ;
    hcan.Init.TimeSeg2 = CAN_BS2_2TQ;
    hcan.Init.TimeTriggeredMode = DISABLE;
    hcan.Init.AutoBusOff = ENABLE;
    hcan.Init.AutoWakeUp = DISABLE;
    hcan.Init.AutoRetransmission = ENABLE;
    hcan.Init.ReceiveFifoLocked = DISABLE;
    hcan.Init.TransmitFifoPriority = DISABLE;
    if (HAL_CAN_Init(&hcan) != HAL_OK)
    {
        Error_Handler();
    }
    /* USER CODE BEGIN CAN_Init 2 */
    /* Accept every ID into FIFO1 (without an active filter the F103 receives nothing) */
    CAN_FilterTypeDef canfilterconfig;
    canfilterconfig.FilterActivation = CAN_FILTER_ENABLE;
    canfilterconfig.FilterBank = 0;
    canfilterconfig.FilterFIFOAssignment = CAN_FILTER_FIFO1;
    canfilterconfig.FilterIdHigh = 0x0000;
    canfilterconfig.FilterIdLow = 0x0000;
    canfilterconfig.FilterMaskIdHigh = 0x0000;
    canfilterconfig.FilterMaskIdLow = 0x0000;
    canfilterconfig.FilterMode = CAN_FILTERMODE_IDMASK;
    canfilterconfig.FilterScale = CAN_FILTERSCALE_32BIT;
    canfilterconfig.SlaveStartFilterBank = 14;
    HAL_CAN_ConfigFilter(&hcan, &canfilterconfig);
    /* USER CODE END CAN_Init 2 */
}

static void MX_GPIO_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    /* GPIO Ports Clock Enable */
    __HAL_RCC_GPIOD_CLK_ENABLE();
    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_GPIOB_CLK_ENABLE();
    /*Configure GPIO pin Output Level: light OFF at start (active low) */
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_4, GPIO_PIN_SET);
    /*Configure GPIO pin : PB4 */
    GPIO_InitStruct.Pin = GPIO_PIN_4;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
}

/* End of File */
```

**What you should see**

Frame on the bus: Standard data frames with identifier 0x106, DLC 1 and a single data byte, sent by the master whenever the front-light switch changes.

Bit timing: A bit time of 2 µs (500 kbit/s), identical on the master and the node.

Light ON: Data 0x01 drives PB4 low and the front light turns on.

Light OFF: Data 0x00 (or any value other than 0x01) drives PB4 high and the light turns off.

Other traffic: Frames with other identifiers or lengths reach FIFO 1 but are ignored, so the light does not change.

---

<a id="n2"></a>

### N2. CAN master with UART (MANUAL B Exp 11: CAN_MASTER_UART)

**Aim**

To implement the master node of the CAN Communication Training Kit on an STM32F103C8T6, bridging a LabVIEW front panel to the CAN bus. The master receives command lines from LabVIEW over USART2 (9600 baud, 8-N-1, interrupt-driven), reads five debounced panel switches, transmits a one-byte standard CAN frame at 500 kbit/s whenever a function changes state, and reports the switch states back to LabVIEW. The exercise combines interrupt-driven UART reception, line parsing, edge detection, switch debouncing and CAN transmission in one event-driven main loop, and drives the receiving nodes of the kit such as the front-light node of Experiment 9.

**Message Definition**

LabVIEW and the master exchange plain-text lines terminated by a newline:

| Direction | Line format | Meaning |
| :-: | :-: | :-: |
| LabVIEW → master | "\<steering\> \<buttons\>\\n" | steering = steering-wheel value (float); buttons = 14-bit integer, one bit per panel button |
| Master → LabVIEW | "\<hazard\> \<parking\> \<front light\> \<back light\> \<charger lid\>\\n" | Physical switch states (0/1), sent only when one of them changes |

Every CAN frame is a standard data frame with DLC 1. Panel buttons toggle their function on a rising edge (button bit 0 → 1); the horn follows the button state; door and charger-lid motors alternate between 1 (open) and 2 (close).

| CAN ID | Source | Data |
| :-: | :-: | :-: |
| 0x101 / 0x102 | Button 10 / 11 — front / back wiper | Toggle 0 / 1 |
| 0x103 / 0x104 | Button 2 / 3 — front / back door motor | 1 = open, 2 = close (alternating) |
| 0x105 | Switch PB0 — charger lid (rising edge) | 1 = open, 2 = close (alternating) |
| 0x106 / 0x107 | Switch PB4 / PB5 — front / back light | Switch state 0 / 1 |
| 0x108 + 0x111 | Button 6 — left indicator | Toggle 0 / 1 on both IDs |
| 0x109 + 0x110 | Button 9 — right indicator | Toggle 0 / 1 on both IDs |
| 0x108 – 0x111 | Switch PB1 — hazard | Switch state on all four indicator IDs |
| 0x112 | Button 7 — horn | 1 while pressed, 0 when released |
| 0x113 / 0x120 | Button 12 / 13 — forward / rear gear | Toggle; selecting one gear clears the other, both IDs sent |
| 0x114 | Steering value from LabVIEW | Signed value sent as one byte (read as int8_t) |
| 0x115 / 0x116 | Button 0 / 5 — front / back bonnet | Toggle 0 / 1 |
| 0x117 | Button 8 — AC | Toggle 0 / 1 |
| 0x118 / 0x119 | Button 1 / 4 — front / back door | Toggle 0 / 1 |
| 0x11B | Switch PB10 — parking | Switch state 0 / 1 |

**Config**

The CAN set-up is the same as in Experiment 9, so that the master and every receiving node run at the same bit rate; the master adds USART2 and the panel inputs.

| Parameter | Value | Effect |
| :-: | :-: | :-: |
| SYS → Debug | Serial Wire | Releases PB4 (JTAG NJTRST) for use as a switch input |
| RCC / clock | HSE 8 MHz crystal → PLL × 9 | SYSCLK = 72 MHz, APB1 = 36 MHz (CAN and USART2 clock) |
| CAN pins | PA11 = CAN_RX, PA12 = CAN_TX | Connected to the transceiver |
| CAN bit timing | Prescaler 4, BS1 15 tq, BS2 2 tq, SJW 1 tq | 18 tq × 111.1 ns = 2 µs → 500 kbit/s, sample point 88.9 % |
| CAN options | Normal mode, Automatic Bus-Off Management Enable, Automatic Retransmission Enable | Same as Experiment 9 |
| USART2 | Asynchronous, PA2 = TX, PA3 = RX | 9600 baud, 8 data bits, no parity, 1 stop bit, TX and RX |
| NVIC | USART2 global interrupt enabled | One-byte HAL_UART_Receive_IT() reception |
| PB0, PB1, PB4, PB5, PB10 | GPIO_Input, pull-down | Switches: charger lid, hazard, front light, back light, parking |
| PA5 (LED_TX), PC13 (LED_BOARD) | GPIO_Output, push-pull | Toggled on every frame placed in a TX mailbox |

The master only transmits, so no acceptance filter is configured. CAN_Send() waits at most 10 ms for a free transmit mailbox, so the program keeps running even when no node is on the bus to acknowledge the frames.

**Steps**

1. Project setup: Create (or open) the CAN_UART project for the STM32F103C8T6 in STM32CubeIDE.

2. System core and CAN: Apply the SYS, RCC and CAN settings of Experiment 9: Serial Wire debug, HSE → PLL × 9 (72 MHz, APB1 36 MHz), CAN on PA11/PA12 with Prescaler 4, Bit Segment 1 = 15 tq, Bit Segment 2 = 2 tq, SJW 1 tq. Confirm that the tool reports 500 000 bit/s, the same as every node on the bus.

3. USART2: Enable USART2 in Asynchronous mode (PA2/PA3) at 9600 baud, 8-N-1, and tick USART2 global interrupt under NVIC Settings.

4. GPIO: Set PB0, PB1, PB4, PB5 and PB10 as GPIO_Input with pull-down and label them SW_CHARGER_LID, SW_HAZARD, SW_FRONT_LIGHT, SW_BACK_LIGHT and SW_PARKING. Set PA5 (LED_TX) and PC13 (LED_BOARD) as outputs. Save to regenerate the code.

5. UART reception: Implement HAL_UART_RxCpltCallback() to collect printable bytes into rx_buffer, copy a finished line into rx_line on \\n or \\r and set data_ready, then re-arm HAL_UART_Receive_IT(). Implement HAL_UART_ErrorCallback() to clear the error flags and re-arm reception.

6. Main loop: When data_ready is set, parse the line with Parse_Line(), unpack the 14 button bits, send a CAN frame for each rising edge, for the horn state and for a changed steering value. Then debounce the five switches, send a frame for each changed switch and report the switch states to LabVIEW with Check_And_Send_GPIO_Status().

7. Build and flash: Build with zero errors and program the master through the ST-LINK.

8. Connect and test: Connect the master to the kit's CAN bus and the USB-to-UART adapter to the PC, start the LabVIEW front panel at 9600 baud, then operate the panel buttons and the physical switches and watch the receiving nodes.

**Code**

```c
/* AUTHOR: IMMANUEL DAVID
REF: GTE-FD-01
PROJECT: CAN MASTER WITH LABVIEW UART BRIDGE — STM32F103C8T6 (LAB 11) */
#include "main.h"
#include "can.h"
#include "usart.h"
#include "gpio.h"
/* USER CODE BEGIN Includes */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
/* USER CODE END Includes */
/* USER CODE BEGIN PD */
#define RX_BUFFER_SIZE 64
#define NUM_BUTTONS 14
#define CAN_TX_TIMEOUT_MS 10U /* max wait for a free TX mailbox */
/* USER CODE END PD */
/* USER CODE BEGIN PV */
uint8_t rx_byte;
char rx_buffer[RX_BUFFER_SIZE]; /* filled by the UART interrupt */
char rx_line[RX_BUFFER_SIZE];   /* complete line handed to main loop */
uint8_t rx_index = 0;
float steering_value = 0.0f;
int raw_button_data = 0;
volatile uint8_t data_ready = 0;
int buttons[NUM_BUTTONS] = {0};
static int prev_buttons[NUM_BUTTONS] = {0};
CAN_TxHeaderTypeDef TxHeader;
uint8_t TxData[1];
uint32_t TxMailbox;
uint8_t counter;
uint8_t prev_steering_cmd = 0;
uint8_t pin_front_light = 0;
uint8_t pin_back_light = 0;
uint8_t pin_hazard = 0;
uint8_t pin_parking = 0;
uint8_t pin_charger_lid = 0;
uint8_t prev_pin_front_light = 0;
uint8_t prev_pin_back_light = 0;
uint8_t prev_pin_hazard = 0;
uint8_t prev_pin_parking = 0;
uint8_t prev_pin_charger_lid = 0;
uint8_t wiper_front_motor_cmd = 0;
uint8_t wiper_back_motor_cmd = 0;
uint8_t door_front_motor_cmd = 0; // 0=Idle, 1=Open Target, 2=Close Target
uint8_t door_back_motor_cmd = 0;
uint8_t charger_lid_motor_cmd = 0;
uint8_t steering_cmd = 0;
uint8_t forward_gear_cmd = 0;
uint8_t front_bonet_cmd = 0;
uint8_t back_bonet_cmd = 0;
uint8_t AC_cmd = 0;
uint8_t front_door_cmd = 0;
uint8_t back_door_cmd = 0;
uint8_t right_indicator_active = 0;
uint8_t left_indicator_active = 0;
uint8_t rear_gear_cmd = 0;
/* USER CODE END PV */
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */
void Read_Physical_Inputs(void);
void Check_And_Send_GPIO_Status(void);

/* USER CODE END PFP */
/* USER CODE BEGIN 0 */
void Unpack_Buttons(uint32_t data)
{
    for (int i = 0; i < NUM_BUTTONS; i++)
    {
        buttons[i] = (data & (1UL << i)) ? 1 : 0;
    }
}

void CAN_Send(uint16_t id, uint8_t value)
{
    TxHeader.StdId = id & 0x7FF;
    TxHeader.ExtId = 0;
    TxHeader.IDE = CAN_ID_STD;
    TxHeader.RTR = CAN_RTR_DATA;
    TxHeader.DLC = 1;
    TxHeader.TransmitGlobalTime = DISABLE;
    TxData[0] = value;
    /* wait (bounded) for a free mailbox; with no other node ACKing,
the 3 mailboxes stay full and we give up after the timeout */
    uint32_t start = HAL_GetTick();
    while (HAL_CAN_GetTxMailboxesFreeLevel(&hcan) == 0)
    {
        if ((HAL_GetTick() - start) > CAN_TX_TIMEOUT_MS)
            return;
    }
    if (HAL_CAN_AddTxMessage(&hcan, &TxHeader, TxData, &TxMailbox) == HAL_OK)
    {
        HAL_GPIO_TogglePin(LED_TX_GPIO_Port, LED_TX_Pin);       /* PA5 */
        HAL_GPIO_TogglePin(LED_BOARD_GPIO_Port, LED_BOARD_Pin); /* PC13 */
        counter++;
    }
}

//2nd program read data
void Read_Physical_Inputs(void)
{
    // 1. Debounce counters for each physical input pin
    static uint16_t front_light_debounce = 0;
    static uint16_t back_light_debounce = 0;
    static uint16_t hazard_debounce = 0;
    static uint16_t parking_debounce = 0;
    static uint16_t charger_debounce = 0;
    // Threshold: How many consecutive matching loops needed to accept a change
    // You can adjust this value (higher = more noise filtering, but slightly more latency)
    const uint16_t DEBOUNCE_THRESHOLD = 50;
    // 2. Read current raw states from hardware registers
    uint8_t raw_front = (HAL_GPIO_ReadPin(SW_FRONT_LIGHT_GPIO_Port, SW_FRONT_LIGHT_Pin) == GPIO_PIN_SET);   // PB4
    uint8_t raw_back = (HAL_GPIO_ReadPin(SW_BACK_LIGHT_GPIO_Port, SW_BACK_LIGHT_Pin) == GPIO_PIN_SET);      // PB5 (was PC4)
    uint8_t raw_hazard = (HAL_GPIO_ReadPin(SW_HAZARD_GPIO_Port, SW_HAZARD_Pin) == GPIO_PIN_SET);            // PB1 (was PC0)
    uint8_t raw_parking = (HAL_GPIO_ReadPin(SW_PARKING_GPIO_Port, SW_PARKING_Pin) == GPIO_PIN_SET);         // PB10 (was PC3)
    uint8_t raw_charger = (HAL_GPIO_ReadPin(SW_CHARGER_LID_GPIO_Port, SW_CHARGER_LID_Pin) == GPIO_PIN_SET); // PB0
    // 3. Process Front Light Debouncing
    if (raw_front != pin_front_light)
    {
        front_light_debounce++;
        if (front_light_debounce >= DEBOUNCE_THRESHOLD)
        {
            pin_front_light = raw_front;
            front_light_debounce = 0;
        }
    }
    else
    {
        front_light_debounce = 0;
    }
    // 4. Process Back Light Debouncing
    if (raw_back != pin_back_light)
    {
        back_light_debounce++;
        if (back_light_debounce >= DEBOUNCE_THRESHOLD)
        {
            pin_back_light = raw_back;
            back_light_debounce = 0;
        }
    }
    else
    {
        back_light_debounce = 0;
    }
    // 5. Process Hazard Debouncing
    if (raw_hazard != pin_hazard)
    {
        hazard_debounce++;
        if (hazard_debounce >= DEBOUNCE_THRESHOLD)
        {
            pin_hazard = raw_hazard;
            hazard_debounce = 0;
        }
    }
    else
    {
        hazard_debounce = 0;
    }
    // 6. Process Parking Debouncing
    if (raw_parking != pin_parking)
    {
        parking_debounce++;
        if (parking_debounce >= DEBOUNCE_THRESHOLD)
        {
            pin_parking = raw_parking;
            parking_debounce = 0;
        }
    }
    else
    {
        parking_debounce = 0;
    }
    // 7. Process Charger Lid Debouncing
    if (raw_charger != pin_charger_lid)
    {
        charger_debounce++;
        if (charger_debounce >= DEBOUNCE_THRESHOLD)
        {
            pin_charger_lid = raw_charger;
            charger_debounce = 0;
        }
    }
    else
    {
        charger_debounce = 0;
    }
}

/* Reports the switch states to LabVIEW over UART whenever one changes.
NOTE: it keeps its OWN "last sent" copies. The main loop already copies
pin_* into prev_pin_* right after sending CAN, so comparing against
prev_pin_* here (as in the original) would never see a change and LabVIEW
would never get a line. */
void Check_And_Send_GPIO_Status(void)
{
    static uint8_t sent_front_light = 0;
    static uint8_t sent_back_light = 0;
    static uint8_t sent_hazard = 0;
    static uint8_t sent_parking = 0;
    static uint8_t sent_charger_lid = 0;
    // 1. Check if any pin has changed
    if (pin_front_light != sent_front_light ||
        pin_back_light != sent_back_light ||
        pin_hazard != sent_hazard ||
        pin_parking != sent_parking ||
        pin_charger_lid != sent_charger_lid)
    {
        char tx_buffer[64];
        // 2. Format the string (Space separated, ending with Newline for LabVIEW)
        int len = sprintf(tx_buffer, "%d %d %d %d %d\n",
                          pin_hazard,
                          pin_parking,
                          pin_front_light,
                          pin_back_light,
                          pin_charger_lid);
        // 3. Transmit via UART
        HAL_UART_Transmit(&huart2, (uint8_t *)tx_buffer, len, 100);
        // 4. Remember what was sent
        sent_front_light = pin_front_light;
        sent_back_light = pin_back_light;
        sent_hazard = pin_hazard;
        sent_parking = pin_parking;
        sent_charger_lid = pin_charger_lid;
    }
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance == USART2)
    {
        if (rx_byte == '\n' || rx_byte == '\r')
        {
            if (rx_index > 0 && !data_ready)
            {
                /* hand a copy to the main loop so new bytes can't overwrite
the line while it is being parsed */
                rx_buffer[rx_index] = '\0';
                memcpy(rx_line, rx_buffer, rx_index + 1);
                data_ready = 1;
            }
            rx_index = 0;
        }
        else
        {
            if (rx_index < RX_BUFFER_SIZE - 1)
            {
                if (rx_byte >= 32 && rx_byte <= 126)
                {
                    rx_buffer[rx_index++] = rx_byte;
                }
            }
        }
        HAL_UART_Receive_IT(&huart2, &rx_byte, 1);
    }
}

/* On an overrun/noise/framing error HAL aborts the reception - restart it,
otherwise the board stops listening to LabVIEW for good. */
void HAL_UART_ErrorCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance == USART2)
    {
        __HAL_UART_CLEAR_PEFLAG(huart); /* clears PE/FE/NE/ORE on F1 */
        rx_index = 0;
        HAL_UART_Receive_IT(&huart2, &rx_byte, 1);
    }
}

/* Parses "<float> <int>" - same result as sscanf("%f %d") == 2, without
needing the "-u _scanf_float" linker flag that newlib-nano requires. */
static int Parse_Line(const char *line, float *steer, int *btns)
{
    char *end1, *end2;
    float f = strtof(line, &end1);
    if (end1 == line)
        return 0;
    long b = strtol(end1, &end2, 10);
    if (end2 == end1)
        return 0;
    *steer = f;
    *btns = (int)b;
    return 1;
}

/* USER CODE END 0 */
int main(void)
{
    HAL_Init();
    /* Configure the system clock */
    SystemClock_Config();
    /* Initialize all configured peripherals */
    MX_GPIO_Init();
    MX_CAN_Init();
    MX_USART2_UART_Init();
    /* USER CODE BEGIN 2 */
    if (HAL_CAN_Start(&hcan) != HAL_OK)
    {
        Error_Handler();
    }
    HAL_UART_Receive_IT(&huart2, &rx_byte, 1);
    /* USER CODE END 2 */
    /* Infinite loop */
    /* USER CODE BEGIN WHILE */
    while (1)
    {
        /* --- 1. EVENT-DRIVEN LABVIEW UART DATA --- */
        if (data_ready)
        {
            if (Parse_Line(rx_line, &steering_value, &raw_button_data))
            {
                Unpack_Buttons((uint32_t)raw_button_data);
                for (int i = 0; i < NUM_BUTTONS; i++)
                {
                    if (i == 7)
                        continue; // Horn is momentary, handled below
                    // Detect Rising Edge (Button pressed)
                    if (buttons[i] == 1 && prev_buttons[i] == 0)
                    {
                        switch (i)
                        {
                            case 0:
                                front_bonet_cmd ^= 1;
                                CAN_Send(0x115, front_bonet_cmd);
                                break;
                            case 1:
                                front_door_cmd ^= 1;
                                CAN_Send(0x118, front_door_cmd);
                                break;
                            /* ---- SMART ACTUATOR DOOR MOTORS ---- */
                            case 2: // Front Door Motor Toggle
                                if (door_front_motor_cmd == 1)
                                    door_front_motor_cmd = 2; // Was open, send close command
                                else
                                    door_front_motor_cmd = 1;          // Was closed/idle, send open command
                                CAN_Send(0x103, door_front_motor_cmd); // Send EXACTLY ONCE
                                break;
                            case 3: // Back Door Motor Toggle
                                if (door_back_motor_cmd == 1)
                                    door_back_motor_cmd = 2;
                                else
                                    door_back_motor_cmd = 1;
                                CAN_Send(0x104, door_back_motor_cmd); // Send EXACTLY ONCE
                                break;
                            /* ------------------------------------ */
                            case 4:
                                back_door_cmd ^= 1;
                                CAN_Send(0x119, back_door_cmd);
                                break;
                            case 5:
                                back_bonet_cmd ^= 1;
                                CAN_Send(0x116, back_bonet_cmd);
                                break;
                            case 6:
                                left_indicator_active ^= 1;
                                CAN_Send(0x108, left_indicator_active);
                                CAN_Send(0x111, left_indicator_active);
                                break;
                            case 8:
                                AC_cmd ^= 1;
                                CAN_Send(0x117, AC_cmd);
                                break;
                            case 9:
                                right_indicator_active ^= 1;
                                CAN_Send(0x109, right_indicator_active);
                                CAN_Send(0x110, right_indicator_active);
                                break;
                            case 10:
                                wiper_front_motor_cmd ^= 1;
                                CAN_Send(0x101, wiper_front_motor_cmd);
                                break;
                            case 11:
                                wiper_back_motor_cmd ^= 1;
                                CAN_Send(0x102, wiper_back_motor_cmd);
                                break;
                            case 12: // Forward Gear Toggle
                                forward_gear_cmd ^= 1;
                                if (forward_gear_cmd)
                                    rear_gear_cmd = 0;
                                CAN_Send(0x113, forward_gear_cmd);
                                CAN_Send(0x120, rear_gear_cmd);
                                break;
                            case 13: // Rear Gear Toggle
                                rear_gear_cmd ^= 1;
                                if (rear_gear_cmd)
                                    forward_gear_cmd = 0;
                                CAN_Send(0x120, rear_gear_cmd);
                                CAN_Send(0x113, forward_gear_cmd);
                                break;
                        }
                    }
                }
                // EVENT: Horn Button
                if (buttons[7] != prev_buttons[7])
                {
                    CAN_Send(0x112, (uint8_t)buttons[7]);
                }
                // EVENT: Steering Data Change
                // (int) first: a negative float cast straight to uint8_t is undefined
                // in C; this way -10 becomes 246 (read it as int8_t on the receiver).
                steering_cmd = (uint8_t)(int)steering_value;
                if (steering_cmd != prev_steering_cmd)
                {
                    CAN_Send(0x114, steering_cmd);
                    prev_steering_cmd = steering_cmd;
                }
                for (int i = 0; i < NUM_BUTTONS; i++)
                {
                    prev_buttons[i] = buttons[i];
                }
            }
            data_ready = 0;
        }
        /* --- 2. EVENT-DRIVEN PHYSICAL HARDWARE PINS --- */
        Read_Physical_Inputs();
        if (pin_front_light != prev_pin_front_light)
        {
            CAN_Send(0x106, pin_front_light);
            prev_pin_front_light = pin_front_light;
        }
        if (pin_back_light != prev_pin_back_light)
        {
            CAN_Send(0x107, pin_back_light);
            prev_pin_back_light = pin_back_light;
        }
        if (pin_hazard != prev_pin_hazard)
        {
            CAN_Send(0x108, pin_hazard);
            CAN_Send(0x109, pin_hazard);
            CAN_Send(0x110, pin_hazard);
            CAN_Send(0x111, pin_hazard);
            prev_pin_hazard = pin_hazard;
        }
        if (pin_parking != prev_pin_parking)
        {
            CAN_Send(0x11B, pin_parking);
            prev_pin_parking = pin_parking;
        }
        if (pin_charger_lid == 1 && prev_pin_charger_lid == 0)
        {
            if (charger_lid_motor_cmd == 1)
                charger_lid_motor_cmd = 2;
            else
                charger_lid_motor_cmd = 1;
            CAN_Send(0x105, charger_lid_motor_cmd); // Sends 1 or 2, keeping state synced!
        }
        prev_pin_charger_lid = pin_charger_lid;
        Check_And_Send_GPIO_Status();
        /* USER CODE END WHILE */
        /* USER CODE BEGIN 3 */
    }
    /* USER CODE END 3 */
}

void SystemClock_Config(void)
{
    RCC_OscInitTypeDef RCC_OscInitStruct = {0};
    RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};
    RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
    RCC_OscInitStruct.HSEState = RCC_HSE_ON;
    RCC_OscInitStruct.HSEPredivValue = RCC_HSE_PREDIV_DIV1;
    RCC_OscInitStruct.HSIState = RCC_HSI_ON;
    RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
    RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
    RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL9;
    if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
    {
        Error_Handler();
    }
    RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
    RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
    RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
    RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
    RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;
    if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
    {
        Error_Handler();
    }
}

/* MX_CAN_Init() (can.c), MX_USART2_UART_Init() (usart.c) and MX_GPIO_Init() (gpio.c) are generated from the configuration above */
/* End of File */
```

**What you should see**

LabVIEW buttons: Pressing a panel button sends one frame with the ID from the message table; pressing it again sends the opposite state. Door and charger-lid motors alternate between 1 (open) and 2 (close).

Horn and steering: The horn sends 1 while pressed and 0 when released; turning the steering wheel sends its new value on ID 0x114 only when it changes.

Physical switches: Each switch change, held stable for 50 consecutive loop passes, sends one frame — for example the front-light switch on PB4 sends ID 0x106, which turns the light of Experiment 9 on and off.

Feedback to LabVIEW: Every switch change also sends one line "\<hazard\> \<parking\> \<front light\> \<back light\> \<charger lid\>" back to LabVIEW.

Activity LEDs: PA5 and PC13 toggle on every frame placed in a transmit mailbox.

Robustness: A UART overrun or framing error does not stop reception, and frames that no node acknowledges never block the main loop for more than 10 ms.

---

<a id="motor"></a>

## 5. Motor training kit (STM32F405RG, BLDC)

<a id="k1"></a>

### K1. Direction of rotation with the Hall sensors (MANUAL B Exp 12: BLDC_MOTOR_DIRECTION)

**Aim**

To reverse the direction of rotation of the BLDC motor of the JAN-KAI Motor Training Kit by changing only the sign of the commanded speed, using the six-step Hall-sensor drive of Experiment 10 on the STM32F405RGT6. A negative target_rpm selects the second commutation table, which energises the phases in the opposite order for every Hall code, while the magnitude still sets the PWM duty. The exercise shows how direction is a property of the commutation sequence rather than of the PWM, and how to reverse a motor safely.

**Direction Control**

Motor_SetSpeed() stores the commanded speed, takes the duty from its magnitude and sets dir from its sign: dir = −1 for target_rpm ≥ 0 and dir = +1 for target_rpm \< 0. On every valid Hall change the step is taken from comm_table_rev when dir \< 0 and from comm_table when dir \> 0. For the same Hall code the two tables drive the phases in the opposite sense (see the commutation table in Experiment 10), so the stator field steps the other way round and the rotor follows it in the opposite direction.

| target_rpm | dir | Table used | Duty (of 2000) |
| :-: | :-: | :-: | :-: |
| +500 … +2000 | −1 | comm_table_rev | 412 … 900 |
| −500 … −2000 | +1 | comm_table | 412 … 900 (same magnitude) |
| Limits | — | RPM_MIN = −2000, RPM_MAX = +2000 | 250 … 900 |

current_rpm is computed from the number of Hall changes and has no sign; the direction is seen from the rotation of the shaft and from the order in which hall_code changes. Reverse the motor only from standstill: stop it with stop_motor = 1, let it coast to rest, then start it with the new sign.

**Config**

The configuration is identical to Experiment 10 — the same clock, TIM1, Hall and EN_GATE settings are used for both motor experiments.

| Parameter | Value | Effect |
| :-: | :-: | :-: |
| Clock | HSE 8 MHz → PLL (M 4, N 80, P 2), APB2 ÷ 2 | SYSCLK = 80 MHz; TIM1 clock = 2 × 40 MHz = 80 MHz |
| TIM1 Channels 1–3 | PWM Generation CHx CHxN | CH1/CH1N = PA8/PA7, CH2/CH2N = PA9/PB0, CH3/CH3N = PA10/PB1 |
| Prescaler (PSC) | 0 | Counter clock = 80 MHz |
| Counter Mode / Period (ARR) | Center Aligned mode1 / 2000 | PWM frequency = 80 MHz / (2 × 2000) = 20 kHz |
| Repetition Counter / auto-reload preload | 1 / Enable | One update event per PWM period; ARR changes take effect at the update |
| PWM channels 1–3 | PWM mode 1, Pulse 0, output compare preload Enable | CH and CHN polarity High, idle state Reset |
| Dead Time | 40 | 40 × 12.5 ns = 500 ns between complementary edges |
| Off-state selection (run / idle) | Enable | Disabled outputs are held at their inactive level |
| Break / Automatic Output | Disabled | Outputs enabled by the HAL start calls |
| PB4, PB5, PC9 (M0_ENC_A, M0_ENC_B, M0_ENC_Z) | GPIO_EXTI, rising and falling edge, pull-up | Hall sensors H1, H2, H3, read by polling in the main loop |
| PB12 (EN_GATE) | GPIO_Output, initial level Low | Gate driver off until Motor_Start() |
| SYS → Debug | Serial Wire (PA13, PA14) | ST-LINK connection |

**Steps**

1. Safety: Set the kit supply to a low current limit and keep the motor shaft clear. Never reverse the motor while it is turning; stop it first and let it come to rest.

2. Project setup: Open the motor_speed_auto project of Experiment 10; the configuration is unchanged.

3. Forward run: Build and run the program with the positive profile of Experiment 10. Add target_rpm, current_rpm, duty and hall_code to Live Expressions and note the direction of rotation and the order of the hall_code values.

4. Stop: Write stop_motor = 1 in Live Expressions and wait until the motor has stopped.

5. Reverse profile: Change profile_rpm[] to the same speeds with a negative sign, as in the listing below (the code comment says: "Use negative values for the other direction"). Rebuild and program the controller.

6. Reverse run: Run the program and confirm that target_rpm is negative, that the duty values are the same as in the forward run, and that the motor turns the other way with the hall_code values changing in the opposite order.

**Code**

```c
/* AUTHOR: IMMANUEL DAVID
REF: GTE-FD-01
PROJECT: BLDC MOTOR DIRECTION — STM32F405RGT6 (LAB 12)
Same program as Experiment 10; only the sign of profile_rpm[] changes. Direction-related parts shown. */
#define RPM_MIN -2000 //-1000//
#define RPM_MAX 2000  // 1000 //
/* Experiment 12: negative speeds = reverse direction (Experiment 10 uses the positive values) */
static const int16_t profile_rpm[] = {-500, -1000, -1500, -2000, -1500, -1000};
const uint8_t comm_table[8] = {0xFF, 5, 3, 4, 1, 0, 2, 0xFF};
const uint8_t comm_table_rev[8] = {0xFF, 2, 0, 1, 4, 3, 5, 0xFF};

/* target_rpm -> duty and direction */
static void Motor_SetSpeed(int16_t rpm)
{
    if (rpm > RPM_MAX)
        rpm = RPM_MAX;
    if (rpm < RPM_MIN)
        rpm = RPM_MIN;
    target_rpm = rpm;
    duty = Duty_FromRPM(rpm);
    dir = (rpm >= 0) ? -1 : 1;
}

/* Enable the gate driver and energise the step for the rotor's present
* position, so the motor starts from standstill without a push. */
static void Motor_Start(void)
{
    uint8_t hall;
    uint8_t step;
    HAL_GPIO_WritePin(EN_GATE_GPIO_Port, EN_GATE_Pin, GPIO_PIN_SET);
    HAL_Delay(100);
    motor_running = 1;
    hall = Motor_ReadHall();
    last_hall = hall;
    if (hall != 0 && hall != 7)
    {
        step = (dir > 0) ? comm_table[hall] : comm_table_rev[hall];
        if (step != 0xFF)
            Motor_Commutate(step, duty);
    }
}

/* All six FETs off, gate driver off: the motor coasts to a stop */
static void Motor_Stop(void)
{
    HAL_TIM_PWM_Stop(&htim1, TIM_CHANNEL_1);
    HAL_TIM_PWM_Stop(&htim1, TIM_CHANNEL_2);
    HAL_TIM_PWM_Stop(&htim1, TIM_CHANNEL_3);
    HAL_TIMEx_PWMN_Stop(&htim1, TIM_CHANNEL_1);
    HAL_TIMEx_PWMN_Stop(&htim1, TIM_CHANNEL_2);
    HAL_TIMEx_PWMN_Stop(&htim1, TIM_CHANNEL_3);
    HAL_GPIO_WritePin(EN_GATE_GPIO_Port, EN_GATE_Pin, GPIO_PIN_RESET);
    motor_running = 0;
}

/* main loop — commutation on every valid Hall change */
/* Only commutate on a genuine, valid Hall transition */
if (hall != last_hall && hall != 0 && hall != 7)
{
    if (motor_running)
    {
        uint8_t step = (dir > 0) ? comm_table[hall] : comm_table_rev[hall];
        if (step != 0xFF)
            Motor_Commutate(step, duty);
    }
    last_hall = hall;
    last_edge = now;
    win_edges++;
}
/* Duty_FromRPM(), Motor_ReadHall(), Motor_Commutate(), the profile, stall check and speed measurement are identical to Experiment 10 */
/* End of File */
```

**What you should see**

Forward run: With positive target_rpm the motor turns in one direction through the same 500 → 2000 → 500 rpm profile as Experiment 10.

Reverse run: With negative target_rpm the motor turns in the opposite direction; the duty values (412, 575, 737, 900) are the same because they depend only on the magnitude.

Hall sequence: hall_code steps through the same six codes in both runs, but in the opposite order.

Measured speed: current_rpm shows similar values in both directions, since it counts Hall changes and carries no sign.

Protection: The stall check of Experiment 10 still applies: if the rotor does not follow, the outputs switch off within 1 s and motor_fault reads 1.

The listing above shows the part that changes. The **complete program** (tables, `Motor_Commutate`, main loop) is the listing in K2b; K1 is that program with negative values in `profile_rpm[]`.

#### K1b. Finding the direction of rotation from the Hall sensors (NEW, small add-on)

If the question is "detect the direction with the Hall sensors" (not "reverse the motor"): the Hall code walks through 6 values in a fixed order, and the order reverses with the direction. Turn the shaft by hand with the gate driver off and watch `direction` in Live Expressions. Same .ioc (Hall pins PB4, PB5, PC9 as inputs with pull-up).

```c
/* USER CODE BEGIN PV */
volatile uint8_t hall_code = 0;      /* H1 H2 H3 = PB4 PB5 PC9 */
volatile int8_t  direction = 0;      /* +1 = forward, -1 = reverse, 0 = not known yet */
volatile uint32_t steps_fwd = 0, steps_rev = 0;
/* Order of the codes for one direction. Read the real order of YOUR motor once
   (turn the shaft slowly, note hall_code) and write it here. */
static const uint8_t hall_order[6] = { 1, 3, 2, 6, 4, 5 };
/* USER CODE END PV */

/* USER CODE BEGIN 0 */
static uint8_t Hall_Read(void)
{
  uint8_t h1 = (uint8_t)HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_4);
  uint8_t h2 = (uint8_t)HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_5);
  uint8_t h3 = (uint8_t)HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_9);
  return (uint8_t)((h1 << 2) | (h2 << 1) | h3);      /* 4*H1 + 2*H2 + H3 */
}

static int8_t Hall_Index(uint8_t code)                /* position of a code in the table */
{
  int8_t i;
  for (i = 0; i < 6; i++) { if (hall_order[i] == code) { return i; } }
  return -1;                                          /* 0 or 7 = sensor fault */
}
/* USER CODE END 0 */

  /* USER CODE BEGIN 2 */
  uint8_t prev = Hall_Read();
  /* USER CODE END 2 */

  while (1)
  {
    /* USER CODE BEGIN 3 */
    hall_code = Hall_Read();
    if (hall_code != prev)
    {
      int8_t a = Hall_Index(prev), b = Hall_Index(hall_code);
      if ((a >= 0) && (b >= 0))
      {
        if (b == (a + 1) % 6)      { direction = +1; steps_fwd++; }   /* next code in the table  */
        else if (a == (b + 1) % 6) { direction = -1; steps_rev++; }   /* previous code           */
      }
      prev = hall_code;
    }
    HAL_Delay(1);
  }
  /* USER CODE END 3 */
```

---

<a id="k2"></a>

### K2. Open-loop V/f speed control with SVPWM (NEW, compile-checked against your `motor_speed_auto` project, NOT run on the motor)

Not in the manuals (the manual's speed experiment is six-step, given below as K2b). This is the same kit and **the same .ioc** as K1 / K2b; only `main.c` changes.

**What it does:** no Hall feedback for switching. The code makes a voltage vector that rotates at the wanted electrical frequency; the motor follows it. Voltage is raised with frequency (V/f = constant) so the flux, and with it the torque, stays the same at all speeds.

| Formula | Kit value |
|---|---|
| f = rpm × pole pairs / 60 | 4 pole pairs: 500 rpm → 33.3 Hz, 2000 rpm → 133.3 Hz |
| m = M_BOOST + (M_MAX − M_BOOST) × rpm / RPM_RATED | 0.12 at 0 rpm … 0.50 at 2000 rpm |
| θ = θ + 2π f Ts | Ts = 50 µs (20 kHz) |
| sector = θ / 60°, a = angle inside the sector | 6 sectors |
| T1 = m sin(60° − a), T2 = m sin(a), T0 = 1 − T1 − T2 | fractions of one PWM period |
| CCR = duty × ARR | ARR = 2000 |

**Config (.ioc): identical to K1.** TIM1 CH1…CH3 "PWM Generation CHx CHxN", PSC 0, Center Aligned mode1, ARR 2000, RCR 1, dead time 40, preload enabled; PB12 EN_GATE output; PB4, PB5, PC9 Hall inputs; SYS Debug Serial Wire; 80 MHz clock. Nothing to add: the code polls the TIM1 update flag in the main loop, so no interrupt has to be enabled.

**Steps**
1. Supply on a **low current limit** first. An open-loop motor that falls out of step draws a large current.
2. Open the K1 project, replace the USER CODE parts of `main.c` with the listing, build, debug.
3. Live Expressions: `target_rpm`, `ramp_rpm`, `freq_hz`, `mod_index`, `sector`, `current_rpm`.
4. Resume: the motor ramps to 500 rpm. Write `target_rpm` = 1000, 1500, 2000; `0` stops; a negative value reverses (set 0 and wait for standstill first).
5. Scope on one phase output with an RC filter (or two phases, maths A − B): a sine at `freq_hz`.

**Code**

```c
/* OPEN-LOOP V/f SPEED CONTROL WITH SVPWM
 * JAN-KAI Motor Training Kit, STM32F405RGT6, same .ioc as the six-step speed experiment:
 *   TIM1 CH1/CH1N = PA8/PA7 (U), CH2/CH2N = PA9/PB0 (V), CH3/CH3N = PA10/PB1 (W)
 *   centre-aligned mode 1, PSC 0, ARR 2000 -> 20 kHz, dead time 40 (500 ns), RCR 1
 *   EN_GATE = PB12, Hall H1/H2/H3 = PB4/PB5/PC9 (only used to measure the speed)
 *
 * Open loop: the Halls do NOT decide the switching. The code makes a rotating
 * voltage vector; its frequency sets the speed and its size follows V/f = constant.
 *
 * Live Expressions:
 *   target_rpm   WRITE: +500..+2000 forward, negative = reverse, 0 = stop
 *   ramp_rpm     speed commanded right now (follows target_rpm slowly)
 *   freq_hz      electrical frequency = rpm x pole pairs / 60
 *   mod_index    voltage command 0..1 from the V/f line
 *   sector       SVPWM sector 1..6
 *   current_rpm  speed measured from the Hall sensors
 */

/* USER CODE BEGIN Includes */
#include <math.h>
/* USER CODE END Includes */

/* USER CODE BEGIN PD */
#define PWM_PERIOD       2000          /* TIM1 ARR */
#define PWM_FREQ_HZ      20000.0f      /* 80 MHz / (2 x 2000) */
#define POLE_PAIRS       4
#define RPM_MAX          2000
#define RPM_RATED        2000.0f       /* speed where the voltage reaches M_MAX */
#define M_BOOST          0.12f         /* voltage at 0 Hz: overcomes winding resistance */
#define M_MAX            0.50f         /* voltage limit; 1.0 = full SVPWM range */
#define RAMP_RPM_PER_S   300.0f        /* slow ramp, or an open-loop motor falls out of step */
#define TWO_PI           6.2831853f
#define PI_BY_3          1.0471976f    /* 60 degrees */
#define RPM_WINDOW_MS    250U
/* USER CODE END PD */

/* USER CODE BEGIN PV */
volatile int16_t  target_rpm  = 500;   /* starts at 500 rpm forward */
volatile float    ramp_rpm    = 0.0f;
volatile float    freq_hz     = 0.0f;
volatile float    mod_index   = 0.0f;
volatile float    theta       = 0.0f;  /* electrical angle, 0..2 pi */
volatile uint8_t  sector      = 1;
volatile uint16_t ccr_u, ccr_v, ccr_w;
volatile int16_t  current_rpm = 0;
volatile uint8_t  hall_code   = 0;
volatile uint8_t  motor_running = 0;
/* USER CODE END PV */

/* USER CODE BEGIN 0 */
static uint8_t Motor_ReadHall(void)
{
  uint8_t h1 = (uint8_t)HAL_GPIO_ReadPin(M0_ENC_A_GPIO_Port, M0_ENC_A_Pin);   /* PB4 */
  uint8_t h2 = (uint8_t)HAL_GPIO_ReadPin(M0_ENC_B_GPIO_Port, M0_ENC_B_Pin);   /* PB5 */
  uint8_t h3 = (uint8_t)HAL_GPIO_ReadPin(M0_ENC_Z_GPIO_Port, M0_ENC_Z_Pin);   /* PC9 */
  return (uint8_t)((h1 << 2) | (h2 << 1) | h3);
}

static void Motor_Start(void)
{
  theta = 0.0f;
  __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_1, PWM_PERIOD / 2);   /* 50 % on all = 0 V */
  __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_2, PWM_PERIOD / 2);
  __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_3, PWM_PERIOD / 2);
  HAL_GPIO_WritePin(EN_GATE_GPIO_Port, EN_GATE_Pin, GPIO_PIN_SET); /* gate driver on */
  HAL_Delay(10);
  /* SVPWM drives all three legs all the time: start all 6 outputs */
  HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_1);  HAL_TIMEx_PWMN_Start(&htim1, TIM_CHANNEL_1);
  HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_2);  HAL_TIMEx_PWMN_Start(&htim1, TIM_CHANNEL_2);
  HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_3);  HAL_TIMEx_PWMN_Start(&htim1, TIM_CHANNEL_3);
  motor_running = 1;
}

static void Motor_Stop(void)
{
  HAL_TIM_PWM_Stop(&htim1, TIM_CHANNEL_1);   HAL_TIMEx_PWMN_Stop(&htim1, TIM_CHANNEL_1);
  HAL_TIM_PWM_Stop(&htim1, TIM_CHANNEL_2);   HAL_TIMEx_PWMN_Stop(&htim1, TIM_CHANNEL_2);
  HAL_TIM_PWM_Stop(&htim1, TIM_CHANNEL_3);   HAL_TIMEx_PWMN_Stop(&htim1, TIM_CHANNEL_3);
  HAL_GPIO_WritePin(EN_GATE_GPIO_Port, EN_GATE_Pin, GPIO_PIN_RESET);
  motor_running = 0;
}

/* One SVPWM calculation. Call once per PWM period (every 50 us). */
static void SVPWM_Step(void)
{
  float f, m, a, t1, t2, t0, du, dv, dw;
  uint8_t s;

  /* 1. V/f law: frequency from the speed, voltage proportional to frequency */
  f = ramp_rpm * (float)POLE_PAIRS / 60.0f;                 /* signed, Hz */
  m = M_BOOST + (M_MAX - M_BOOST) * fabsf(ramp_rpm) / RPM_RATED;
  if (m > M_MAX) { m = M_MAX; }
  freq_hz   = f;
  mod_index = m;

  /* 2. Rotate the voltage vector: d(theta) = 2 pi f Ts. Negative f turns it backwards. */
  theta += TWO_PI * f / PWM_FREQ_HZ;
  if (theta >= TWO_PI) { theta -= TWO_PI; }
  if (theta < 0.0f)    { theta += TWO_PI; }

  /* 3. Sector (60 degrees each) and the angle inside the sector */
  s = (uint8_t)(theta / PI_BY_3);
  if (s > 5U) { s = 5U; }
  a = theta - (float)s * PI_BY_3;

  /* 4. Times of the two active vectors and the zero vectors (fractions of one period) */
  t1 = m * sinf(PI_BY_3 - a);
  t2 = m * sinf(a);
  t0 = 1.0f - t1 - t2;

  /* 5. Duty of each leg, zero time shared between V0 and V7 (7-segment pattern) */
  switch (s)
  {
    case 0:  du = t1 + t2 + t0 / 2; dv = t2 + t0 / 2;      dw = t0 / 2;           break;
    case 1:  du = t1 + t0 / 2;      dv = t1 + t2 + t0 / 2; dw = t0 / 2;           break;
    case 2:  du = t0 / 2;           dv = t1 + t2 + t0 / 2; dw = t2 + t0 / 2;      break;
    case 3:  du = t0 / 2;           dv = t1 + t0 / 2;      dw = t1 + t2 + t0 / 2; break;
    case 4:  du = t2 + t0 / 2;      dv = t0 / 2;           dw = t1 + t2 + t0 / 2; break;
    default: du = t1 + t2 + t0 / 2; dv = t0 / 2;           dw = t1 + t0 / 2;      break;
  }
  sector = (uint8_t)(s + 1U);

  /* 6. Compare values. Preload is on, so all three change together at the next update. */
  ccr_u = (uint16_t)(du * (float)PWM_PERIOD);
  ccr_v = (uint16_t)(dv * (float)PWM_PERIOD);
  ccr_w = (uint16_t)(dw * (float)PWM_PERIOD);
  __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_1, ccr_u);
  __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_2, ccr_v);
  __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_3, ccr_w);
}
/* USER CODE END 0 */

int main(void)
{
  /* USER CODE BEGIN 1 */
  uint32_t t_ramp, t_rpm, tick;
  uint32_t hall_changes = 0;
  uint8_t  hall_prev;
  int16_t  target;
  float    step;
  /* USER CODE END 1 */

  HAL_Init();
  SystemClock_Config();
  MX_GPIO_Init();
  MX_TIM1_Init();

  /* USER CODE BEGIN 2 */
  __HAL_DBGMCU_FREEZE_TIM1();          /* debugger halt = PWM outputs off */
  HAL_TIM_Base_Start(&htim1);
  hall_prev = Motor_ReadHall();
  t_ramp = t_rpm = HAL_GetTick();
  /* USER CODE END 2 */

  while (1)
  {
    /* USER CODE BEGIN 3 */

    /* ---- every PWM period (TIM1 update flag, 20 kHz): new SVPWM duties ---- */
    if (__HAL_TIM_GET_FLAG(&htim1, TIM_FLAG_UPDATE))
    {
      __HAL_TIM_CLEAR_FLAG(&htim1, TIM_FLAG_UPDATE);
      if (motor_running) { SVPWM_Step(); }
    }

    tick = HAL_GetTick();

    /* ---- every 10 ms: move ramp_rpm towards target_rpm, start / stop ---- */
    if ((tick - t_ramp) >= 10U)
    {
      t_ramp = tick;
      target = target_rpm;
      if (target >  RPM_MAX) { target =  RPM_MAX; }
      if (target < -RPM_MAX) { target = -RPM_MAX; }

      step = RAMP_RPM_PER_S * 0.010f;
      if      (ramp_rpm < (float)target - step) { ramp_rpm += step; }
      else if (ramp_rpm > (float)target + step) { ramp_rpm -= step; }
      else                                      { ramp_rpm  = (float)target; }

      if (!motor_running && (target != 0))                   { Motor_Start(); }
      if (motor_running && (target == 0) && (ramp_rpm == 0)) { Motor_Stop();  }
    }

    /* ---- Hall sensors: only to measure the real speed ---- */
    hall_code = Motor_ReadHall();
    if ((hall_code != hall_prev) && (hall_code >= 1U) && (hall_code <= 6U))
    {
      hall_prev = hall_code;
      hall_changes++;
    }
    if ((tick - t_rpm) >= RPM_WINDOW_MS)
    {
      /* 6 Hall changes per electrical turn, POLE_PAIRS electrical turns per shaft turn */
      current_rpm = (int16_t)((hall_changes * 60000U) / (6U * POLE_PAIRS * (tick - t_rpm)));
      hall_changes = 0;
      t_rpm = tick;
    }
  }
  /* USER CODE END 3 */
}
```

**What you should see:** `current_rpm` (from the Halls) follows `ramp_rpm` within the 10 rpm resolution; `sector` runs 1→6 (6→1 in reverse); `freq_hz` = rpm / 15.

**If it does not turn properly (tuning, all at the top of the file)**
- Hums / does not start: raise `M_BOOST` a little (0.15). Draws too much current or gets hot: lower `M_BOOST` and `M_MAX`.
- Starts, then stalls while speeding up: lower `RAMP_RPM_PER_S` (150).
- Turns the wrong way for a positive speed: swap any two motor phase wires, or use the negative sign.

**Viva**
- Why V/f constant? Flux ∝ V/f. Keeping the ratio keeps the flux and so the torque; raising f alone weakens the flux, raising V alone saturates the iron.
- Why the boost at low speed? At low frequency the winding resistance drop is a large part of the small voltage.
- Why SVPWM and not sine PWM? About 15 % more output voltage from the same DC bus (line voltage up to Vdc instead of 0.866 Vdc) and lower harmonics.
- What is a sector? The 8 switch states give 6 active vectors 60° apart + 2 zero vectors (000, 111). The reference vector is built from the two neighbours (T1, T2) and the zero vectors (T0).
- Open loop vs closed loop? Open loop: no feedback, speed is set by frequency, can lose synchronism under load. Closed loop (FOC): measures current/position and corrects.
- Why centre-aligned PWM? Symmetric pulses, the zero vectors sit at the start, middle and end of the period (7-segment pattern), fewer harmonics.
- Six-step vs SVPWM? Six-step drives 2 phases at a time with square currents (torque ripple, needs Halls); SVPWM drives all 3 phases with sine currents (smooth).

#### K2b. Speed control, six-step with Hall sensors (MANUAL B Exp 10: BLDC_MOTOR_SPEED)

This is the speed experiment that **is** in your manual: open-loop duty from the commanded speed, commutation from the Halls, 500 → 2000 rpm profile. If the examiner's "speed control" sheet shows a Hall table, this is the one.

**Commutation and Speed Design**

The Hall sensors are read as the 3-bit code H1\<\<2 | H2\<\<1 | H3 (H1 = PB4, H2 = PB5, H3 = PC9). Each valid code selects one of six conduction steps, in which one phase is switched with PWM on its high side (TIMx CHx) and another phase conducts through its low side (CHxN); the third phase floats. Codes 0 and 7 cannot occur with healthy sensors and are ignored. The sign of target_rpm selects the table and therefore the direction of rotation.

| Hall code | target_rpm ≥ 0 (comm_table_rev) | target_rpm \< 0 (comm_table) |
| :-: | :-: | :-: |
| 1 (001) | V high side PWM, W low side | W high side PWM, V low side |
| 2 (010) | U high side PWM, V low side | V high side PWM, U low side |
| 3 (011) | U high side PWM, W low side | W high side PWM, U low side |
| 4 (100) | W high side PWM, U low side | U high side PWM, W low side |
| 5 (101) | V high side PWM, U low side | U high side PWM, V low side |
| 6 (110) | W high side PWM, V low side | V high side PWM, W low side |
| 0 / 7 | Invalid — no commutation | Invalid — no commutation |

The drive is open loop: the duty is calculated from the commanded speed only, as duty = 250 + 650 × |target_rpm| / 2000 out of a PWM period of 2000, limited to 250 … 900. The profile steps through the speeds below, 5 s each, and then repeats.

| target_rpm | Compare value (of 2000) | Duty cycle |
| :-: | :-: | :-: |
| 500 | 412 | 20.6 % |
| 1000 | 575 | 28.8 % |
| 1500 | 737 | 36.9 % |
| 2000 | 900 | 45.0 % |
| Profile order | 500 → 1000 → 1500 → 2000 → 1500 → 1000 → (repeat) | 5 s per step |

The measured speed is current_rpm = Hall changes × 60 000 / (6 × 4 × window [ms]), recalculated every 250 ms, which gives a resolution of 10 rpm. If the motor is switching but no valid Hall change arrives for 1 s, all six outputs are turned off, EN_GATE is pulled low and motor_fault is set.

| Live Expression | Meaning |
| :-: | :-: |
| target_rpm | Commanded speed of the current profile step (negative = reverse) |
| current_rpm | Speed measured from the Hall sensors |
| duty | PWM compare value (period 2000) |
| profile_step | 0 … 5 — which entry of profile_rpm[] is running |
| motor_running / motor_fault | 1 = outputs switching / 1 = stopped by the stall check |
| stop_motor | Write 1 to stop: all outputs off, EN_GATE low, the motor coasts |
| start_profile | Write 1 to restart the profile from 500 rpm |
| hall_code | Present Hall code H1 H2 H3 |

**Config**

| Parameter | Value | Effect |
| :-: | :-: | :-: |
| Clock | HSE 8 MHz → PLL (M 4, N 80, P 2), APB2 ÷ 2 | SYSCLK = 80 MHz; TIM1 clock = 2 × 40 MHz = 80 MHz |
| TIM1 Channels 1–3 | PWM Generation CHx CHxN | CH1/CH1N = PA8/PA7, CH2/CH2N = PA9/PB0, CH3/CH3N = PA10/PB1 |
| Prescaler (PSC) | 0 | Counter clock = 80 MHz |
| Counter Mode / Period (ARR) | Center Aligned mode1 / 2000 | PWM frequency = 80 MHz / (2 × 2000) = 20 kHz |
| Repetition Counter / auto-reload preload | 1 / Enable | One update event per PWM period; ARR changes take effect at the update |
| PWM channels 1–3 | PWM mode 1, Pulse 0, output compare preload Enable | CH and CHN polarity High, idle state Reset |
| Dead Time | 40 | 40 × 12.5 ns = 500 ns between complementary edges |
| Off-state selection (run / idle) | Enable | Disabled outputs are held at their inactive level |
| Break / Automatic Output | Disabled | Outputs enabled by the HAL start calls |
| PB4, PB5, PC9 (M0_ENC_A, M0_ENC_B, M0_ENC_Z) | GPIO_EXTI, rising and falling edge, pull-up | Hall sensors H1, H2, H3, read by polling in the main loop |
| PB12 (EN_GATE) | GPIO_Output, initial level Low | Gate driver off until Motor_Start() |
| SYS → Debug | Serial Wire (PA13, PA14) | ST-LINK connection |

**Steps**

1. Safety: Set the kit supply to a low current limit for the first run and keep the motor shaft clear. Never leave the debugger halted with the outputs on; the program freezes TIM1 on a debugger halt so that the outputs switch off.

2. Project setup: Open the motor_speed_auto project in STM32CubeIDE for the STM32F405RGT6 (on the kit PC with STM32CubeIDE 1.13.0, use the copy prepared for that version).

3. Clock: Select the 8 MHz HSE crystal and set the PLL to M = 4, N = 80, P = 2 for SYSCLK = 80 MHz, with APB2 ÷ 2.

4. TIM1: Set Channels 1 to 3 to PWM Generation CHx CHxN. Set Prescaler 0, Counter Mode Center Aligned mode1, Counter Period 2000, Repetition Counter 1 and auto-reload preload Enable. Set Dead Time 40 and, for all three channels, PWM mode 1, Pulse 0, output compare preload Enable and both polarities High.

5. GPIO: Set PB4, PB5 and PC9 to GPIO_EXTI with rising/falling-edge trigger and pull-up (Hall sensors), and PB12 (EN_GATE) as an output with initial level Low. Save to regenerate the code.

6. Application code: Add the commutation tables, Duty_FromRPM(), Motor_ReadHall(), Motor_Commutate(), Motor_SetSpeed(), Motor_Start() and Motor_Stop(). In USER CODE BEGIN 2 freeze TIM1 on a debugger halt, start the TIM1 counter and request the profile; in the main loop run the profile, commutate on every valid Hall change, apply the stall check and update current_rpm.

7. Build and flash: Build with zero errors and program the controller through the ST-LINK; confirm "Download verified successfully" in the console.

8. Run and observe: Resume the program and add target_rpm, current_rpm, duty, profile_step, motor_fault and hall_code to Live Expressions. Watch the speed steps; write stop_motor = 1 to stop the motor and start_profile = 1 to start again.

**Code**

```c
/* AUTHOR: IMMANUEL DAVID
REF: GTE-FD-01
PROJECT: BLDC SIX-STEP HALL COMMUTATION, OPEN-LOOP SPEED PROFILE — STM32F405RGT6 (LAB 10) */
#include "main.h"
#include "tim.h"
#include "gpio.h"
#include <stdlib.h>
#define H1_PIN GPIO_PIN_4
#define H1_PORT GPIOB
#define H2_PIN GPIO_PIN_5
#define H2_PORT GPIOB
#define H3_PIN GPIO_PIN_9
#define H3_PORT GPIOC
#define RPM_MIN -2000 //-1000//
#define RPM_MAX 2000  // 1000 //
/* Duty mapped directly from target_rpm magnitude - NO feedback correction */
#define DUTY_MIN 250
#define DUTY_MAX 900
/* Speed profile */
#define STEP_TIME_MS 5000U /* each speed runs 5 s */
#define PROFILE_STEPS (sizeof(profile_rpm) / sizeof(profile_rpm[0]))
/* Speed measurement and protection */
#define MOTOR_POLE_PAIRS 4U    /* 8 magnets */
#define RPM_WINDOW_MS 250U     /* current_rpm updated 4 times a second */
#define STALL_TIMEOUT_MS 1000U /* running but no Hall change -> stop */
/* USER CODE END PD */
/* USER CODE BEGIN PV */
/* Up 500 -> 2000, then down 2000 -> 500, STEP_TIME_MS each. After the last
* entry (1000) it goes back to the first (500), so the pattern repeats:
* 500 1000 1500 2000 1500 1000 | 500 1000 1500 2000 1500 1000 | ...
* Use negative values for the other direction. */
static const int16_t profile_rpm[] = {500, 1000, 1500, 2000, 1500, 1000};
volatile int16_t target_rpm;
volatile uint16_t current_rpm;
volatile uint16_t duty;
volatile int8_t dir;
volatile uint8_t profile_step;
volatile uint8_t motor_running;
volatile uint8_t motor_fault;
volatile uint8_t start_profile;
volatile uint8_t stop_motor;
volatile uint8_t hall_code;
const uint8_t comm_table[8] = {0xFF, 5, 3, 4, 1, 0, 2, 0xFF};
const uint8_t comm_table_rev[8] = {0xFF, 2, 0, 1, 4, 3, 5, 0xFF};
uint8_t last_hall = 0;
/* USER CODE END PV */
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */
void Motor_Commutate(uint8_t step, uint16_t duty);
uint8_t Motor_ReadHall(void);
uint16_t Duty_FromRPM(int16_t rpm);
static void Motor_SetSpeed(int16_t rpm);
static void Motor_Start(void);
static void Motor_Stop(void);

/* USER CODE END PFP */
/* USER CODE BEGIN 0 */
/* Open-loop: duty scales with commanded RPM, NOT measured RPM */
uint16_t Duty_FromRPM(int16_t rpm)
{
    uint16_t abs_rpm = (uint16_t)abs(rpm);
    uint16_t duty = (uint16_t)(DUTY_MIN + (uint32_t)(DUTY_MAX - DUTY_MIN) * abs_rpm / RPM_MAX);
    if (duty > DUTY_MAX)
        duty = DUTY_MAX;
    if (duty < DUTY_MIN)
        duty = DUTY_MIN;
    return duty;
}

uint8_t Motor_ReadHall(void)
{
    return (uint8_t)((HAL_GPIO_ReadPin(H1_PORT, H1_PIN) << 2) |
                     (HAL_GPIO_ReadPin(H2_PORT, H2_PIN) << 1) |
                     HAL_GPIO_ReadPin(H3_PORT, H3_PIN));
}

void Motor_Commutate(uint8_t step, uint16_t duty)
{
    HAL_TIM_PWM_Stop(&htim1, TIM_CHANNEL_1);
    HAL_TIM_PWM_Stop(&htim1, TIM_CHANNEL_2);
    HAL_TIM_PWM_Stop(&htim1, TIM_CHANNEL_3);
    HAL_TIMEx_PWMN_Stop(&htim1, TIM_CHANNEL_1);
    HAL_TIMEx_PWMN_Stop(&htim1, TIM_CHANNEL_2);
    HAL_TIMEx_PWMN_Stop(&htim1, TIM_CHANNEL_3);
    /* A low side started alone (CHxN) follows its own channel's compare
* value. All three get the duty, so the low side is never stuck at the
* reset value 0 (= no current, motor cannot start). */
    __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_1, duty);
    __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_2, duty);
    __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_3, duty);
    switch (step)
    {
        case 0:
            HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_1);
            HAL_TIMEx_PWMN_Start(&htim1, TIM_CHANNEL_2);
            break;
        case 1:
            HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_1);
            HAL_TIMEx_PWMN_Start(&htim1, TIM_CHANNEL_3);
            break;
        case 2:
            HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_2);
            HAL_TIMEx_PWMN_Start(&htim1, TIM_CHANNEL_3);
            break;
        case 3:
            HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_2);
            HAL_TIMEx_PWMN_Start(&htim1, TIM_CHANNEL_1);
            break;
        case 4:
            HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_3);
            HAL_TIMEx_PWMN_Start(&htim1, TIM_CHANNEL_1);
            break;
        case 5:
            HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_3);
            HAL_TIMEx_PWMN_Start(&htim1, TIM_CHANNEL_2);
            break;
        default:
            break;
    }
}

/* target_rpm -> duty and direction */
static void Motor_SetSpeed(int16_t rpm)
{
    if (rpm > RPM_MAX)
        rpm = RPM_MAX;
    if (rpm < RPM_MIN)
        rpm = RPM_MIN;
    target_rpm = rpm;
    duty = Duty_FromRPM(rpm);
    dir = (rpm >= 0) ? -1 : 1;
}

/* Enable the gate driver and energise the step for the rotor's present
* position, so the motor starts from standstill without a push. */
static void Motor_Start(void)
{
    uint8_t hall;
    uint8_t step;
    HAL_GPIO_WritePin(EN_GATE_GPIO_Port, EN_GATE_Pin, GPIO_PIN_SET);
    HAL_Delay(100);
    motor_running = 1;
    hall = Motor_ReadHall();
    last_hall = hall;
    if (hall != 0 && hall != 7)
    {
        step = (dir > 0) ? comm_table[hall] : comm_table_rev[hall];
        if (step != 0xFF)
            Motor_Commutate(step, duty);
    }
}

/* All six FETs off, gate driver off: the motor coasts to a stop */
static void Motor_Stop(void)
{
    HAL_TIM_PWM_Stop(&htim1, TIM_CHANNEL_1);
    HAL_TIM_PWM_Stop(&htim1, TIM_CHANNEL_2);
    HAL_TIM_PWM_Stop(&htim1, TIM_CHANNEL_3);
    HAL_TIMEx_PWMN_Stop(&htim1, TIM_CHANNEL_1);
    HAL_TIMEx_PWMN_Stop(&htim1, TIM_CHANNEL_2);
    HAL_TIMEx_PWMN_Stop(&htim1, TIM_CHANNEL_3);
    HAL_GPIO_WritePin(EN_GATE_GPIO_Port, EN_GATE_Pin, GPIO_PIN_RESET);
    motor_running = 0;
}

/* USER CODE END 0 */
int main(void)
{
    /* USER CODE BEGIN 1 */
    uint32_t step_start = 0; /* when the current profile step began */
    uint32_t last_edge = 0;  /* time of the last Hall change */
    uint32_t win_start = 0;  /* rpm measurement window */
    uint32_t win_edges = 0;
    /* USER CODE END 1 */
    HAL_Init();
    /* Configure the system clock */
    SystemClock_Config();
    /* USER CODE BEGIN SysInit */
    HAL_Delay(500);
    /* USER CODE END SysInit */
    /* Initialize all configured peripherals */
    MX_GPIO_Init();
    MX_TIM1_Init();
    /* USER CODE BEGIN 2 */
    /* Debugger pause / breakpoint: TIM1 outputs off (as if braked), so the
* motor is never left with one FET pair switched on while halted */
    __HAL_DBGMCU_FREEZE_TIM1();
    HAL_TIM_Base_Start(&htim1);
    last_hall = Motor_ReadHall();
    start_profile = 1; /* run the profile once at power-up */
    /* USER CODE END 2 */
    /* Infinite loop */
    /* USER CODE BEGIN WHILE */
    while (1)
    {
        uint32_t now = HAL_GetTick();
        uint8_t hall;
        /* (Re)start the profile. Also used from the debugger: start_profile = 1 */
        if (start_profile)
        {
            start_profile = 0;
            if (motor_running)
                Motor_Stop(); /* restart while running: switch off first */
            motor_fault = 0;
            profile_step = 0;
            Motor_SetSpeed(profile_rpm[0]);
            Motor_Start();
            now = HAL_GetTick();
            step_start = now;
            last_edge = now;
        }
        /* Stop from the debugger: stop_motor = 1 */
        if (stop_motor)
        {
            stop_motor = 0;
            Motor_Stop();
            target_rpm = 0;
            duty = 0;
        }
        /* Next speed every STEP_TIME_MS; after the last entry back to the first */
        if (motor_running && (now - step_start >= STEP_TIME_MS))
        {
            step_start = now;
            profile_step++;
            if (profile_step >= PROFILE_STEPS)
                profile_step = 0;
            Motor_SetSpeed(profile_rpm[profile_step]);
        }
        hall = Motor_ReadHall();
        hall_code = hall;
        /* Only commutate on a genuine, valid Hall transition */
        if (hall != last_hall && hall != 0 && hall != 7)
        {
            if (motor_running)
            {
                uint8_t step = (dir > 0) ? comm_table[hall] : comm_table_rev[hall];
                if (step != 0xFF)
                    Motor_Commutate(step, duty);
            }
            last_hall = hall;
            last_edge = now;
            win_edges++;
        }
        /* Safety: switching but the rotor is not turning */
        if (motor_running && (now - last_edge >= STALL_TIMEOUT_MS))
        {
            Motor_Stop();
            motor_fault = 1;
        }
        /* Measured speed: Hall changes counted over RPM_WINDOW_MS.
* 6 changes per electrical turn, MOTOR_POLE_PAIRS electrical turns per
* mechanical turn. */
        if (now - win_start >= RPM_WINDOW_MS)
        {
            current_rpm = (uint16_t)((win_edges * 60000U) /
                                     (6U * MOTOR_POLE_PAIRS * (now - win_start)));
            win_edges = 0;
            win_start = now;
        }
        /* USER CODE END WHILE */
        /* USER CODE BEGIN 3 */
    }
    /* USER CODE END 3 */
}

void SystemClock_Config(void)
{
    RCC_OscInitTypeDef RCC_OscInitStruct = {0};
    RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};
    __HAL_RCC_PWR_CLK_ENABLE();
    __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);
    RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
    RCC_OscInitStruct.HSEState = RCC_HSE_ON;
    RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
    RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
    RCC_OscInitStruct.PLL.PLLM = 4;
    RCC_OscInitStruct.PLL.PLLN = 80;
    RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
    RCC_OscInitStruct.PLL.PLLQ = 4;
    if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
    {
        Error_Handler();
    }
    RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
    RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
    RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
    RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
    RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV2;
    if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
    {
        Error_Handler();
    }
}

/* MX_TIM1_Init() (tim.c) and MX_GPIO_Init() (gpio.c) are generated from the configuration above */
/* End of File */
```

**What you should see**

Start-up: At power-up the profile starts at target_rpm = 500 (duty 412 of 2000). Motor_Start() enables the gate driver and energises the step for the present Hall code, so the motor starts from standstill without a push.

Commutation: Every valid Hall change selects the next step, so the motor turns continuously in one direction with six steps per electrical revolution; a negative target_rpm reverses it.

Speed profile: target_rpm steps 500 → 1000 → 1500 → 2000 → 1500 → 1000 every 5 s and repeats, with the duty stepping 412, 575, 737, 900.

Measured speed: current_rpm, updated every 250 ms in 10 rpm steps, rises and falls with each duty step. Because the drive is open loop, it does not equal target_rpm exactly; it depends on the supply voltage and the load.

PWM signals: At 20 kHz, centre-aligned, the active high side switches with complementary low-side pulses separated by 500 ns of dead time.

Protection: If the rotor is blocked, the outputs switch off within 1 s and motor_fault reads 1. Halting the debugger freezes TIM1 and turns the outputs off.

---
