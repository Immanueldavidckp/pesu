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
