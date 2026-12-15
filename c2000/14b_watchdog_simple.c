// C2000 WATCHDOG, simple demo  (LAUNCHXL-F280049C, empty SysConfig)
// SERVICE_DOG 1 : the loop services the watchdog -> wakeCount stays 0, LED blinks
// SERVICE_DOG 0 : nobody services it -> WAKE interrupt about every 13 ms, wakeCount climbs

#include "driverlib.h"
#include "device.h"

#define SERVICE_DOG  1
#define LED          34U           // active low

volatile uint32_t wakeCount = 0;   // number of watchdog interrupts
volatile uint32_t loopCount = 0;

__interrupt void wakeupISR(void);

void main(void)
{
    Device_init();                 // Device_init() switches the watchdog OFF
    Device_initGPIO();
    GPIO_setPadConfig(LED, GPIO_PIN_TYPE_STD);
    GPIO_setDirectionMode(LED, GPIO_DIR_MODE_OUT);

    Interrupt_initModule();
    Interrupt_initVectorTable();
    Interrupt_register(INT_WAKE, &wakeupISR);

    // Interrupt instead of reset, so the debugger stays connected.
    // For a real product use SYSCTL_WD_MODE_RESET.
    SysCtl_setWatchdogMode(SYSCTL_WD_MODE_INTERRUPT);
    Interrupt_enable(INT_WAKE);
    EINT;
    ERTM;

    SysCtl_serviceWatchdog();      // start from a full count
    SysCtl_enableWatchdog();       // timeout = 512 x 256 / 10 MHz = 13.1 ms

    while(1)
    {
        loopCount++;
        DEVICE_DELAY_US(5000);     // 5 ms of "work", shorter than the 13.1 ms timeout
#if SERVICE_DOG
        SysCtl_serviceWatchdog();  // writes 0x55 then 0xAA to WDKEY: counter back to 0
#endif
        if((loopCount % 100U) == 0U)
        {
            GPIO_togglePin(LED);
        }
    }
}

__interrupt void wakeupISR(void)
{
    wakeCount++;
    Interrupt_clearACKGroup(INTERRUPT_ACK_GROUP1);   // WAKE is in PIE group 1
}
