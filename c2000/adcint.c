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
