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
