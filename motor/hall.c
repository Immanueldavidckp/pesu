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
