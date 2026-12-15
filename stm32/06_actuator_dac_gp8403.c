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
