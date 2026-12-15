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
