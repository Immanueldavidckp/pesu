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
