/*
 * Motor training kit, STM32F405RG, BLDC (STM32CubeIDE), all with the same .ioc (speed.ioc)
 * EVERY experiment of this board in one file.
 *
 * Change EXP below to the experiment you want. Only that part is compiled.
 * speed = full main.c. dir, hall, svpwm = the USER CODE parts that go into that main.c.
 *
 *   EXP value         experiment                          same code alone in
 *   EXP_SPEED        Six-step speed control with Halls   speed.c
 *   EXP_DIR          Direction change (six-step)         dir.c
 *   EXP_HALL         Find direction from Hall order      hall.c
 *   EXP_SVPWM        Open-loop V/f with SVPWM            svpwm.c
 */

#define EXP_SPEED      1
#define EXP_DIR        2
#define EXP_HALL       3
#define EXP_SVPWM      4

#ifndef EXP
#define EXP            EXP_SPEED     /* <-- change this */
#endif

/* ============================================================================
   1) Six-step speed control with Halls    [speed.c]
   ============================================================================ */
#if EXP == EXP_SPEED

/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Six-step BLDC with Hall sensors, open-loop speed profile.
  *
  *  Profile at power-up, 5 s per speed, up and down forever:
  *  500 -> 1000 -> 1500 -> 2000 -> 1500 -> 1000 -> 500 -> 1000 -> ...
  *  Stop it with stop_motor = 1.
  *
  *  Open loop: the duty comes from target_rpm (DUTY_MIN..DUTY_MAX), there is
  *  no feedback, so the real speed is current_rpm, not target_rpm.
  *
  *  Live Expressions (STM32CubeIDE debugger):
  *    target_rpm     commanded speed of the current step
  *    current_rpm    measured from the Hall sensors
  *    duty           PWM compare value (period 2000)
  *    profile_step   0..5 = which entry of profile_rpm[] is running
  *    motor_running  1 = FETs switching
  *    motor_fault    1 = stopped because the Halls did not change for 1 s
  *    stop_motor     WRITE 1 to stop (all FETs off, EN_GATE low)
  *    start_profile  WRITE 1 to start the loop again from 500 rpm
  *    hall_code      H1<<2 | H2<<1 | H3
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
#include "tim.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdlib.h>
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define H1_PIN   GPIO_PIN_4
#define H1_PORT  GPIOB
#define H2_PIN   GPIO_PIN_5
#define H2_PORT  GPIOB
#define H3_PIN   GPIO_PIN_9
#define H3_PORT  GPIOC

#define RPM_MIN   -2000  //-1000//
#define RPM_MAX   2000 // 1000 //

/* Duty mapped directly from target_rpm magnitude - NO feedback correction */
#define DUTY_MIN    250
#define DUTY_MAX   900

/* Speed profile */
#define STEP_TIME_MS       5000U   /* each speed runs 5 s                   */
#define PROFILE_STEPS      (sizeof(profile_rpm) / sizeof(profile_rpm[0]))

/* Speed measurement and protection */
#define MOTOR_POLE_PAIRS   4U      /* 8 magnets                             */
#define RPM_WINDOW_MS      250U    /* current_rpm updated 4 times a second  */
#define STALL_TIMEOUT_MS   1000U   /* running but no Hall change -> stop    */
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
/* Up 500 -> 2000, then down 2000 -> 500, STEP_TIME_MS each. After the last
 * entry (1000) it goes back to the first (500), so the pattern repeats:
 * 500 1000 1500 2000 1500 1000 | 500 1000 1500 2000 1500 1000 | ...
 * Use negative values for the other direction. */
static const int16_t profile_rpm[] = { 500, 1000, 1500, 2000, 1500, 1000 };

volatile int16_t  target_rpm;
volatile uint16_t current_rpm;
volatile uint16_t duty;
volatile int8_t   dir;
volatile uint8_t  profile_step;
volatile uint8_t  motor_running;
volatile uint8_t  motor_fault;
volatile uint8_t  start_profile;
volatile uint8_t  stop_motor;
volatile uint8_t  hall_code;

const uint8_t comm_table[8]     = { 0xFF, 5, 3, 4, 1, 0, 2, 0xFF };
const uint8_t comm_table_rev[8] = { 0xFF, 2, 0, 1, 4, 3, 5, 0xFF };

uint8_t last_hall = 0;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */
void Motor_Commutate(uint8_t step, uint16_t duty);
uint8_t Motor_ReadHall(void);
uint16_t Duty_FromRPM(int16_t rpm);
static void Motor_SetSpeed(int16_t rpm);
static void Motor_Start(void);
static void Motor_Stop(void);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* Open-loop: duty scales with commanded RPM, NOT measured RPM */
uint16_t Duty_FromRPM(int16_t rpm)
{
    uint16_t abs_rpm = (uint16_t)abs(rpm);
    uint16_t duty = (uint16_t)(DUTY_MIN + (uint32_t)(DUTY_MAX - DUTY_MIN) * abs_rpm / RPM_MAX);
    if (duty > DUTY_MAX) duty = DUTY_MAX;
    if (duty < DUTY_MIN) duty = DUTY_MIN;
    return duty;
}

uint8_t Motor_ReadHall(void)
{
    return (uint8_t)((HAL_GPIO_ReadPin(H1_PORT,H1_PIN)<<2) |
                     (HAL_GPIO_ReadPin(H2_PORT,H2_PIN)<<1) |
                      HAL_GPIO_ReadPin(H3_PORT,H3_PIN));
}

void Motor_Commutate(uint8_t step, uint16_t duty)
{
    HAL_TIM_PWM_Stop   (&htim1, TIM_CHANNEL_1);
    HAL_TIM_PWM_Stop   (&htim1, TIM_CHANNEL_2);
    HAL_TIM_PWM_Stop   (&htim1, TIM_CHANNEL_3);
    HAL_TIMEx_PWMN_Stop(&htim1, TIM_CHANNEL_1);
    HAL_TIMEx_PWMN_Stop(&htim1, TIM_CHANNEL_2);
    HAL_TIMEx_PWMN_Stop(&htim1, TIM_CHANNEL_3);

    /* A low side started alone (CHxN) follows its own channel's compare
     * value. All three get the duty, so the low side is never stuck at the
     * reset value 0 (= no current, motor cannot start). */
    __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_1, duty);
    __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_2, duty);
    __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_3, duty);

    switch (step)
    {
        case 0: HAL_TIM_PWM_Start(&htim1,TIM_CHANNEL_1); HAL_TIMEx_PWMN_Start(&htim1,TIM_CHANNEL_2); break;
        case 1: HAL_TIM_PWM_Start(&htim1,TIM_CHANNEL_1); HAL_TIMEx_PWMN_Start(&htim1,TIM_CHANNEL_3); break;
        case 2: HAL_TIM_PWM_Start(&htim1,TIM_CHANNEL_2); HAL_TIMEx_PWMN_Start(&htim1,TIM_CHANNEL_3); break;
        case 3: HAL_TIM_PWM_Start(&htim1,TIM_CHANNEL_2); HAL_TIMEx_PWMN_Start(&htim1,TIM_CHANNEL_1); break;
        case 4: HAL_TIM_PWM_Start(&htim1,TIM_CHANNEL_3); HAL_TIMEx_PWMN_Start(&htim1,TIM_CHANNEL_1); break;
        case 5: HAL_TIM_PWM_Start(&htim1,TIM_CHANNEL_3); HAL_TIMEx_PWMN_Start(&htim1,TIM_CHANNEL_2); break;
        default: break;
    }
}

/* target_rpm -> duty and direction */
static void Motor_SetSpeed(int16_t rpm)
{
    if (rpm > RPM_MAX) rpm = RPM_MAX;
    if (rpm < RPM_MIN) rpm = RPM_MIN;
    target_rpm = rpm;
    duty = Duty_FromRPM(rpm);
    dir = (rpm >= 0) ? -1 : 1;
}

/* Enable the gate driver and energise the step for the rotor's present
 * position, so the motor starts from standstill without a push. */
static void Motor_Start(void)
{
    uint8_t hall;
    uint8_t step;

    HAL_GPIO_WritePin(EN_GATE_GPIO_Port, EN_GATE_Pin, GPIO_PIN_SET);
    HAL_Delay(100);

    motor_running = 1;
    hall = Motor_ReadHall();
    last_hall = hall;
    if (hall != 0 && hall != 7)
    {
        step = (dir > 0) ? comm_table[hall] : comm_table_rev[hall];
        if (step != 0xFF)
            Motor_Commutate(step, duty);
    }
}

/* All six FETs off, gate driver off: the motor coasts to a stop */
static void Motor_Stop(void)
{
    HAL_TIM_PWM_Stop   (&htim1, TIM_CHANNEL_1);
    HAL_TIM_PWM_Stop   (&htim1, TIM_CHANNEL_2);
    HAL_TIM_PWM_Stop   (&htim1, TIM_CHANNEL_3);
    HAL_TIMEx_PWMN_Stop(&htim1, TIM_CHANNEL_1);
    HAL_TIMEx_PWMN_Stop(&htim1, TIM_CHANNEL_2);
    HAL_TIMEx_PWMN_Stop(&htim1, TIM_CHANNEL_3);
    HAL_GPIO_WritePin(EN_GATE_GPIO_Port, EN_GATE_Pin, GPIO_PIN_RESET);
    motor_running = 0;
}
/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */
  uint32_t step_start = 0;     /* when the current profile step began   */
  uint32_t last_edge  = 0;     /* time of the last Hall change          */
  uint32_t win_start  = 0;     /* rpm measurement window                */
  uint32_t win_edges  = 0;
  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */
  HAL_Delay(500);
  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_TIM1_Init();
  /* USER CODE BEGIN 2 */
  /* Debugger pause / breakpoint: TIM1 outputs off (as if braked), so the
   * motor is never left with one FET pair switched on while halted */
  __HAL_DBGMCU_FREEZE_TIM1();

  HAL_TIM_Base_Start(&htim1);
  last_hall = Motor_ReadHall();
  start_profile = 1;           /* run the profile once at power-up */
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    uint32_t now = HAL_GetTick();
    uint8_t  hall;

    /* (Re)start the profile. Also used from the debugger: start_profile = 1 */
    if (start_profile)
    {
        start_profile = 0;
        if (motor_running)
            Motor_Stop();          /* restart while running: switch off first */
        motor_fault   = 0;
        profile_step  = 0;
        Motor_SetSpeed(profile_rpm[0]);
        Motor_Start();
        now        = HAL_GetTick();
        step_start = now;
        last_edge  = now;
    }

    /* Stop from the debugger: stop_motor = 1 */
    if (stop_motor)
    {
        stop_motor = 0;
        Motor_Stop();
        target_rpm = 0;
        duty = 0;
    }

    /* Next speed every STEP_TIME_MS; after the last entry back to the first */
    if (motor_running && (now - step_start >= STEP_TIME_MS))
    {
        step_start = now;
        profile_step++;
        if (profile_step >= PROFILE_STEPS)
            profile_step = 0;
        Motor_SetSpeed(profile_rpm[profile_step]);
    }

    hall = Motor_ReadHall();
    hall_code = hall;

    /* Only commutate on a genuine, valid Hall transition */
    if (hall != last_hall && hall != 0 && hall != 7)
    {
        if (motor_running)
        {
            uint8_t step = (dir > 0) ? comm_table[hall] : comm_table_rev[hall];
            if (step != 0xFF)
                Motor_Commutate(step, duty);
        }
        last_hall = hall;
        last_edge = now;
        win_edges++;
    }

    /* Safety: switching but the rotor is not turning */
    if (motor_running && (now - last_edge >= STALL_TIMEOUT_MS))
    {
        Motor_Stop();
        motor_fault = 1;
    }

    /* Measured speed: Hall changes counted over RPM_WINDOW_MS.
     * 6 changes per electrical turn, MOTOR_POLE_PAIRS electrical turns per
     * mechanical turn. */
    if (now - win_start >= RPM_WINDOW_MS)
    {
        current_rpm = (uint16_t)((win_edges * 60000U) /
                                 (6U * MOTOR_POLE_PAIRS * (now - win_start)));
        win_edges = 0;
        win_start = now;
    }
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
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 4;
  RCC_OscInitStruct.PLL.PLLN = 80;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 4;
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
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV2;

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

#ifdef  USE_FULL_ASSERT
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

#endif /* EXP_SPEED */

/* ============================================================================
   2) Direction change (six-step)    [dir.c]
   ============================================================================ */
#if EXP == EXP_DIR

/* AUTHOR: IMMANUEL DAVID
REF: GTE-FD-01
PROJECT: BLDC MOTOR DIRECTION — STM32F405RGT6 (LAB 12)
Same program as Experiment 10; only the sign of profile_rpm[] changes. Direction-related parts shown. */
#define RPM_MIN -2000 //-1000//
#define RPM_MAX 2000  // 1000 //
/* Experiment 12: negative speeds = reverse direction (Experiment 10 uses the positive values) */
static const int16_t profile_rpm[] = {-500, -1000, -1500, -2000, -1500, -1000};
const uint8_t comm_table[8] = {0xFF, 5, 3, 4, 1, 0, 2, 0xFF};
const uint8_t comm_table_rev[8] = {0xFF, 2, 0, 1, 4, 3, 5, 0xFF};

/* target_rpm -> duty and direction */
static void Motor_SetSpeed(int16_t rpm)
{
    if (rpm > RPM_MAX)
        rpm = RPM_MAX;
    if (rpm < RPM_MIN)
        rpm = RPM_MIN;
    target_rpm = rpm;
    duty = Duty_FromRPM(rpm);
    dir = (rpm >= 0) ? -1 : 1;
}

/* Enable the gate driver and energise the step for the rotor's present
* position, so the motor starts from standstill without a push. */
static void Motor_Start(void)
{
    uint8_t hall;
    uint8_t step;
    HAL_GPIO_WritePin(EN_GATE_GPIO_Port, EN_GATE_Pin, GPIO_PIN_SET);
    HAL_Delay(100);
    motor_running = 1;
    hall = Motor_ReadHall();
    last_hall = hall;
    if (hall != 0 && hall != 7)
    {
        step = (dir > 0) ? comm_table[hall] : comm_table_rev[hall];
        if (step != 0xFF)
            Motor_Commutate(step, duty);
    }
}

/* All six FETs off, gate driver off: the motor coasts to a stop */
static void Motor_Stop(void)
{
    HAL_TIM_PWM_Stop(&htim1, TIM_CHANNEL_1);
    HAL_TIM_PWM_Stop(&htim1, TIM_CHANNEL_2);
    HAL_TIM_PWM_Stop(&htim1, TIM_CHANNEL_3);
    HAL_TIMEx_PWMN_Stop(&htim1, TIM_CHANNEL_1);
    HAL_TIMEx_PWMN_Stop(&htim1, TIM_CHANNEL_2);
    HAL_TIMEx_PWMN_Stop(&htim1, TIM_CHANNEL_3);
    HAL_GPIO_WritePin(EN_GATE_GPIO_Port, EN_GATE_Pin, GPIO_PIN_RESET);
    motor_running = 0;
}

/* main loop — commutation on every valid Hall change */
/* Only commutate on a genuine, valid Hall transition */
if (hall != last_hall && hall != 0 && hall != 7)
{
    if (motor_running)
    {
        uint8_t step = (dir > 0) ? comm_table[hall] : comm_table_rev[hall];
        if (step != 0xFF)
            Motor_Commutate(step, duty);
    }
    last_hall = hall;
    last_edge = now;
    win_edges++;
}
/* Duty_FromRPM(), Motor_ReadHall(), Motor_Commutate(), the profile, stall check and speed measurement are identical to Experiment 10 */
/* End of File */

#endif /* EXP_DIR */

/* ============================================================================
   3) Find direction from Hall order    [hall.c]
   ============================================================================ */
#if EXP == EXP_HALL

/* Find the direction of rotation from the order of the Hall codes.
   USER CODE parts for the motor_speed_auto .ioc (Halls on PB4, PB5, PC9). Compile-checked, not run on the kit. */
/* USER CODE BEGIN PV */
volatile uint8_t hall_code = 0;      /* H1 H2 H3 = PB4 PB5 PC9 */
volatile int8_t  direction = 0;      /* +1 = forward, -1 = reverse, 0 = not known yet */
volatile uint32_t steps_fwd = 0, steps_rev = 0;
/* Order of the codes for one direction. Read the real order of YOUR motor once
   (turn the shaft slowly, note hall_code) and write it here. */
static const uint8_t hall_order[6] = { 1, 3, 2, 6, 4, 5 };
/* USER CODE END PV */

/* USER CODE BEGIN 0 */
static uint8_t Hall_Read(void)
{
  uint8_t h1 = (uint8_t)HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_4);
  uint8_t h2 = (uint8_t)HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_5);
  uint8_t h3 = (uint8_t)HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_9);
  return (uint8_t)((h1 << 2) | (h2 << 1) | h3);      /* 4*H1 + 2*H2 + H3 */
}

static int8_t Hall_Index(uint8_t code)                /* position of a code in the table */
{
  int8_t i;
  for (i = 0; i < 6; i++) { if (hall_order[i] == code) { return i; } }
  return -1;                                          /* 0 or 7 = sensor fault */
}
/* USER CODE END 0 */

  /* USER CODE BEGIN 2 */
  uint8_t prev = Hall_Read();
  /* USER CODE END 2 */

  while (1)
  {
    /* USER CODE BEGIN 3 */
    hall_code = Hall_Read();
    if (hall_code != prev)
    {
      int8_t a = Hall_Index(prev), b = Hall_Index(hall_code);
      if ((a >= 0) && (b >= 0))
      {
        if (b == (a + 1) % 6)      { direction = +1; steps_fwd++; }   /* next code in the table  */
        else if (a == (b + 1) % 6) { direction = -1; steps_rev++; }   /* previous code           */
      }
      prev = hall_code;
    }
    HAL_Delay(1);
  }
  /* USER CODE END 3 */

#endif /* EXP_HALL */

/* ============================================================================
   4) Open-loop V/f with SVPWM    [svpwm.c]
   ============================================================================ */
#if EXP == EXP_SVPWM

/* OPEN-LOOP V/f SPEED CONTROL WITH SVPWM
 * JAN-KAI Motor Training Kit, STM32F405RGT6, same .ioc as the six-step speed experiment:
 *   TIM1 CH1/CH1N = PA8/PA7 (U), CH2/CH2N = PA9/PB0 (V), CH3/CH3N = PA10/PB1 (W)
 *   centre-aligned mode 1, PSC 0, ARR 2000 -> 20 kHz, dead time 40 (500 ns), RCR 1
 *   EN_GATE = PB12, Hall H1/H2/H3 = PB4/PB5/PC9 (only used to measure the speed)
 *
 * Open loop: the Halls do NOT decide the switching. The code makes a rotating
 * voltage vector; its frequency sets the speed and its size follows V/f = constant.
 *
 * Live Expressions:
 *   target_rpm   WRITE: +500..+2000 forward, negative = reverse, 0 = stop
 *   ramp_rpm     speed commanded right now (follows target_rpm slowly)
 *   freq_hz      electrical frequency = rpm x pole pairs / 60
 *   mod_index    voltage command 0..1 from the V/f line
 *   sector       SVPWM sector 1..6
 *   current_rpm  speed measured from the Hall sensors
 */

/* USER CODE BEGIN Includes */
#include <math.h>
/* USER CODE END Includes */

/* USER CODE BEGIN PD */
#define PWM_PERIOD       2000          /* TIM1 ARR */
#define PWM_FREQ_HZ      20000.0f      /* 80 MHz / (2 x 2000) */
#define POLE_PAIRS       4
#define RPM_MAX          2000
#define RPM_RATED        2000.0f       /* speed where the voltage reaches M_MAX */
#define M_BOOST          0.12f         /* voltage at 0 Hz: overcomes winding resistance */
#define M_MAX            0.50f         /* voltage limit; 1.0 = full SVPWM range */
#define RAMP_RPM_PER_S   300.0f        /* slow ramp, or an open-loop motor falls out of step */
#define TWO_PI           6.2831853f
#define PI_BY_3          1.0471976f    /* 60 degrees */
#define RPM_WINDOW_MS    250U
/* USER CODE END PD */

/* USER CODE BEGIN PV */
volatile int16_t  target_rpm  = 500;   /* starts at 500 rpm forward */
volatile float    ramp_rpm    = 0.0f;
volatile float    freq_hz     = 0.0f;
volatile float    mod_index   = 0.0f;
volatile float    theta       = 0.0f;  /* electrical angle, 0..2 pi */
volatile uint8_t  sector      = 1;
volatile uint16_t ccr_u, ccr_v, ccr_w;
volatile int16_t  current_rpm = 0;
volatile uint8_t  hall_code   = 0;
volatile uint8_t  motor_running = 0;
/* USER CODE END PV */

/* USER CODE BEGIN 0 */
static uint8_t Motor_ReadHall(void)
{
  uint8_t h1 = (uint8_t)HAL_GPIO_ReadPin(M0_ENC_A_GPIO_Port, M0_ENC_A_Pin);   /* PB4 */
  uint8_t h2 = (uint8_t)HAL_GPIO_ReadPin(M0_ENC_B_GPIO_Port, M0_ENC_B_Pin);   /* PB5 */
  uint8_t h3 = (uint8_t)HAL_GPIO_ReadPin(M0_ENC_Z_GPIO_Port, M0_ENC_Z_Pin);   /* PC9 */
  return (uint8_t)((h1 << 2) | (h2 << 1) | h3);
}

static void Motor_Start(void)
{
  theta = 0.0f;
  __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_1, PWM_PERIOD / 2);   /* 50 % on all = 0 V */
  __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_2, PWM_PERIOD / 2);
  __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_3, PWM_PERIOD / 2);
  HAL_GPIO_WritePin(EN_GATE_GPIO_Port, EN_GATE_Pin, GPIO_PIN_SET); /* gate driver on */
  HAL_Delay(10);
  /* SVPWM drives all three legs all the time: start all 6 outputs */
  HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_1);  HAL_TIMEx_PWMN_Start(&htim1, TIM_CHANNEL_1);
  HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_2);  HAL_TIMEx_PWMN_Start(&htim1, TIM_CHANNEL_2);
  HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_3);  HAL_TIMEx_PWMN_Start(&htim1, TIM_CHANNEL_3);
  motor_running = 1;
}

static void Motor_Stop(void)
{
  HAL_TIM_PWM_Stop(&htim1, TIM_CHANNEL_1);   HAL_TIMEx_PWMN_Stop(&htim1, TIM_CHANNEL_1);
  HAL_TIM_PWM_Stop(&htim1, TIM_CHANNEL_2);   HAL_TIMEx_PWMN_Stop(&htim1, TIM_CHANNEL_2);
  HAL_TIM_PWM_Stop(&htim1, TIM_CHANNEL_3);   HAL_TIMEx_PWMN_Stop(&htim1, TIM_CHANNEL_3);
  HAL_GPIO_WritePin(EN_GATE_GPIO_Port, EN_GATE_Pin, GPIO_PIN_RESET);
  motor_running = 0;
}

/* One SVPWM calculation. Call once per PWM period (every 50 us). */
static void SVPWM_Step(void)
{
  float f, m, a, t1, t2, t0, du, dv, dw;
  uint8_t s;

  /* 1. V/f law: frequency from the speed, voltage proportional to frequency */
  f = ramp_rpm * (float)POLE_PAIRS / 60.0f;                 /* signed, Hz */
  m = M_BOOST + (M_MAX - M_BOOST) * fabsf(ramp_rpm) / RPM_RATED;
  if (m > M_MAX) { m = M_MAX; }
  freq_hz   = f;
  mod_index = m;

  /* 2. Rotate the voltage vector: d(theta) = 2 pi f Ts. Negative f turns it backwards. */
  theta += TWO_PI * f / PWM_FREQ_HZ;
  if (theta >= TWO_PI) { theta -= TWO_PI; }
  if (theta < 0.0f)    { theta += TWO_PI; }

  /* 3. Sector (60 degrees each) and the angle inside the sector */
  s = (uint8_t)(theta / PI_BY_3);
  if (s > 5U) { s = 5U; }
  a = theta - (float)s * PI_BY_3;

  /* 4. Times of the two active vectors and the zero vectors (fractions of one period) */
  t1 = m * sinf(PI_BY_3 - a);
  t2 = m * sinf(a);
  t0 = 1.0f - t1 - t2;

  /* 5. Duty of each leg, zero time shared between V0 and V7 (7-segment pattern) */
  switch (s)
  {
    case 0:  du = t1 + t2 + t0 / 2; dv = t2 + t0 / 2;      dw = t0 / 2;           break;
    case 1:  du = t1 + t0 / 2;      dv = t1 + t2 + t0 / 2; dw = t0 / 2;           break;
    case 2:  du = t0 / 2;           dv = t1 + t2 + t0 / 2; dw = t2 + t0 / 2;      break;
    case 3:  du = t0 / 2;           dv = t1 + t0 / 2;      dw = t1 + t2 + t0 / 2; break;
    case 4:  du = t2 + t0 / 2;      dv = t0 / 2;           dw = t1 + t2 + t0 / 2; break;
    default: du = t1 + t2 + t0 / 2; dv = t0 / 2;           dw = t1 + t0 / 2;      break;
  }
  sector = (uint8_t)(s + 1U);

  /* 6. Compare values. Preload is on, so all three change together at the next update. */
  ccr_u = (uint16_t)(du * (float)PWM_PERIOD);
  ccr_v = (uint16_t)(dv * (float)PWM_PERIOD);
  ccr_w = (uint16_t)(dw * (float)PWM_PERIOD);
  __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_1, ccr_u);
  __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_2, ccr_v);
  __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_3, ccr_w);
}
/* USER CODE END 0 */

int main(void)
{
  /* USER CODE BEGIN 1 */
  uint32_t t_ramp, t_rpm, tick;
  uint32_t hall_changes = 0;
  uint8_t  hall_prev;
  int16_t  target;
  float    step;
  /* USER CODE END 1 */

  HAL_Init();
  SystemClock_Config();
  MX_GPIO_Init();
  MX_TIM1_Init();

  /* USER CODE BEGIN 2 */
  __HAL_DBGMCU_FREEZE_TIM1();          /* debugger halt = PWM outputs off */
  HAL_TIM_Base_Start(&htim1);
  hall_prev = Motor_ReadHall();
  t_ramp = t_rpm = HAL_GetTick();
  /* USER CODE END 2 */

  while (1)
  {
    /* USER CODE BEGIN 3 */

    /* ---- every PWM period (TIM1 update flag, 20 kHz): new SVPWM duties ---- */
    if (__HAL_TIM_GET_FLAG(&htim1, TIM_FLAG_UPDATE))
    {
      __HAL_TIM_CLEAR_FLAG(&htim1, TIM_FLAG_UPDATE);
      if (motor_running) { SVPWM_Step(); }
    }

    tick = HAL_GetTick();

    /* ---- every 10 ms: move ramp_rpm towards target_rpm, start / stop ---- */
    if ((tick - t_ramp) >= 10U)
    {
      t_ramp = tick;
      target = target_rpm;
      if (target >  RPM_MAX) { target =  RPM_MAX; }
      if (target < -RPM_MAX) { target = -RPM_MAX; }

      step = RAMP_RPM_PER_S * 0.010f;
      if      (ramp_rpm < (float)target - step) { ramp_rpm += step; }
      else if (ramp_rpm > (float)target + step) { ramp_rpm -= step; }
      else                                      { ramp_rpm  = (float)target; }

      if (!motor_running && (target != 0))                   { Motor_Start(); }
      if (motor_running && (target == 0) && (ramp_rpm == 0)) { Motor_Stop();  }
    }

    /* ---- Hall sensors: only to measure the real speed ---- */
    hall_code = Motor_ReadHall();
    if ((hall_code != hall_prev) && (hall_code >= 1U) && (hall_code <= 6U))
    {
      hall_prev = hall_code;
      hall_changes++;
    }
    if ((tick - t_rpm) >= RPM_WINDOW_MS)
    {
      /* 6 Hall changes per electrical turn, POLE_PAIRS electrical turns per shaft turn */
      current_rpm = (int16_t)((hall_changes * 60000U) / (6U * POLE_PAIRS * (tick - t_rpm)));
      hall_changes = 0;
      t_rpm = tick;
    }
  }
  /* USER CODE END 3 */
}

#endif /* EXP_SVPWM */
