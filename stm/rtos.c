/* Application part of main.c (STM32CubeIDE). The rest of main.c is generated from the .ioc. */
/* PROJECT: FREERTOS MULTITASKING — NUCLEO-F767ZI */
#include "main.h"
#include "string.h"
#include "cmsis_os.h"
osThreadId task0Handle;
osThreadId task1Handle;
osThreadId task3Handle;
osThreadId task4Handle;
void StartDefaultTask(void const *argument);
void StartTask02(void const *argument);
void StartTask03(void const *argument);
void StartTask04(void const *argument);
static void burn_cpu_ms(uint32_t ms);

int main(void)
{
    HAL_Init();
    SystemClock_Config();
    MX_GPIO_Init();
    MX_ETH_Init();
    MX_USART3_UART_Init();
    MX_USB_OTG_FS_PCD_Init();
    /* Create the thread(s) */
    osThreadDef(task0, StartDefaultTask, osPriorityIdle, 0, 256);
    task0Handle = osThreadCreate(osThread(task0), NULL);
    osThreadDef(task1, StartTask02, osPriorityHigh, 0, 256);
    task1Handle = osThreadCreate(osThread(task1), NULL);
    osThreadDef(task3, StartTask03, osPriorityAboveNormal, 0, 256);
    task3Handle = osThreadCreate(osThread(task3), NULL);
    osThreadDef(task4, StartTask04, osPriorityNormal, 0, 256);
    task4Handle = osThreadCreate(osThread(task4), NULL);
    /* Start scheduler */
    osKernelStart();
    /* We should never get here as control is now taken by the scheduler */
    while (1)
    {
    }
}

/**
* @brief Occupies the CPU for ms milliseconds.
* Does NOT block and does NOT yield - the task stays Running/Ready,
* so it can only lose the CPU to a HIGHER priority task.
*/
static void burn_cpu_ms(uint32_t ms)
{
    uint32_t start = osKernelSysTick();
    while ((osKernelSysTick() - start) < ms)
    {
        __NOP();
    }
}

/**
* @brief task0 - osPriorityIdle. Blocks only, never busy-waits, so the
* FreeRTOS idle task is not starved.
*/
void StartDefaultTask(void const *argument)
{
    for (;;)
    {
        osDelay(500);
    }
}

/**
* @brief task1 - osPriorityHigh -> LD1. Sleeps 1 s, then holds the CPU for
* 200 ms. Preempts every other task.
*/
void StartTask02(void const *argument)
{
    for (;;)
    {
        osDelay(1000); /* blocked -> lower tasks run */
        HAL_GPIO_WritePin(LD1_GPIO_Port, LD1_Pin, GPIO_PIN_SET);
        burn_cpu_ms(200); /* steals the CPU from task4 */
        HAL_GPIO_WritePin(LD1_GPIO_Port, LD1_Pin, GPIO_PIN_RESET);
    }
}

/**
* @brief task3 - osPriorityAboveNormal -> LD2. Sleeps 1.5 s, then holds the
* CPU for 300 ms. Preempts task4 and task0, loses to task1.
*/
void StartTask03(void const *argument)
{
    for (;;)
    {
        osDelay(1500); /* blocked -> lower tasks run */
        HAL_GPIO_WritePin(LD2_GPIO_Port, LD2_Pin, GPIO_PIN_SET);
        burn_cpu_ms(300); /* steals the CPU from task4 */
        HAL_GPIO_WritePin(LD2_GPIO_Port, LD2_Pin, GPIO_PIN_RESET);
    }
}

/**
* @brief task4 - osPriorityNormal -> LD3. Wants 3 s of solid CPU work, but
* gets interrupted by task1 and task3, so LD3 stays on for about 4 s.
*/
void StartTask04(void const *argument)
{
    for (;;)
    {
        HAL_GPIO_WritePin(LD3_GPIO_Port, LD3_Pin, GPIO_PIN_SET);
        burn_cpu_ms(3000); /* 3 s of real CPU work */
        HAL_GPIO_WritePin(LD3_GPIO_Port, LD3_Pin, GPIO_PIN_RESET);
        osDelay(500); /* release the CPU */
    }
}

/* End of File */
