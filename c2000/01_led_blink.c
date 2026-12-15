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
