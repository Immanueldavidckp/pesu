/*
 * C2000 LAUNCHXL-F280049C (Code Composer Studio + SysConfig)
 * EVERY experiment of this board in one file.
 *
 * Change EXP below to the experiment you want. Only that part is compiled.
 * The SysConfig settings of each experiment are in all.md (top of the repo).
 *
 *   EXP value         experiment                          same code alone in
 *   EXP_LED          LED blink                           led.c
 *   EXP_KEY          Key debounce                        key.c
 *   EXP_BUTTON       Push button (no debounce)           button.c
 *   EXP_ADC          ADC without interrupt               adc.c
 *   EXP_ADCINT       ADC with interrupt                  adcint.c
 *   EXP_MODBUS       Modbus RTU                          modbus.c
 *   EXP_TIMER        Timer                               timer.c
 *   EXP_PWM          PWM                                 pwm.c
 *   EXP_SCI          SCI ASCII                           sci.c
 *   EXP_FIFO         SCI FIFO                            fifo.c
 *   EXP_FIFO2        SCI FIFO blocking / non-blocking    fifo2.c
 *   EXP_DEADBAND     ePWM dead band                      deadband.c
 *   EXP_CHOPPER      ePWM chopper                        chopper.c
 *   EXP_PHASE        ePWM phase shift                    phase.c
 *   EXP_RTOS         FreeRTOS multitasking               rtos.c
 *   EXP_RTC          RTC I2C (DS3231)                    rtc.c
 *   EXP_RTD          Temperature RTD (MAX31865)          rtd.c
 *   EXP_WDOG         Watchdog                            wdog.c
 *   EXP_WDOG2        Watchdog, simple version            wdog2.c
 *   EXP_DAC          DAC triangle/sine/stair/ramp (WAVE) dac.c
 */

#define EXP_LED        1
#define EXP_KEY        2
#define EXP_BUTTON     3
#define EXP_ADC        4
#define EXP_ADCINT     5
#define EXP_MODBUS     6
#define EXP_TIMER      7
#define EXP_PWM        8
#define EXP_SCI        9
#define EXP_FIFO       10
#define EXP_FIFO2      11
#define EXP_DEADBAND   12
#define EXP_CHOPPER    13
#define EXP_PHASE      14
#define EXP_RTOS       15
#define EXP_RTC        16
#define EXP_RTD        17
#define EXP_WDOG       18
#define EXP_WDOG2      19
#define EXP_DAC        20

#ifndef EXP
#define EXP            EXP_LED     /* <-- change this */
#endif

/* ============================================================================
   1) LED blink    [led.c]
   ============================================================================ */
#if EXP == EXP_LED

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

#endif /* EXP_LED */

/* ============================================================================
   2) Key debounce    [key.c]
   ============================================================================ */
#if EXP == EXP_KEY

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

#endif /* EXP_KEY */

/* ============================================================================
   3) Push button (no debounce)    [button.c]
   ============================================================================ */
#if EXP == EXP_BUTTON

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

#endif /* EXP_BUTTON */

/* ============================================================================
   4) ADC without interrupt    [adc.c]
   ============================================================================ */
#if EXP == EXP_ADC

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

#endif /* EXP_ADC */

/* ============================================================================
   5) ADC with interrupt    [adcint.c]
   ============================================================================ */
#if EXP == EXP_ADCINT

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

#endif /* EXP_ADCINT */

/* ============================================================================
   6) Modbus RTU    [modbus.c]
   ============================================================================ */
#if EXP == EXP_MODBUS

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

#endif /* EXP_MODBUS */

/* ============================================================================
   7) Timer    [timer.c]
   ============================================================================ */
#if EXP == EXP_TIMER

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

#endif /* EXP_TIMER */

/* ============================================================================
   8) PWM    [pwm.c]
   ============================================================================ */
#if EXP == EXP_PWM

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

#endif /* EXP_PWM */

/* ============================================================================
   9) SCI ASCII    [sci.c]
   ============================================================================ */
#if EXP == EXP_SCI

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

#endif /* EXP_SCI */

/* ============================================================================
   10) SCI FIFO    [fifo.c]
   ============================================================================ */
#if EXP == EXP_FIFO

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

#endif /* EXP_FIFO */

/* ============================================================================
   11) SCI FIFO blocking / non-blocking    [fifo2.c]
   ============================================================================ */
#if EXP == EXP_FIFO2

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

#endif /* EXP_FIFO2 */

/* ============================================================================
   12) ePWM dead band    [deadband.c]
   ============================================================================ */
#if EXP == EXP_DEADBAND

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

#endif /* EXP_DEADBAND */

/* ============================================================================
   13) ePWM chopper    [chopper.c]
   ============================================================================ */
#if EXP == EXP_CHOPPER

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

#endif /* EXP_CHOPPER */

/* ============================================================================
   14) ePWM phase shift    [phase.c]
   ============================================================================ */
#if EXP == EXP_PHASE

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

#endif /* EXP_PHASE */

/* ============================================================================
   15) FreeRTOS multitasking    [rtos.c]
   ============================================================================ */
#if EXP == EXP_RTOS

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

#endif /* EXP_RTOS */

/* ============================================================================
   16) RTC I2C (DS3231)    [rtc.c]
   ============================================================================ */
#if EXP == EXP_RTC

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

#endif /* EXP_RTC */

/* ============================================================================
   17) Temperature RTD (MAX31865)    [rtd.c]
   ============================================================================ */
#if EXP == EXP_RTD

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

#endif /* EXP_RTD */

/* ============================================================================
   18) Watchdog    [wdog.c]
   ============================================================================ */
#if EXP == EXP_WDOG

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

#endif /* EXP_WDOG */

/* ============================================================================
   19) Watchdog, simple version    [wdog2.c]
   ============================================================================ */
#if EXP == EXP_WDOG2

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

#endif /* EXP_WDOG2 */

/* ============================================================================
   20) DAC triangle/sine/stair/ramp (WAVE)    [dac.c]
   ============================================================================ */
#if EXP == EXP_DAC

/*
 * C2000 (F280049C) DAC waveforms: triangle, sine, staircase, ramp
 * Set WAVE to the program you want to build.
 */
#define WAVE_TRIANGLE  1
#define WAVE_SINE      2
#define WAVE_STAIR     3
#define WAVE_RAMP      4

#define WAVE           WAVE_TRIANGLE

/* ---------------------------------------------------------------- */
#if WAVE == WAVE_TRIANGLE   /* 1) TRIANGLE */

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

    while(1)
    {
        DAC_setShadowValue(DAC0_BASE, (uint16_t)dacValue);

        dacValue += dir * 32;

        if(dacValue >= 4095) { dacValue = 4095; dir = -1; }
        if(dacValue <= 0)    { dacValue = 0; dir = 1; }

        DEVICE_DELAY_US(25);
    }
}

/* ---------------------------------------------------------------- */
#elif WAVE == WAVE_SINE     /* 2) SINUSOIDAL */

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

    while(1)
    {
        for(i = 0; i < 256; i++)
        {
            DAC_setShadowValue(DAC0_BASE,
                (uint16_t)(2048 + 2047 *
                sinf(6.2831853f * i / 256)));

            DEVICE_DELAY_US(25);
        }
    }
}

/* ---------------------------------------------------------------- */
#elif WAVE == WAVE_STAIR    /* 3) STAIRCASE */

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

    while(1)
    {
        DAC_setShadowValue(DAC0_BASE, dacValue);
        dacValue += dir * 256;

        if(dacValue >= 4095) { dacValue = 4095; dir = -1; }
        if(dacValue <= 0)    { dacValue = 0; dir = 1; }

        DEVICE_DELAY_US(500);
    }
}

/* ---------------------------------------------------------------- */
#elif WAVE == WAVE_RAMP     /* 4) RAMP */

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

    while(1)
    {
        DAC_setShadowValue(DAC0_BASE, dacValue);
        dacValue += 4;
        if(dacValue >= 4095) dacValue = 0;
        DEVICE_DELAY_US(10);
    }
}

#endif

#endif /* EXP_DAC */
