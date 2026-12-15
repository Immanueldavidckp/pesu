/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : CAN door node (STM32F103C8T6) - door motor 0 -> 75 deg and back
  ******************************************************************************
  * Command path: steering-wheel "Front Door" button -> LabVIEW -> UART ->
  *               STM32F446 master -> CAN 0x103, 1 byte: 1 = open, 2 = close
  *               (back door button -> 0x104; flash this same code with
  *                DOOR_CAN_ID 0x104 on the back-door board)
  * CAN    : PA11 RX / PA12 TX, 500 kbit/s (must match the F446 master)
  * Motor  : L298N-type driver, PB0 = IN1, PB1 = IN2, PA6 = ENA (TIM3 CH1 PWM 1 kHz)
  * LED    : PB2 on while the door is open or moving
  *
  * There is no angle sensor, so the angle comes from motor run time:
  * door_pos_ms counts up while opening and down while closing,
  * 0 = closed, door_travel_ms = fully open (75 deg). The motor can never be
  * driven past either end, a second press reverses it, and a press in the
  * middle of a move brings it back exactly as far as it went.
  * Power the board up with the door CLOSED - that is the 0 reference.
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

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define DOOR_CAN_ID            0x103  /* 0x103 = front door motor, 0x104 = back door motor */
#define DOOR_CMD_OPEN          1
#define DOOR_CMD_CLOSE         2

#define DOOR_PWM_DUTY          900    /* out of 1000 (TIM3 ARR = 999) */
#define DOOR_TRAVEL_MS_DEFAULT 500    /* run time for 0 -> 75 deg at DOOR_PWM_DUTY - CALIBRATE */
#define DOOR_REVERSE_PAUSE_MS  100    /* stop this long before changing direction (gearbox) */
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
CAN_HandleTypeDef hcan;

TIM_HandleTypeDef htim3;

/* USER CODE BEGIN PV */
typedef enum {
  DOOR_CLOSED = 0,
  DOOR_OPENING,
  DOOR_OPEN,
  DOOR_CLOSING
} DoorState;

/* Tune this live in the debugger (Live Expressions) until the door stops at
   75 deg, then copy the value into DOOR_TRAVEL_MS_DEFAULT. */
volatile uint32_t  door_travel_ms = DOOR_TRAVEL_MS_DEFAULT;

volatile DoorState door_state  = DOOR_CLOSED;  /* watch in the debugger */
volatile int32_t   door_pos_ms = 0;            /* 0 = closed ... door_travel_ms = 75 deg */
volatile uint32_t  door_cmd_count = 0;         /* how many door commands were received */
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_CAN_Init(void);
static void MX_TIM3_Init(void);
/* USER CODE BEGIN PFP */
void Motor_PWM_50(void);
void Motor_Forward(void);
void Motor_Reverse(void);
void Motor_Stop(void);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
CAN_RxHeaderTypeDef   RxHeader;
uint8_t               RxData[8];

volatile uint8_t      door_cmd_value = 0;   /* last command byte from the master */
volatile uint8_t      door_cmd_new   = 0;   /* set by the CAN interrupt, cleared by main */

/* CAN log for debugging: the last 32 frames seen on the bus (any ID).
   can_log[i] = (StdId << 16) | (DLC << 8) | data[0]; can_log_idx = next slot. */
#define CAN_LOG_SIZE 32
volatile uint32_t     can_log[CAN_LOG_SIZE];
volatile uint32_t     can_log_idx   = 0;
volatile uint32_t     can_rx_total  = 0;    /* all frames received, any ID */

void HAL_CAN_RxFifo1MsgPendingCallback(CAN_HandleTypeDef *hcan)
{
    if (HAL_CAN_GetRxMessage(hcan, CAN_RX_FIFO1, &RxHeader, RxData) == HAL_OK)
    {
        can_rx_total++;
        can_log[can_log_idx % CAN_LOG_SIZE] =
            ((RxHeader.StdId & 0x7FF) << 16) | ((RxHeader.DLC & 0xF) << 8) | RxData[0];
        can_log_idx++;

        if (RxHeader.IDE == CAN_ID_STD && RxHeader.StdId == DOOR_CAN_ID && RxHeader.DLC >= 1)
        {
            if (RxData[0] == DOOR_CMD_OPEN || RxData[0] == DOOR_CMD_CLOSE)
            {
                door_cmd_value = RxData[0];
                door_cmd_new   = 1;
                door_cmd_count++;
            }
        }
    }
}

/* Start moving the door towards the commanded end. Returns 1 if the motor started. */
static uint8_t Door_Handle_Command(uint8_t cmd)
{
    uint8_t moving = (door_state == DOOR_OPENING || door_state == DOOR_CLOSING);

    if (cmd == DOOR_CMD_OPEN)
    {
        if (door_state == DOOR_OPENING) return 0;               /* already going there */
        if (door_pos_ms >= (int32_t)door_travel_ms) {           /* already open */
            door_state = DOOR_OPEN;
            return 0;
        }
        if (moving) { Motor_Stop(); HAL_Delay(DOOR_REVERSE_PAUSE_MS); }
        door_state = DOOR_OPENING;
        Motor_Reverse();                                        /* open = reverse (as before) */
        return 1;
    }
    else /* DOOR_CMD_CLOSE */
    {
        if (door_state == DOOR_CLOSING) return 0;
        if (door_pos_ms <= 0) {                                 /* already closed */
            door_state = DOOR_CLOSED;
            return 0;
        }
        if (moving) { Motor_Stop(); HAL_Delay(DOOR_REVERSE_PAUSE_MS); }
        door_state = DOOR_CLOSING;
        Motor_Forward();                                        /* close = forward (as before) */
        return 1;
    }
}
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
  MX_CAN_Init();
  MX_TIM3_Init();
  /* USER CODE BEGIN 2 */
  Motor_Stop();
  HAL_CAN_Start(&hcan);
  HAL_CAN_ActivateNotification(&hcan, CAN_IT_RX_FIFO1_MSG_PENDING);
  HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_1);

  uint32_t last_tick = HAL_GetTick();
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
    /* 1. New command from the F446 master? */
    if (door_cmd_new)
    {
        __disable_irq();
        uint8_t cmd  = door_cmd_value;
        door_cmd_new = 0;
        __enable_irq();

        if (Door_Handle_Command(cmd))
        {
            last_tick = HAL_GetTick();   /* don't count the reverse pause as travel */
        }
    }

    /* 2. Track position while the motor runs; stop exactly at each end */
    uint32_t now = HAL_GetTick();
    int32_t  dt  = (int32_t)(now - last_tick);
    last_tick = now;

    if (door_state == DOOR_OPENING)
    {
        door_pos_ms += dt;
        if (door_pos_ms >= (int32_t)door_travel_ms)
        {
            door_pos_ms = (int32_t)door_travel_ms;
            Motor_Stop();
            door_state = DOOR_OPEN;          /* 75 deg */
        }
    }
    else if (door_state == DOOR_CLOSING)
    {
        door_pos_ms -= dt;
        if (door_pos_ms <= 0)
        {
            door_pos_ms = 0;
            Motor_Stop();
            door_state = DOOR_CLOSED;        /* 0 deg */
        }
    }

    /* 3. PB2 LED: on while the door is not closed */
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_2,
                      (door_state == DOOR_CLOSED) ? GPIO_PIN_RESET : GPIO_PIN_SET);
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

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.HSEPredivValue = RCC_HSE_PREDIV_DIV1;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL9;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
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

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief CAN Initialization Function
  * @param None
  * @retval None
  */
static void MX_CAN_Init(void)
{

  /* USER CODE BEGIN CAN_Init 0 */

  /* USER CODE END CAN_Init 0 */

  /* USER CODE BEGIN CAN_Init 1 */

  /* USER CODE END CAN_Init 1 */
  hcan.Instance = CAN1;
  hcan.Init.Prescaler = 4;
  hcan.Init.Mode = CAN_MODE_NORMAL;
  hcan.Init.SyncJumpWidth = CAN_SJW_1TQ;
  hcan.Init.TimeSeg1 = CAN_BS1_15TQ;
  hcan.Init.TimeSeg2 = CAN_BS2_2TQ;
  hcan.Init.TimeTriggeredMode = DISABLE;
  hcan.Init.AutoBusOff = ENABLE;
  hcan.Init.AutoWakeUp = DISABLE;
  hcan.Init.AutoRetransmission = ENABLE;
  hcan.Init.ReceiveFifoLocked = DISABLE;
  hcan.Init.TransmitFifoPriority = DISABLE;
  if (HAL_CAN_Init(&hcan) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN CAN_Init 2 */
  CAN_FilterTypeDef canfilterconfig;
    canfilterconfig.FilterActivation = CAN_FILTER_ENABLE;
    canfilterconfig.FilterBank = 0;
    canfilterconfig.FilterFIFOAssignment = CAN_FILTER_FIFO1;
    canfilterconfig.FilterIdHigh = 0x0000;
    canfilterconfig.FilterIdLow = 0x0000;
    canfilterconfig.FilterMaskIdHigh = 0x0000;
    canfilterconfig.FilterMaskIdLow = 0x0000;
    canfilterconfig.FilterMode = CAN_FILTERMODE_IDMASK;
    canfilterconfig.FilterScale = CAN_FILTERSCALE_32BIT;
    canfilterconfig.SlaveStartFilterBank = 14;

    HAL_CAN_ConfigFilter(&hcan, &canfilterconfig);
  /* USER CODE END CAN_Init 2 */

}

/**
  * @brief TIM3 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM3_Init(void)
{

  /* USER CODE BEGIN TIM3_Init 0 */

  /* USER CODE END TIM3_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};
  TIM_OC_InitTypeDef sConfigOC = {0};

  /* USER CODE BEGIN TIM3_Init 1 */

  /* USER CODE END TIM3_Init 1 */
  htim3.Instance = TIM3;
  htim3.Init.Prescaler = 71;
  htim3.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim3.Init.Period = 999;
  htim3.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim3.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim3) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim3, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_TIM_PWM_Init(&htim3) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim3, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sConfigOC.OCMode = TIM_OCMODE_PWM1;
  sConfigOC.Pulse = 0;
  sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
  sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
  if (HAL_TIM_PWM_ConfigChannel(&htim3, &sConfigOC, TIM_CHANNEL_1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM3_Init 2 */

  /* USER CODE END TIM3_Init 2 */
  HAL_TIM_MspPostInit(&htim3);

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  /* USER CODE BEGIN MX_GPIO_Init_1 */

  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOD_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_0|GPIO_PIN_1|GPIO_PIN_2, GPIO_PIN_RESET);

  /*Configure GPIO pins : PB0 PB1 PB2 */
  GPIO_InitStruct.Pin = GPIO_PIN_0|GPIO_PIN_1|GPIO_PIN_2;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */
void Motor_Stop(void)
{
    TIM3->CCR1 = 0;                                   /* ENA off first */
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_0, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_1, GPIO_PIN_RESET);
}

void Motor_PWM_50(void)                               /* name kept; duty = DOOR_PWM_DUTY */
{
    TIM3->CCR1 = DOOR_PWM_DUTY;
}

void Motor_Forward(void)
{
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_0, GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_1, GPIO_PIN_RESET);
    Motor_PWM_50();
}

void Motor_Reverse(void)
{
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_0, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_1, GPIO_PIN_SET);
    Motor_PWM_50();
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
