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
