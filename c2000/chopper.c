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
