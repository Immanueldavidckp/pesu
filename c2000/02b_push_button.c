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
