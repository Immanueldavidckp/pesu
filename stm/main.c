/*
 * STM32 NUCLEO-F767ZI (STM32CubeIDE)
 * EVERY experiment of this board in one file.
 *
 * Change EXP below to the experiment you want. Only that part is compiled.
 * Most parts are the application part of main.c (the USER CODE blocks); the rest of
 * main.c is generated from the .ioc. The .ioc settings of each one are in all.md.
 *
 *   EXP value         experiment                          same code alone in
 *   EXP_LED          LED blink                           led.c
 *   EXP_BUTTON       Push button                         button.c
 *   EXP_PWM          PWM                                 pwm.c
 *   EXP_UART         SCI / UART                          uart.c
 *   EXP_ADC          ADC                                 adc.c
 *   EXP_RTOS         FreeRTOS multitasking               rtos.c
 *   EXP_ACTUATOR     Actuator DAC (GP8403, I2C)          actuator.c
 *   EXP_RTC          RTC I2C (DS3231)                    rtc.c
 *   EXP_INT          Hardware interrupt push button      int.c
 *   EXP_DAC          DAC triangle/sine/stair/ramp (WAVE) dac.c
 */

#define EXP_LED        1
#define EXP_BUTTON     2
#define EXP_PWM        3
#define EXP_UART       4
#define EXP_ADC        5
#define EXP_RTOS       6
#define EXP_ACTUATOR   7
#define EXP_RTC        8
#define EXP_INT        9
#define EXP_DAC        10

#ifndef EXP
#define EXP            EXP_LED     /* <-- change this */
#endif

/* ============================================================================
   1) LED blink    [led.c]
   ============================================================================ */
#if EXP == EXP_LED

/* Application part of main.c (STM32CubeIDE). The rest of main.c is generated from the .ioc. */
/* PROJECT: LED_BLINK — NUCLEO-F767ZI */
#include "main.h"
#include "eth.h"
#include "usart.h"
#include "usb_otg.h"
#include "gpio.h"

int main(void)
{
    /* Reset of all peripherals, initialise the Flash interface and the Systick. */
    HAL_Init();
    /* Configure the system clock — 96 MHz from the 8 MHz HSE bypass */
    SystemClock_Config();
    /* Initialize all configured peripherals */
    MX_GPIO_Init();
    MX_ETH_Init();
    MX_USART3_UART_Init();
    MX_USB_OTG_FS_PCD_Init();
    /* Infinite loop */
    while (1)
    {
        HAL_GPIO_WritePin(LD1_GPIO_Port, LD1_Pin, GPIO_PIN_SET);
        HAL_Delay(5000);
        HAL_GPIO_WritePin(LD1_GPIO_Port, LD1_Pin, GPIO_PIN_RESET);
        HAL_Delay(5000);
    }
}

void SystemClock_Config(void)
{
    RCC_OscInitTypeDef RCC_OscInitStruct = {0};
    RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};
    HAL_PWR_EnableBkUpAccess();
    __HAL_RCC_PWR_CLK_ENABLE();
    __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE3);
    RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
    RCC_OscInitStruct.HSEState = RCC_HSE_BYPASS;
    RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
    RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
    RCC_OscInitStruct.PLL.PLLM = 4;
    RCC_OscInitStruct.PLL.PLLN = 96;
    RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
    RCC_OscInitStruct.PLL.PLLQ = 4;
    RCC_OscInitStruct.PLL.PLLR = 2;
    if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
    {
        Error_Handler();
    }
    if (HAL_PWREx_EnableOverDrive() != HAL_OK)
    {
        Error_Handler();
    }
    RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
    RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
    RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
    RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
    RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;
    if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_3) != HAL_OK)
    {
        Error_Handler();
    }
}

/* End of File */

#endif /* EXP_LED */

/* ============================================================================
   2) Push button    [button.c]
   ============================================================================ */
#if EXP == EXP_BUTTON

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

#endif /* EXP_BUTTON */

/* ============================================================================
   3) PWM    [pwm.c]
   ============================================================================ */
#if EXP == EXP_PWM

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

#endif /* EXP_PWM */

/* ============================================================================
   4) SCI / UART    [uart.c]
   ============================================================================ */
#if EXP == EXP_UART

/* Application part of main.c (STM32CubeIDE). The rest of main.c is generated from the .ioc. */
/* PROJECT: USART3 RING-BUFFER RECEIVER — NUCLEO-F767ZI
* PD8 = USART3_TX, PD9 = USART3_RX -> ST-Link virtual COM.
* Terminal: 115200 8N1, no flow control.
* SYSCLK 96 MHz, APB1 (USART3 clock) 48 MHz. */
#include "main.h"
#include "usart.h"
#include "gpio.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
/* Power of two so the wrap is a mask, not a modulo (no division in the ISR). */
#define RX_RING_SIZE 256U
#define RX_RING_MASK (RX_RING_SIZE - 1U)
#define LINE_MAX 64U
/* head is written only by the ISR, tail only by main(). Single producer,
single consumer, single aligned word each -> no critical section needed. */
static volatile uint8_t rx_ring[RX_RING_SIZE];
static volatile uint16_t rx_head = 0;
static volatile uint16_t rx_tail = 0;
static volatile uint32_t rx_dropped = 0;
static uint8_t rx_byte; /* landing slot for Receive_IT */
static char line_buf[LINE_MAX];
static uint16_t line_len = 0;

/* ---------------------------- Receive path ---------------------------- */
static void uart_start_rx(void)
{
    HAL_UART_Receive_IT(&huart3, &rx_byte, 1);
}

static uint16_t uart_available(void)
{
    return (uint16_t)((rx_head - rx_tail) & RX_RING_MASK);
}

static int uart_getchar(uint8_t *c)
{
    if (rx_head == rx_tail)
    {
        return 0;
    }
    *c = rx_ring[rx_tail];
    rx_tail = (uint16_t)((rx_tail + 1U) & RX_RING_MASK);
    return 1;
}

/* Runs in interrupt context. Keep it short. */
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance == USART3)
    {
        uint16_t next = (uint16_t)((rx_head + 1U) & RX_RING_MASK);
        if (next != rx_tail)
        {
            rx_ring[rx_head] = rx_byte;
            rx_head = next;
        }
        else
        {
            rx_dropped++;
        }
        /* Re-arm. Without this, reception stops after one byte. */
        HAL_UART_Receive_IT(&huart3, &rx_byte, 1);
    }
}

/* Recovers RX after overrun / framing / noise. */
void HAL_UART_ErrorCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance == USART3)
    {
        __HAL_UART_CLEAR_OREFLAG(huart);
        __HAL_UART_CLEAR_NEFLAG(huart);
        __HAL_UART_CLEAR_FEFLAG(huart);
        __HAL_UART_CLEAR_PEFLAG(huart);
        huart->ErrorCode = HAL_UART_ERROR_NONE;
        HAL_UART_Receive_IT(&huart3, &rx_byte, 1);
    }
}

/* -------------------------- Transmit helpers -------------------------- */
static void uart_write(const uint8_t *data, uint16_t len)
{
    HAL_UART_Transmit(&huart3, (uint8_t *)data, len, HAL_MAX_DELAY);
}

static void uart_puts(const char *s)
{
    uart_write((const uint8_t *)s, (uint16_t)strlen(s));
}

/* Retarget printf() to USART3. */
int _write(int file, char *ptr, int len)
{
    (void)file;
    uart_write((uint8_t *)ptr, (uint16_t)len);
    return len;
}

/* ---------------------------- Line assembly --------------------------- */
static int uart_poll_line(char *out, uint16_t out_size)
{
    uint8_t c;
    while (uart_getchar(&c))
    {
        if (c == '\r' || c == '\n')
        {
            if (line_len == 0) /* swallow the second half of CRLF */
            {
                continue;
            }
            uart_puts("\r\n");
            memcpy(out, line_buf, line_len);
            out[line_len] = '\0';
            int len = (int)line_len;
            line_len = 0;
            return len;
        }
        else if (c == '\b' || c == 0x7F) /* backspace or delete */
        {
            if (line_len > 0)
            {
                line_len--;
                uart_puts("\b \b");
            }
        }
        else if (c >= 0x20 && c < 0x7F) /* printable ASCII */
        {
            if (line_len < (out_size - 1U) && line_len < (LINE_MAX - 1U))
            {
                line_buf[line_len++] = (char)c;
                uart_write(&c, 1); /* echo */
            }
        }
        /* control chars and escape sequences are discarded */
    }
    return -1;
}

/* --------------------------- Command handling ------------------------- */
static void print_help(void)
{
    uart_puts("\r\nCommands:\r\n"
              " help this text\r\n"
              " led on|off control LD1 (PB0, green)\r\n"
              " led toggle toggle LD1\r\n"
              " stats buffer usage and dropped bytes\r\n"
              " <number> echoed back as an integer\r\n"
              " <anything> echoed back as text\r\n\r\n");
}

static void process_command(const char *cmd)
{
    if (strcmp(cmd, "help") == 0 || strcmp(cmd, "?") == 0)
    {
        print_help();
    }
    else if (strcmp(cmd, "led on") == 0)
    {
        HAL_GPIO_WritePin(LD1_GPIO_Port, LD1_Pin, GPIO_PIN_SET);
        uart_puts("LD1 on\r\n");
    }
    else if (strcmp(cmd, "led off") == 0)
    {
        HAL_GPIO_WritePin(LD1_GPIO_Port, LD1_Pin, GPIO_PIN_RESET);
        uart_puts("LD1 off\r\n");
    }
    else if (strcmp(cmd, "led toggle") == 0)
    {
        HAL_GPIO_TogglePin(LD1_GPIO_Port, LD1_Pin);
        uart_puts("LD1 toggled\r\n");
    }
    else if (strcmp(cmd, "stats") == 0)
    {
        printf("in buffer: %u byte(s), capacity: %u, dropped: %lu\r\n",
               (unsigned)uart_available(),
               (unsigned)(RX_RING_SIZE - 1U),
               (unsigned long)rx_dropped);
    }
    else
    {
        /* strtol tells us whether the whole string was a number; atoi cannot. */
        char *end;
        long value = strtol(cmd, &end, 0);
        if (end != cmd && *end == '\0')
        {
            printf("number: %ld (0x%lX)\r\n", value, (unsigned long)value);
        }
        else
        {
            printf("text: \"%s\" (%u chars)\r\n", cmd, (unsigned)strlen(cmd));
        }
    }
}

/* -------------------------------- main -------------------------------- */
int main(void)
{
    char line[LINE_MAX];
    uint32_t last_blink = 0;
    /* Cortex-M7 caches: big speed win on F7. */
    SCB_EnableICache();
    SCB_EnableDCache();
    HAL_Init();
    SystemClock_Config();
    MX_GPIO_Init();
    MX_USART3_UART_Init();
    /* Turn on reception. From here the ISR fills the ring buffer on its own. */
    uart_start_rx();
    uart_puts("\r\n=== USART3 ring-buffer receiver ready ===\r\n");
    print_help();
    uart_puts("> ");
    while (1)
    {
        /* --- Handle user input, without ever blocking on it --- */
        int len = uart_poll_line(line, sizeof(line));
        if (len >= 0)
        {
            process_command(line);
            uart_puts("> ");
        }
        /* --- Unrelated work keeps running while input is idle --- */
        if ((HAL_GetTick() - last_blink) >= 500U)
        {
            last_blink = HAL_GetTick();
            HAL_GPIO_TogglePin(LD2_GPIO_Port, LD2_Pin); /* PB7 blue heartbeat */
        }
    }
}

/* End of File */

#endif /* EXP_UART */

/* ============================================================================
   5) ADC    [adc.c]
   ============================================================================ */
#if EXP == EXP_ADC

/* STM32F767ZI ADC by polling: ADC1 channel 3 on PA3 (Arduino A0, CN9 pin 1).
 * CubeMX generates the rest of main.c; type only the USER CODE parts. */

/* USER CODE BEGIN PV */
volatile uint16_t rawVal  = 0;      /* 0..4095, watch in Live Expressions */
volatile float    voltage = 0.0f;   /* 0..3.3 V */
/* USER CODE END PV */

/* USER CODE BEGIN 0 */
static float ADC_toVoltage(uint16_t raw)
{
  return ((float)raw / 4095.0f) * 3.3f;
}
/* USER CODE END 0 */

int main(void)
{
  HAL_Init();
  SystemClock_Config();
  MX_GPIO_Init();
  MX_USART3_UART_Init();
  MX_ADC1_Init();

  while (1)
  {
    /* USER CODE BEGIN 3 */
    HAL_ADC_Start(&hadc1);                              /* 1. start one conversion      */

    if (HAL_ADC_PollForConversion(&hadc1, 10) == HAL_OK) /* 2. wait for EOC, max 10 ms  */
    {
      rawVal  = (uint16_t)HAL_ADC_GetValue(&hadc1);     /* 3. read the 12-bit result    */
      voltage = ADC_toVoltage(rawVal);                  /* 4. convert to volts          */
    }

    HAL_ADC_Stop(&hadc1);
    HAL_Delay(100);
  }
  /* USER CODE END 3 */
}

#endif /* EXP_ADC */

/* ============================================================================
   6) FreeRTOS multitasking    [rtos.c]
   ============================================================================ */
#if EXP == EXP_RTOS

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

#endif /* EXP_RTOS */

/* ============================================================================
   7) Actuator DAC (GP8403, I2C)    [actuator.c]
   ============================================================================ */
#if EXP == EXP_ACTUATOR

/* Application part of main.c (STM32CubeIDE). The rest of main.c is generated from the .ioc. */
/* USER CODE BEGIN Includes */
#include <stdio.h>
#include <stdbool.h>
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
typedef enum {
 GP8403_RANGE_5V  = 0x00U,
 GP8403_RANGE_10V = 0x11U
} GP8403_Range;
typedef enum {
 GP8403_CH0  = 0U,
 GP8403_CH1  = 1U,
 GP8403_BOTH = 2U
} GP8403_Channel;
/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define DAC_I2C             hi2c1
#define DAC_I2C_ADDR        0x5FU          /* 7-bit address                   */
#define DAC_I2C_TIMEOUT_MS  10U
#define LOG_UART            huart3         /* Nucleo-144 ST-LINK virtual COM  */
/* ---- GP8403 registers ---- */
#define GP8403_REG_OUTPUT_RANGE  0x01U
#define GP8403_REG_CH0           0x02U     /* channel 1 = 0x02 << 1 = 0x04    */
#define GP8403_REG_CH1           0x04U
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */
/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

ETH_TxPacketConfig TxConfig;

ETH_HandleTypeDef heth;

I2C_HandleTypeDef hi2c1;

UART_HandleTypeDef huart3;

PCD_HandleTypeDef hpcd_USB_OTG_FS;

/* USER CODE BEGIN PV */
volatile bool     g_dacOk;       /* chip ACKs its address                 */
volatile uint16_t g_rangemV;     /* 5000 or 10000                         */
volatile uint16_t g_ch0_mV;      /* last value written to channel 0       */
volatile uint16_t g_ch1_mV;      /* last value written to channel 1       */
volatile uint32_t g_i2cErrors;   /* failed I2C transfers */
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_ETH_Init(void);
static void MX_USART3_UART_Init(void);
static void MX_USB_OTG_FS_PCD_Init(void);
static void MX_I2C1_Init(void);
/* USER CODE BEGIN PFP */
static bool     GP8403_isPresent(void);
static bool     GP8403_init(GP8403_Range range);
static bool     GP8403_setRange(GP8403_Range range);
static bool     GP8403_setRaw(uint16_t code12, GP8403_Channel ch);
static bool     GP8403_setVoltage(uint16_t mV, GP8403_Channel ch);
static void     logStatus(void);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
/* ======================= Low-level I2C ======================= */
static bool i2cWrite(const uint8_t *data, uint16_t len)
{
 if (HAL_I2C_Master_Transmit(&DAC_I2C, (uint16_t)(DAC_I2C_ADDR << 1),
                             (uint8_t *)data, len, DAC_I2C_TIMEOUT_MS) != HAL_OK)
 {
   g_i2cErrors++;
   return false;
 }
 return true;
}
/* ======================= GP8403 functions ======================= */
/* "Read": does the chip answer at its address? (same test as begin()) */
static bool GP8403_isPresent(void)
{
 uint8_t reg = GP8403_REG_OUTPUT_RANGE;
 return i2cWrite(&reg, 1U);
}
/* 0-5 V or 0-10 V output range, applies to both channels */
static bool GP8403_setRange(GP8403_Range range)
{
 uint8_t buf[2] = { GP8403_REG_OUTPUT_RANGE, (uint8_t)range };
 g_rangemV = (range == GP8403_RANGE_5V) ? 5000U : 10000U;
 return i2cWrite(buf, 2U);
}
/* Raw 12-bit code 0..4095 */
static bool GP8403_setRaw(uint16_t code12, GP8403_Channel ch)
{
 uint8_t  buf[5];
 uint16_t word;
 if (code12 > 4095U) { code12 = 4095U; }
 word = (uint16_t)(code12 << 4);          /* chip expects left-aligned data */
 if (ch == GP8403_BOTH)
 {
   buf[0] = GP8403_REG_CH0;
   buf[1] = (uint8_t)(word & 0xFFU);      /* LSB first */
   buf[2] = (uint8_t)(word >> 8);
   buf[3] = (uint8_t)(word & 0xFFU);
   buf[4] = (uint8_t)(word >> 8);
   return i2cWrite(buf, 5U);
 }
 buf[0] = (ch == GP8403_CH0) ? GP8403_REG_CH0 : GP8403_REG_CH1;
 buf[1] = (uint8_t)(word & 0xFFU);
 buf[2] = (uint8_t)(word >> 8);
 return i2cWrite(buf, 3U);
}
/* Output voltage in millivolts (0..5000 or 0..10000) */
static bool GP8403_setVoltage(uint16_t mV, GP8403_Channel ch)
{
 uint16_t code;
 bool ok;
 if (mV > g_rangemV) { mV = g_rangemV; }
 code = (uint16_t)(((float)mV / (float)g_rangemV) * 4095.0f);
 ok = GP8403_setRaw(code, ch);
 if (ok)
 {
   if (ch != GP8403_CH1) { g_ch0_mV = mV; }
   if (ch != GP8403_CH0) { g_ch1_mV = mV; }
 }
 return ok;
}
static bool GP8403_init(GP8403_Range range)
{
 g_ch0_mV = 0U;
 g_ch1_mV = 0U;
 g_dacOk = GP8403_isPresent();
 if (g_dacOk)
 {
   g_dacOk = GP8403_setRange(range);
 }
 return g_dacOk;
}
/* ======================= UART3 output via printf ======================= */
/* Redirect printf() to USART3 (ST-LINK virtual COM port, 115200 8N1).
* newlib calls _write() for every printf. */
int _write(int file, char *ptr, int len)
{
 (void)file;
 HAL_UART_Transmit(&LOG_UART, (uint8_t *)ptr, (uint16_t)len, HAL_MAX_DELAY);
 return len;
}
/* Print mV as "V.VVV" without needing float printf support */
static void printVolts(uint32_t mV)
{
 printf("%lu.%03lu V", (unsigned long)(mV / 1000U), (unsigned long)(mV % 1000U));
}
static void logStatus(void)
{
 static uint32_t sample = 0U;
 printf("[%5lu] DAC: %s", (unsigned long)sample++, g_dacOk ? "OK" : "NOT FOUND");
 if (g_dacOk)
 {
   printf(" | CH0 set: ");      printVolts(g_ch0_mV);
   printf(" | CH1 set: ");      printVolts(g_ch1_mV);
 }
 printf(" | I2C errors: %lu\r\n", (unsigned long)g_i2cErrors);
}
/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */
    static const uint16_t steps_mV[] = { 0U, 2500U, 5000U, 7500U, 10000U };
      uint32_t step = 0U;
  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */
  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */
  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_ETH_Init();
  MX_USART3_UART_Init();
  MX_USB_OTG_FS_PCD_Init();
  MX_I2C1_Init();
  /* USER CODE BEGIN 2 */
 setvbuf(stdout, NULL, _IONBF, 0);          /* send each printf immediately */
   printf("\r\n==== GP8403 DAC test (I2C1 PB8/PB9, addr 0x%02X) ====\r\n",
          (unsigned)DAC_I2C_ADDR);
   if (GP8403_init(GP8403_RANGE_10V))
   {
     printf("GP8403 found, range 0-10 V\r\n");
   }
   else
   {
     printf("GP8403 NOT found - check wiring, power and DIP address\r\n");
   }
   GP8403_setVoltage(3300U, GP8403_CH1);
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
   while (1)
     {
       g_dacOk = GP8403_isPresent();
       if (!g_dacOk)
       {
         GP8403_init(GP8403_RANGE_10V);         /* retry, e.g. module reconnected */
       }
       else
       {
         /* Channel 0: 0 -> 2.5 -> 5 -> 7.5 -> 10 V, 3 s each */
         GP8403_setVoltage(steps_mV[step], GP8403_CH0);
         step = (step + 1U) % (sizeof(steps_mV) / sizeof(steps_mV[0]));
       }
       HAL_GPIO_TogglePin(GPIOB, g_dacOk ? LD1_Pin : LD3_Pin);   /* green = OK, red = no DAC */
       logStatus();
       HAL_Delay(3000);                         /* 3 s per step: time to read the multimeter */
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
 }
  /* USER CODE END 3 */
}

#endif /* EXP_ACTUATOR */

/* ============================================================================
   8) RTC I2C (DS3231)    [rtc.c]
   ============================================================================ */
#if EXP == EXP_RTC

/* STM32F767ZI + DS3231 RTC over I2C1 (PB8 = SCL, PB9 = SDA), time printed on USART3.
 * CubeMX generates the rest of main.c; type only the USER CODE parts. */

/* USER CODE BEGIN Includes */
#include <stdio.h>
/* USER CODE END Includes */

/* USER CODE BEGIN PD */
#define DS3231_ADDR   (0x68 << 1)   /* 7-bit address 0x68, HAL wants it shifted left by 1 */
#define DS3231_REG_SECONDS  0x00    /* registers 0x00..0x06 = sec min hour day date month year */
/* USER CODE END PD */

/* USER CODE BEGIN PV */
typedef struct
{
  uint8_t  sec, min, hour;          /* 24-hour clock */
  uint8_t  day;                     /* day of week 1..7 */
  uint8_t  date, month;
  uint16_t year;                    /* 2000..2099 */
} RTC_Time;

RTC_Time now;                       /* watch in Live Expressions */
volatile uint32_t i2c_errors = 0;
/* USER CODE END PV */

/* USER CODE BEGIN 0 */
/* printf -> USART3 (ST-LINK virtual COM port, 115200 8-N-1) */
int _write(int file, char *ptr, int len)
{
  (void)file;
  HAL_UART_Transmit(&huart3, (uint8_t *)ptr, (uint16_t)len, HAL_MAX_DELAY);
  return len;
}

/* The DS3231 stores every value in BCD: 0x59 means 59 */
static uint8_t bcd2dec(uint8_t b) { return (uint8_t)((b >> 4) * 10U + (b & 0x0FU)); }
static uint8_t dec2bcd(uint8_t d) { return (uint8_t)(((d / 10U) << 4) | (d % 10U)); }

/* Write 7 registers starting at 0x00: START, 0xD0, 0x00, 7 data bytes, STOP */
static HAL_StatusTypeDef DS3231_SetTime(const RTC_Time *t)
{
  uint8_t buf[7];
  buf[0] = dec2bcd(t->sec);
  buf[1] = dec2bcd(t->min);
  buf[2] = dec2bcd(t->hour);                    /* bit 6 = 0 -> 24-hour mode */
  buf[3] = dec2bcd(t->day);
  buf[4] = dec2bcd(t->date);
  buf[5] = dec2bcd(t->month);
  buf[6] = dec2bcd((uint8_t)(t->year - 2000U));
  return HAL_I2C_Mem_Write(&hi2c1, DS3231_ADDR, DS3231_REG_SECONDS,
                           I2C_MEMADD_SIZE_8BIT, buf, 7, 100);
}

/* Read 7 registers: START, 0xD0, 0x00, repeated START, 0xD1, 7 bytes, NACK, STOP */
static HAL_StatusTypeDef DS3231_ReadTime(RTC_Time *t)
{
  uint8_t buf[7];
  if (HAL_I2C_Mem_Read(&hi2c1, DS3231_ADDR, DS3231_REG_SECONDS,
                       I2C_MEMADD_SIZE_8BIT, buf, 7, 100) != HAL_OK)
  {
    i2c_errors++;
    return HAL_ERROR;
  }
  t->sec   = bcd2dec(buf[0] & 0x7FU);
  t->min   = bcd2dec(buf[1] & 0x7FU);
  t->hour  = bcd2dec(buf[2] & 0x3FU);           /* mask the 12/24 bits */
  t->day   = bcd2dec(buf[3] & 0x07U);
  t->date  = bcd2dec(buf[4] & 0x3FU);
  t->month = bcd2dec(buf[5] & 0x1FU);           /* mask the century bit */
  t->year  = (uint16_t)(2000U + bcd2dec(buf[6]));
  return HAL_OK;
}
/* USER CODE END 0 */

int main(void)
{
  HAL_Init();
  SystemClock_Config();
  MX_GPIO_Init();
  MX_USART3_UART_Init();
  MX_I2C1_Init();

  /* USER CODE BEGIN 2 */
  printf("\r\n--- DS3231 RTC on I2C1 ---\r\n");

  if (HAL_I2C_IsDeviceReady(&hi2c1, DS3231_ADDR, 3, 100) != HAL_OK)
  {
    printf("DS3231 not found: check SDA/SCL, 3.3 V, GND and pull-ups\r\n");
  }

  /* Set the time once. Comment these lines out after the first run,
     or the clock goes back to this value at every reset. */
  RTC_Time set = { .sec = 0, .min = 30, .hour = 13, .day = 5,
                   .date = 11, .month = 9, .year = 2020 };
  DS3231_SetTime(&set);
  /* USER CODE END 2 */

  while (1)
  {
    /* USER CODE BEGIN 3 */
    if (DS3231_ReadTime(&now) == HAL_OK)
    {
      printf("%02u-%02u-%04u  %02u:%02u:%02u\r\n",
             now.date, now.month, now.year, now.hour, now.min, now.sec);
      HAL_GPIO_TogglePin(GPIOB, GPIO_PIN_0);          /* LD1 green = reading OK */
    }
    else
    {
      printf("I2C read error\r\n");
      HAL_GPIO_TogglePin(GPIOB, GPIO_PIN_14);         /* LD3 red = no answer */
    }
    HAL_Delay(1000);
  }
  /* USER CODE END 3 */
}

#endif /* EXP_RTC */

/* ============================================================================
   9) Hardware interrupt push button    [int.c]
   ============================================================================ */
#if EXP == EXP_INT

/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "eth.h"
#include "usart.h"
#include "usb_otg.h"
#include "gpio.h"
#include <stdio.h>
#include <string.h>

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
volatile uint8_t  button_flag = 0;     // set by ISR, cleared by main loop
volatile uint32_t press_count = 0;
volatile uint32_t last_press_tick = 0; // for debounce
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_ETH_Init();
  MX_USART3_UART_Init();
  MX_USB_OTG_FS_PCD_Init();
  /* USER CODE BEGIN 2 */
  char start_msg[] = "\r\n--- EXTI Button Demo: press the blue button ---\r\n";
  HAL_UART_Transmit(&huart3, (uint8_t*)start_msg, strlen(start_msg), HAL_MAX_DELAY);
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */
	  if (button_flag)
	  {
	      button_flag = 0;

	      char msg[64];
	      int len = snprintf(msg, sizeof(msg),
	                         "Button pressed! Count = %lu\r\n", press_count);
	      HAL_UART_Transmit(&huart3, (uint8_t*)msg, len, HAL_MAX_DELAY);

	      HAL_GPIO_TogglePin(GPIOB, GPIO_PIN_0);   // LD1 toggle
	  }
    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure LSE Drive Capability
  */
  HAL_PWR_EnableBkUpAccess();

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE3);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_BYPASS;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 4;
  RCC_OscInitStruct.PLL.PLLN = 96;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 4;
  RCC_OscInitStruct.PLL.PLLR = 2;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Activate the Over-Drive mode
  */
  if (HAL_PWREx_EnableOverDrive() != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_3) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
    if (GPIO_Pin == GPIO_PIN_13)            // PC13 = user button
    {
        uint32_t now = HAL_GetTick();
        if ((now - last_press_tick) > 200)  // 200 ms software debounce
        {
            last_press_tick = now;
            press_count++;
            button_flag = 1;                // tell main loop to print
        }
    }
}
/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */

#endif /* EXP_INT */

/* ============================================================================
   10) DAC triangle/sine/stair/ramp (WAVE)    [dac.c]
   ============================================================================ */
#if EXP == EXP_DAC

/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : STM32F767ZI (NUCLEO-F767ZI) DAC waveforms on PA4 (DAC_OUT1):
  *                   triangle, sine, staircase, ramp.
  *                   Set WAVE below to the program you want to build.
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <math.h>
#include <stdint.h>
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define WAVE_TRIANGLE  1
#define WAVE_SINE      2
#define WAVE_STAIR     3
#define WAVE_RAMP      4

#define WAVE           WAVE_TRIANGLE

#define SAMPLES 100
#define PI 3.14159265f
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

DAC_HandleTypeDef hdac;

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_DAC_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_DAC_Init();
  /* USER CODE BEGIN 2 */
  HAL_DAC_Start(&hdac, DAC_CHANNEL_1);
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */

#if WAVE == WAVE_TRIANGLE      /* 1) TRIANGLE */
  uint32_t dacValue = 0;
  int direction = 1;

  while (1)
  {
      HAL_DAC_SetValue(&hdac,
                       DAC_CHANNEL_1,
                       DAC_ALIGN_12B_R,
                       dacValue);

      if (direction == 1)
      {
          dacValue++;

          if (dacValue >= 4095)
          {
              dacValue = 4095;
              direction = -1;
          }
      }
      else
      {
          dacValue--;

          if (dacValue == 0)
          {
              direction = 1;
          }
      }
  }

#elif WAVE == WAVE_SINE        /* 2) SINUSOIDAL */
  while (1)
  {
      for (uint32_t i = 0; i < SAMPLES; i++)
      {
          float angle = (2.0f * PI * i) / SAMPLES;

          uint32_t dacValue =
              (uint32_t)(2047.5f + 2047.5f * sinf(angle));

          HAL_DAC_SetValue(&hdac,
                           DAC_CHANNEL_1,
                           DAC_ALIGN_12B_R,
                           dacValue);

          HAL_Delay(1);
      }
  }

#elif WAVE == WAVE_STAIR       /* 3) STAIRCASE */
  uint32_t dacValue = 0;
  while (1)
  {
      // Set current DAC output
      HAL_DAC_SetValue(&hdac, DAC_CHANNEL_1,
                       DAC_ALIGN_12B_R, dacValue);

      // Increase staircase
      dacValue = dacValue + 512;

      // If maximum is reached, start decreasing
      if (dacValue >= 4095)
      {
          dacValue = 4095;

          while (dacValue > 0)
          {
              HAL_DAC_SetValue(&hdac, DAC_CHANNEL_1,
                               DAC_ALIGN_12B_R, dacValue);

              HAL_Delay(100);

              if (dacValue >= 512)
                  dacValue -= 512;
              else
                  dacValue = 0;
          }

          dacValue = 0;
      }

      HAL_Delay(100);
  }

#elif WAVE == WAVE_RAMP        /* 4) RAMP */
  uint32_t dacValue = 0;
  while (1)
  {
      uint32_t i;

      /* RISING RAMP: 0 TO 4095 */

      for (i = 0; i <= 4095; i++)
      {
          dacValue = i;

          HAL_DAC_SetValue(&hdac,
                           DAC_CHANNEL_1,
                           DAC_ALIGN_12B_R,
                           dacValue);
      }

      /* SUDDENLY RESET TO ZERO */

      dacValue = 0;

      HAL_DAC_SetValue(&hdac,
                       DAC_CHANNEL_1,
                       DAC_ALIGN_12B_R,
                       dacValue);
  }
#endif

  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_BYPASS;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 4;
  RCC_OscInitStruct.PLL.PLLN = 216;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 9;
  RCC_OscInitStruct.PLL.PLLR = 2;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Activate the Over-Drive mode
  */
  if (HAL_PWREx_EnableOverDrive() != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV4;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV2;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_7) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief DAC Initialization Function
  * @param None
  * @retval None
  */
static void MX_DAC_Init(void)
{

  /* USER CODE BEGIN DAC_Init 0 */

  /* USER CODE END DAC_Init 0 */

  DAC_ChannelConfTypeDef sConfig = {0};

  /* USER CODE BEGIN DAC_Init 1 */

  /* USER CODE END DAC_Init 1 */

  /** DAC Initialization
  */
  hdac.Instance = DAC;
  if (HAL_DAC_Init(&hdac) != HAL_OK)
  {
    Error_Handler();
  }

  /** DAC channel OUT1 config
  */
  sConfig.DAC_Trigger = DAC_TRIGGER_NONE;
  sConfig.DAC_OutputBuffer = DAC_OUTPUTBUFFER_ENABLE;
  if (HAL_DAC_ConfigChannel(&hdac, &sConfig, DAC_CHANNEL_1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN DAC_Init 2 */

  /* USER CODE END DAC_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  /* USER CODE BEGIN MX_GPIO_Init_1 */

  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOH_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */

#endif /* EXP_DAC */
