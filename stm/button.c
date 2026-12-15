/* Application part of main.c (STM32CubeIDE). The rest of main.c is generated from the .ioc. */
/* PROJECT: PUSH_BUTTON — NUCLEO-F767ZI */
#include "main.h"
#include "eth.h"
#include "usart.h"
#include "usb_otg.h"
#include "gpio.h"

int main(void)
{
    HAL_Init();
    SystemClock_Config();
    MX_GPIO_Init();
    MX_ETH_Init();
    MX_USART3_UART_Init();
    MX_USB_OTG_FS_PCD_Init();
    /* Infinite loop */
    while (1)
    {
        if (HAL_GPIO_ReadPin(USER_Btn_GPIO_Port, USER_Btn_Pin))
        {
            HAL_GPIO_WritePin(LD1_GPIO_Port, LD1_Pin, GPIO_PIN_SET);
            HAL_Delay(5000);
            HAL_GPIO_WritePin(LD1_GPIO_Port, LD1_Pin, GPIO_PIN_RESET);
            HAL_Delay(5000);
        }
    }
}

/* SystemClock_Config() is identical to Experiment 12 */
/* End of File */
