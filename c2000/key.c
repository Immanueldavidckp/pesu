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
