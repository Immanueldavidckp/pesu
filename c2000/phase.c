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
