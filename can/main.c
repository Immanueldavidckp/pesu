/*
 * CAN training kit, STM32F103C8 (STM32CubeIDE), 500 kbit/s
 * EVERY experiment of this board in one file.
 *
 * Change EXP below to the experiment you want. Only that part is compiled.
 * Each part is the main.c of its own project; the matching .ioc is beside it
 * (light.ioc, master.ioc, door.ioc, gear.ioc). master.ioc has CAN prescaler 16: set it to 4.
 *
 *   EXP value         experiment                          same code alone in
 *   EXP_LIGHT        Front light node (ID 0x106)         light.c
 *   EXP_MASTER       Master: wiper, lights, locks + UART master.c
 *   EXP_DOOR         Door / lock node (0x103, 0x104)     door.c
 *   EXP_GEAR         Gear node (ID 0x113)                gear.c
 */

#define EXP_LIGHT      1
#define EXP_MASTER     2
#define EXP_DOOR       3
#define EXP_GEAR       4

#ifndef EXP
#define EXP            EXP_LIGHT     /* <-- change this */
#endif

/* ============================================================================
   1) Front light node (ID 0x106)    [light.c]
   ============================================================================ */
#if EXP == EXP_LIGHT

/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : FRONT LIGHT CAN node, board STM32F103C8T6
  ******************************************************************************
  * CAN    : PA11 RX / PA12 TX, 500 kbit/s (same as the F446 master)
  * Command: CAN ID 0x106, 1 data byte: 1 = light ON, anything else = OFF
  * Light  : PB4, active low (RESET = ON, SET = OFF)
  *
  * CubeMX settings this file expects:
  *   SYS Debug = Serial Wire (frees PB4 from JTAG)
  *   CAN: NVIC "CAN RX1 interrupt" enabled
  *   PB4 = GPIO_Output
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

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
CAN_HandleTypeDef hcan;

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_CAN_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
CAN_RxHeaderTypeDef  RxHeader;
uint8_t              RxData[8];

uint8_t frontlight = 0;
void HAL_CAN_RxFifo1MsgPendingCallback(CAN_HandleTypeDef *hcan)
{
    if(HAL_CAN_GetRxMessage(hcan, CAN_RX_FIFO1, &RxHeader, RxData) == HAL_OK)
    {
        if(RxHeader.StdId == 0x106 && RxHeader.DLC == 1){
            frontlight = RxData[0];
            if(frontlight == 1)
            {
                HAL_GPIO_WritePin(GPIOB, GPIO_PIN_4, GPIO_PIN_RESET);
            }
            else { HAL_GPIO_WritePin(GPIOB, GPIO_PIN_4, GPIO_PIN_SET);}
        }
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
  /* USER CODE BEGIN 2 */
  HAL_CAN_Start(&hcan);
  HAL_CAN_ActivateNotification(&hcan, CAN_IT_RX_FIFO1_MSG_PENDING);
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration (8 MHz HSE -> PLL x9 -> 72 MHz, APB1 36 MHz)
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
  * @brief CAN Initialization Function (36 MHz / 4 / 18 tq = 500 kbit/s)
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
  /* Accept every ID into FIFO1 (without an active filter the F103 receives nothing) */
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

  /*Configure GPIO pin Output Level: light OFF at start (active low) */
  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_4, GPIO_PIN_SET);

  /*Configure GPIO pin : PB4 */
  GPIO_InitStruct.Pin = GPIO_PIN_4;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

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

#endif /* EXP_LIGHT */

/* ============================================================================
   2) Master: wiper, lights, locks + UART    [master.c]
   ============================================================================ */
#if EXP == EXP_MASTER

/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : CAN_UART gateway - LabVIEW (UART) + switches -> CAN
  ******************************************************************************
  * Board : STM32F103C8T6 "Blue Pill", 8 MHz HSE -> 72 MHz SYSCLK
  *
  * USART2 : PA2 = TX, PA3 = RX, 9600 8N1
  *          LabVIEW -> board, one line per update: "<steering_float> <buttons_int>\n"
  *          e.g. "12.5 1029\n"   (buttons = 14-bit field, bit i = button i)
  *          board -> LabVIEW, on any switch change:
  *          "<hazard> <parking> <front> <back> <charger>\n"  e.g. "0 1 1 0 0\n"
  * CAN    : PA11 = RX, PA12 = TX, 125 kbit/s (same as the other nodes),
  *          needs a CAN transceiver (TJA1050 / MCP2551 / SN65HVD230).
  * Inputs : active HIGH - switch to 3.3 V, internal pull-down (3.3 V = 1)
  *          PB4 front light, PB5 back light, PB1 hazard,
  *          PB10 parking,    PB0 charger lid (push button)
  *          (mam's code had back/hazard/parking on PC4/PC0/PC3 - those pins
  *           do not exist on the 48-pin STM32F103C8T6, so they moved to PB5/PB1/PB10)
  * LEDs   : PA5 (external LED) and PC13 (on-board LED) toggle on every CAN frame sent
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
#include "can.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define RX_BUFFER_SIZE      64
#define NUM_BUTTONS         14
#define CAN_TX_TIMEOUT_MS   10U   /* max wait for a free TX mailbox   */
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
uint8_t rx_byte;
char rx_buffer[RX_BUFFER_SIZE];          /* filled by the UART interrupt      */
char rx_line[RX_BUFFER_SIZE];            /* complete line handed to main loop */
uint8_t rx_index = 0;

float steering_value = 0.0f;
int raw_button_data = 0;
volatile uint8_t data_ready = 0;

int buttons[NUM_BUTTONS] = {0};
static int prev_buttons[NUM_BUTTONS] = {0};

CAN_TxHeaderTypeDef TxHeader;
uint8_t TxData[1];
uint32_t TxMailbox;
uint8_t counter;

uint8_t prev_steering_cmd = 0;

uint8_t pin_front_light = 0;
uint8_t pin_back_light  = 0;
uint8_t pin_hazard      = 0;
uint8_t pin_parking     = 0;
uint8_t pin_charger_lid = 0;

uint8_t prev_pin_front_light = 0;
uint8_t prev_pin_back_light  = 0;
uint8_t prev_pin_hazard      = 0;
uint8_t prev_pin_parking     = 0;
uint8_t prev_pin_charger_lid = 0;

uint8_t wiper_front_motor_cmd = 0;
uint8_t wiper_back_motor_cmd = 0;
uint8_t door_front_motor_cmd = 0; // 0=Idle, 1=Open Target, 2=Close Target
uint8_t door_back_motor_cmd = 0;
uint8_t charger_lid_motor_cmd = 0;
uint8_t steering_cmd = 0;
uint8_t forward_gear_cmd = 0;
uint8_t front_bonet_cmd = 0;
uint8_t back_bonet_cmd = 0;
uint8_t AC_cmd = 0;
uint8_t front_door_cmd = 0;
uint8_t back_door_cmd = 0;
uint8_t right_indicator_active = 0;
uint8_t left_indicator_active = 0;
uint8_t rear_gear_cmd = 0;

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */
void Read_Physical_Inputs(void);
void Check_And_Send_GPIO_Status(void);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
void Unpack_Buttons(uint32_t data) {
    for (int i = 0; i < NUM_BUTTONS; i++) {
        buttons[i] = (data & (1UL << i)) ? 1 : 0;
    }
}

void CAN_Send(uint16_t id, uint8_t value)
{
    TxHeader.StdId = id & 0x7FF;
    TxHeader.ExtId = 0;
    TxHeader.IDE   = CAN_ID_STD;
    TxHeader.RTR   = CAN_RTR_DATA;
    TxHeader.DLC   = 1;
    TxHeader.TransmitGlobalTime = DISABLE;
    TxData[0] = value;

    /* wait (bounded) for a free mailbox; with no other node ACKing,
       the 3 mailboxes stay full and we give up after the timeout */
    uint32_t start = HAL_GetTick();
    while (HAL_CAN_GetTxMailboxesFreeLevel(&hcan) == 0)
    {
        if ((HAL_GetTick() - start) > CAN_TX_TIMEOUT_MS) return;
    }

    if (HAL_CAN_AddTxMessage(&hcan, &TxHeader, TxData, &TxMailbox) == HAL_OK)
    {
        HAL_GPIO_TogglePin(LED_TX_GPIO_Port, LED_TX_Pin);       /* PA5  */
        HAL_GPIO_TogglePin(LED_BOARD_GPIO_Port, LED_BOARD_Pin); /* PC13 */
        counter++;
    }
}

//2nd program read data
void Read_Physical_Inputs(void)
{
    // 1. Debounce counters for each physical input pin
    static uint16_t front_light_debounce = 0;
    static uint16_t back_light_debounce  = 0;
    static uint16_t hazard_debounce      = 0;
    static uint16_t parking_debounce     = 0;
    static uint16_t charger_debounce     = 0;

    // Threshold: How many consecutive matching loops needed to accept a change
    // You can adjust this value (higher = more noise filtering, but slightly more latency)
    const uint16_t DEBOUNCE_THRESHOLD = 50;

    // 2. Read current raw states from hardware registers
    uint8_t raw_front   = (HAL_GPIO_ReadPin(SW_FRONT_LIGHT_GPIO_Port, SW_FRONT_LIGHT_Pin) == GPIO_PIN_SET); // PB4
    uint8_t raw_back    = (HAL_GPIO_ReadPin(SW_BACK_LIGHT_GPIO_Port,  SW_BACK_LIGHT_Pin)  == GPIO_PIN_SET); // PB5  (was PC4)
    uint8_t raw_hazard  = (HAL_GPIO_ReadPin(SW_HAZARD_GPIO_Port,      SW_HAZARD_Pin)      == GPIO_PIN_SET); // PB1  (was PC0)
    uint8_t raw_parking = (HAL_GPIO_ReadPin(SW_PARKING_GPIO_Port,     SW_PARKING_Pin)     == GPIO_PIN_SET); // PB10 (was PC3)
    uint8_t raw_charger = (HAL_GPIO_ReadPin(SW_CHARGER_LID_GPIO_Port, SW_CHARGER_LID_Pin) == GPIO_PIN_SET); // PB0

    // 3. Process Front Light Debouncing
    if (raw_front != pin_front_light) {
        front_light_debounce++;
        if (front_light_debounce >= DEBOUNCE_THRESHOLD) {
            pin_front_light = raw_front;
            front_light_debounce = 0;
        }
    } else {
        front_light_debounce = 0;
    }

    // 4. Process Back Light Debouncing
    if (raw_back != pin_back_light) {
        back_light_debounce++;
        if (back_light_debounce >= DEBOUNCE_THRESHOLD) {
            pin_back_light = raw_back;
            back_light_debounce = 0;
        }
    } else {
        back_light_debounce = 0;
    }

    // 5. Process Hazard Debouncing
    if (raw_hazard != pin_hazard) {
        hazard_debounce++;
        if (hazard_debounce >= DEBOUNCE_THRESHOLD) {
            pin_hazard = raw_hazard;
            hazard_debounce = 0;
        }
    } else {
        hazard_debounce = 0;
    }

    // 6. Process Parking Debouncing
    if (raw_parking != pin_parking) {
        parking_debounce++;
        if (parking_debounce >= DEBOUNCE_THRESHOLD) {
            pin_parking = raw_parking;
            parking_debounce = 0;
        }
    } else {
        parking_debounce = 0;
    }

    // 7. Process Charger Lid Debouncing
    if (raw_charger != pin_charger_lid) {
        charger_debounce++;
        if (charger_debounce >= DEBOUNCE_THRESHOLD) {
            pin_charger_lid = raw_charger;
            charger_debounce = 0;
        }
    } else {
        charger_debounce = 0;
    }
}

/* Reports the switch states to LabVIEW over UART whenever one changes.
   NOTE: it keeps its OWN "last sent" copies. The main loop already copies
   pin_* into prev_pin_* right after sending CAN, so comparing against
   prev_pin_* here (as in the original) would never see a change and LabVIEW
   would never get a line. */
void Check_And_Send_GPIO_Status(void)
{
    static uint8_t sent_front_light = 0;
    static uint8_t sent_back_light  = 0;
    static uint8_t sent_hazard      = 0;
    static uint8_t sent_parking     = 0;
    static uint8_t sent_charger_lid = 0;

    // 1. Check if any pin has changed
    if (pin_front_light != sent_front_light ||
        pin_back_light  != sent_back_light  ||
        pin_hazard      != sent_hazard      ||
        pin_parking     != sent_parking     ||
        pin_charger_lid != sent_charger_lid)
    {
        char tx_buffer[64];

        // 2. Format the string (Space separated, ending with Newline for LabVIEW)
        int len = sprintf(tx_buffer, "%d %d %d %d %d\n",
                          pin_hazard,
                          pin_parking,
                          pin_front_light,
                          pin_back_light,
                          pin_charger_lid);

        // 3. Transmit via UART
        HAL_UART_Transmit(&huart2, (uint8_t*)tx_buffer, len, 100);

        // 4. Remember what was sent
        sent_front_light = pin_front_light;
        sent_back_light  = pin_back_light;
        sent_hazard      = pin_hazard;
        sent_parking     = pin_parking;
        sent_charger_lid = pin_charger_lid;
    }
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart) {
    if (huart->Instance == USART2) {
        if (rx_byte == '\n' || rx_byte == '\r') {
            if (rx_index > 0 && !data_ready) {
                /* hand a copy to the main loop so new bytes can't overwrite
                   the line while it is being parsed */
                rx_buffer[rx_index] = '\0';
                memcpy(rx_line, rx_buffer, rx_index + 1);
                data_ready = 1;
            }
            rx_index = 0;
        }
        else {
            if (rx_index < RX_BUFFER_SIZE - 1) {
                if (rx_byte >= 32 && rx_byte <= 126) {
                    rx_buffer[rx_index++] = rx_byte;
                }
            }
        }
        HAL_UART_Receive_IT(&huart2, &rx_byte, 1);
    }
}

/* On an overrun/noise/framing error HAL aborts the reception - restart it,
   otherwise the board stops listening to LabVIEW for good. */
void HAL_UART_ErrorCallback(UART_HandleTypeDef *huart) {
    if (huart->Instance == USART2) {
        __HAL_UART_CLEAR_PEFLAG(huart);   /* clears PE/FE/NE/ORE on F1 */
        rx_index = 0;
        HAL_UART_Receive_IT(&huart2, &rx_byte, 1);
    }
}

/* Parses "<float> <int>" - same result as sscanf("%f %d") == 2, without
   needing the "-u _scanf_float" linker flag that newlib-nano requires. */
static int Parse_Line(const char *line, float *steer, int *btns)
{
    char *end1, *end2;
    float f = strtof(line, &end1);
    if (end1 == line) return 0;
    long b = strtol(end1, &end2, 10);
    if (end2 == end1) return 0;
    *steer = f;
    *btns  = (int)b;
    return 1;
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
  MX_USART2_UART_Init();
  /* USER CODE BEGIN 2 */
  if (HAL_CAN_Start(&hcan) != HAL_OK)
  {
    Error_Handler();
  }
  HAL_UART_Receive_IT(&huart2, &rx_byte, 1);
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
      /* --- 1. EVENT-DRIVEN LABVIEW UART DATA --- */
      if (data_ready)
      {
          if (Parse_Line(rx_line, &steering_value, &raw_button_data))
          {
              Unpack_Buttons((uint32_t)raw_button_data);

              for (int i = 0; i < NUM_BUTTONS; i++)
              {
                  if (i == 7) continue; // Horn is momentary, handled below

                  // Detect Rising Edge (Button pressed)
                  if (buttons[i] == 1 && prev_buttons[i] == 0)
                  {
                      switch(i)
                      {
                          case 0:
                              front_bonet_cmd ^= 1;
                              CAN_Send(0x115, front_bonet_cmd);
                              break;

                          case 1:
                              front_door_cmd ^= 1;
                              CAN_Send(0x118, front_door_cmd);
                              break;
                          /* ---- SMART ACTUATOR DOOR MOTORS ---- */
                          case 2: // Front Door Motor Toggle
                              if (door_front_motor_cmd == 1) door_front_motor_cmd = 2; // Was open, send close command
                              else door_front_motor_cmd = 1;                           // Was closed/idle, send open command
                              CAN_Send(0x103, door_front_motor_cmd); // Send EXACTLY ONCE
                              break;
                          case 3: // Back Door Motor Toggle
                              if (door_back_motor_cmd == 1) door_back_motor_cmd = 2;
                              else door_back_motor_cmd = 1;
                              CAN_Send(0x104, door_back_motor_cmd); // Send EXACTLY ONCE
                              break;
                          /* ------------------------------------ */
                          case 4:
                              back_door_cmd ^= 1;
                              CAN_Send(0x119, back_door_cmd);
                              break;
                          case 5:
                              back_bonet_cmd ^= 1;
                              CAN_Send(0x116, back_bonet_cmd);
                              break;
                          case 6:
                              left_indicator_active ^= 1;
                              CAN_Send(0x108, left_indicator_active);
                              CAN_Send(0x111, left_indicator_active);
                              break;
                          case 8:
                              AC_cmd ^= 1;
                              CAN_Send(0x117, AC_cmd);
                              break;
                          case 9:
                              right_indicator_active ^= 1;
                              CAN_Send(0x109, right_indicator_active);
                              CAN_Send(0x110, right_indicator_active);
                              break;
                          case 10:
                              wiper_front_motor_cmd ^= 1;
                              CAN_Send(0x101, wiper_front_motor_cmd);
                              break;
                          case 11:
                              wiper_back_motor_cmd ^= 1;
                              CAN_Send(0x102, wiper_back_motor_cmd);
                              break;
                          case 12: // Forward Gear Toggle
                              forward_gear_cmd ^= 1;
                              if(forward_gear_cmd) rear_gear_cmd = 0;
                              CAN_Send(0x113, forward_gear_cmd);
                              CAN_Send(0x120, rear_gear_cmd);
                              break;
                          case 13: // Rear Gear Toggle
                              rear_gear_cmd ^= 1;
                              if(rear_gear_cmd) forward_gear_cmd = 0;
                              CAN_Send(0x120, rear_gear_cmd);
                              CAN_Send(0x113, forward_gear_cmd);
                              break;
                      }
                  }
              }

              // EVENT: Horn Button
              if (buttons[7] != prev_buttons[7]) {
                  CAN_Send(0x112, (uint8_t)buttons[7]);
              }

              // EVENT: Steering Data Change
              // (int) first: a negative float cast straight to uint8_t is undefined
              // in C; this way -10 becomes 246 (read it as int8_t on the receiver).
              steering_cmd = (uint8_t)(int)steering_value;
              if (steering_cmd != prev_steering_cmd) {
                  CAN_Send(0x114, steering_cmd);
                  prev_steering_cmd = steering_cmd;
              }

              for (int i = 0; i < NUM_BUTTONS; i++) {
                  prev_buttons[i] = buttons[i];
              }
          }
          data_ready = 0;
      }

      /* --- 2. EVENT-DRIVEN PHYSICAL HARDWARE PINS --- */
      Read_Physical_Inputs();

      if (pin_front_light != prev_pin_front_light) {
          CAN_Send(0x106, pin_front_light);
          prev_pin_front_light = pin_front_light;
      }
      if (pin_back_light != prev_pin_back_light) {
          CAN_Send(0x107, pin_back_light);
          prev_pin_back_light = pin_back_light;
      }
      if (pin_hazard != prev_pin_hazard) {
          CAN_Send(0x108, pin_hazard);
          CAN_Send(0x109, pin_hazard);
          CAN_Send(0x110, pin_hazard);
          CAN_Send(0x111, pin_hazard);
          prev_pin_hazard = pin_hazard;
      }
      if (pin_parking != prev_pin_parking) {
          CAN_Send(0x11B, pin_parking);
          prev_pin_parking = pin_parking;
      }
      if (pin_charger_lid == 1 && prev_pin_charger_lid == 0) {
          if (charger_lid_motor_cmd == 1) charger_lid_motor_cmd = 2;
          else charger_lid_motor_cmd = 1;

          CAN_Send(0x105, charger_lid_motor_cmd); // Sends 1 or 2, keeping state synced!
      }
      prev_pin_charger_lid = pin_charger_lid;

      Check_And_Send_GPIO_Status();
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

#endif /* EXP_MASTER */

/* ============================================================================
   3) Door / lock node (0x103, 0x104)    [door.c]
   ============================================================================ */
#if EXP == EXP_DOOR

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

#endif /* EXP_DOOR */

/* ============================================================================
   4) Gear node (ID 0x113)    [gear.c]
   ============================================================================ */
#if EXP == EXP_GEAR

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
#include "can.h"
#include "gpio.h"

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

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
/* USER CODE BEGIN 0 */
CAN_RxHeaderTypeDef RxHeader;
uint8_t RxData[8];

volatile uint8_t rx_forward_gear_cmd = 0;

void HAL_CAN_RxFifo1MsgPendingCallback(CAN_HandleTypeDef *hcan)
{
    if (HAL_CAN_GetRxMessage(hcan, CAN_RX_FIFO1, &RxHeader, RxData) == HAL_OK)
    {
        if (RxHeader.StdId == 0x113 && RxHeader.DLC == 1)
        {
            rx_forward_gear_cmd = RxData[0]; // Fixed: Assigned received byte to command variable
        }
    }
}
/* USER CODE END 0 */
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
  /* USER CODE BEGIN 2 */
    CAN_FilterTypeDef canfilterconfig;

    canfilterconfig.FilterActivation = CAN_FILTER_ENABLE;
    canfilterconfig.FilterBank = 0;
    canfilterconfig.FilterFIFOAssignment = CAN_FILTER_FIFO1; // Must match FIFO1 callback
    canfilterconfig.FilterIdHigh = 0x0000;
    canfilterconfig.FilterIdLow = 0x0000;
    canfilterconfig.FilterMaskIdHigh = 0x0000; // 0x0000 accepts all CAN IDs
    canfilterconfig.FilterMaskIdLow = 0x0000;
    canfilterconfig.FilterMode = CAN_FILTERMODE_IDMASK;
    canfilterconfig.FilterScale = CAN_FILTERSCALE_32BIT;
    canfilterconfig.SlaveStartFilterBank = 14;

    HAL_CAN_ConfigFilter(&hcan, &canfilterconfig);
    HAL_CAN_Start(&hcan);
    HAL_CAN_ActivateNotification(&hcan, CAN_IT_RX_FIFO1_MSG_PENDING);


    /* USER CODE END 2 */

    /* Infinite loop */
    /* USER CODE BEGIN WHILE */
    while (1)
    {
      /* USER CODE END WHILE */

      /* USER CODE BEGIN 3 */
      static uint8_t current_cached_state = 0xFF;

      if (rx_forward_gear_cmd != current_cached_state)
      {
          current_cached_state = rx_forward_gear_cmd;

          if (current_cached_state == 1)
          {
              // Forward gear is ON (Active-LOW Relay ON = LOW, LED/Indicator = HIGH)
              HAL_GPIO_WritePin(GPIOB, GPIO_PIN_4, GPIO_PIN_RESET);
              HAL_GPIO_WritePin(GPIOB, GPIO_PIN_2, GPIO_PIN_SET);
          }
          else
          {
              // Forward gear is OFF (Active-LOW Relay Idle = HIGH)
              HAL_GPIO_WritePin(GPIOB, GPIO_PIN_4, GPIO_PIN_SET);
              HAL_GPIO_WritePin(GPIOB, GPIO_PIN_2, GPIO_PIN_RESET);
          }
      }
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

#endif /* EXP_GEAR */
