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
