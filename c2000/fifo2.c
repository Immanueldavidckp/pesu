// C2000 SCI FIFO: BLOCKING and NON-BLOCKING read  (LAUNCHXL-F280049C)
// SysConfig: SCI instance "mySCI0", SCIA on GPIO28/GPIO29 (XDS110 COM port),
//            115200 8-N-1, Use FIFO = ON, Use Interrupt = OFF.
// Terminal: 115200 8-N-1. Type characters: each comes back as "recv:x".
//
// MODE 1 = blocking    : CPU waits inside the read call, the LED is frozen.
// MODE 0 = non-blocking: CPU reads only if a character is waiting, the LED keeps blinking.

#include "driverlib.h"
#include "device.h"
#include "board.h"
#include <stdio.h>
#include <string.h>

#define MODE  0                 // 1 = blocking, 0 = non-blocking
#define LED   34U               // on-board LED, active low

static void sendText(const char *s)
{
    // C28x char is 16 bits wide, so a char array is already a uint16_t array
    SCI_writeCharArray(mySCI0_BASE, (const uint16_t *)s, strlen(s));
}

void main(void)
{
    char     buf[20];
    uint16_t rx;
    uint32_t loops = 0;

    Device_init();
    Device_initGPIO();
    Board_init();

    GPIO_setPadConfig(LED, GPIO_PIN_TYPE_STD);
    GPIO_setDirectionMode(LED, GPIO_DIR_MODE_OUT);

    sendText("SCI FIFO ready\r\n");

    while(1)
    {
#if MODE == 1
        // ---------- BLOCKING ----------
        // Waits here until at least one character is in the RX FIFO.
        rx = SCI_readCharBlockingFIFO(mySCI0_BASE);
        snprintf(buf, sizeof(buf), "recv:%c\r\n", rx);
        sendText(buf);
        GPIO_togglePin(LED);    // toggles only when a key is pressed
#else
        // ---------- NON-BLOCKING ----------
        // Look at the RX FIFO level first; read only when it is not empty.
        if(SCI_getRxFIFOStatus(mySCI0_BASE) != SCI_FIFO_RX0)
        {
            rx = SCI_readCharNonBlocking(mySCI0_BASE);
            snprintf(buf, sizeof(buf), "recv:%c\r\n", rx);
            sendText(buf);
        }

        // The CPU is free to do other work between characters
        DEVICE_DELAY_US(1000);
        if(++loops >= 500U)     // about every 0.5 s
        {
            loops = 0;
            GPIO_togglePin(LED);
        }
#endif
    }
}
