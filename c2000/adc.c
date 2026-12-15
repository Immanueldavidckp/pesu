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
