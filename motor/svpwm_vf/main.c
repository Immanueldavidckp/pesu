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
