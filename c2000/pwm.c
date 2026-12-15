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
