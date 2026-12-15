/* Application part of main.c (STM32CubeIDE). The rest of main.c is generated from the .ioc. */
/* PROJECT: PWM — NUCLEO-F767ZI */
#include "main.h"
#include "eth.h"
#include "tim.h"
#include "usart.h"
#include "usb_otg.h"
#include "gpio.h"

int main(void)
{
    HAL_Init();
    SystemClock_Config();
    /* Initialize all configured peripherals */
    MX_GPIO_Init();
    MX_ETH_Init();
    MX_USART3_UART_Init();
    MX_USB_OTG_FS_PCD_Init();
    MX_TIM1_Init();
    /* USER CODE BEGIN 2 */
    HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_1);
    /* USER CODE END 2 */
    /* Infinite loop */
    while (1)
    {
    }
}

/* SystemClock_Config() is identical to Experiment 12 */
/* End of File */
