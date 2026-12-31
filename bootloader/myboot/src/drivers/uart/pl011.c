#include "myhelpers.h"
#include "pl011.h"
#include <stdint.h>

static uint32_t uart_base;

/* ============================================================
 * UART Initialization
 * ============================================================ */

void uart_init(uint32_t base,uint32_t uart_clock_hz, uint32_t baud_rate)
{
    if (baud_rate == 0U)
    {
        return;
    }

    uart_base = base;

    REG(uart_base,UART0_UARTCR_OFFSET) &= ~(UART0_CR_UARTEN |
                       UART0_CR_TXE |
                       UART0_CR_RXE);

    while (REG(uart_base,UART0_UARTFR_OFFSET) & UART0_STATUS_BUSY)
    {
    }

    uint32_t divisor64 =
        ((uart_clock_hz * 4U) + (baud_rate / 2U)) / baud_rate;

    uint32_t ibrd = divisor64 / 64U;
    uint32_t fbrd = divisor64 % 64U;

    REG(uart_base,UART0_UARTIBRD_OFFSET) = ibrd;
    REG(uart_base,UART0_UARTFBRD_OFFSET) = fbrd;

    REG(uart_base,UART0_UARTLCR_H_OFFSET) &= ~(UART0_LCR_H_WLEN_MASK |
                     UART0_LCR_H_PEN |
                     UART0_LCR_H_EPS |
                     UART0_LCR_H_STP2);

    REG(uart_base,UART0_UARTLCR_H_OFFSET) |= UART0_LCR_H_WLEN_8BIT |
                   UART0_LCR_H_FEN;

    REG(uart_base,UART0_UARTIMSC_OFFSET)  = 0U;
    REG(uart_base,UART0_UARTICR_OFFSET)  = 0x7FFU;

    REG(uart_base,UART0_UARTCR_OFFSET)  |= UART0_CR_UARTEN |
                     UART0_CR_TXE |
                     UART0_CR_RXE;
}

/* ============================================================
 * UART Transmission
 * ============================================================ */

void uart_putc(uint8_t c)
{
    while (REG(uart_base,UART0_UARTFR_OFFSET) & UART0_STATUS_TXFF)
    {
    }

    REG(uart_base,UART0_UARTDR_OFFSET) = c;
}

void uart_puts(const char *str)
{
    while (*str != '\0')
    {
        if (*str == '\n')
        {
            uart_putc('\r');
        }

        uart_putc((uint8_t)*str);
        str++;
    }
}

/* ============================================================
 * UART Reception
 * ============================================================ */

uint8_t uart_getc(void)
{
    while (REG(uart_base,UART0_UARTFR_OFFSET) & UART0_STATUS_RXFE)
    {
    }

    return (uint8_t)(REG(uart_base,UART0_UARTDR_OFFSET) & 0xFFU);
}

/* ============================================================
 * Line Input
 * ============================================================ */

/*
 * Reads a line into the supplied buffer.
 *
 * - Recognizes CR and LF.
 * - Handles CRLF as one line ending.
 * - Supports Backspace and Delete.
 * - Prevents buffer overflow.
 * - Echoes received characters.
 *
 * Returns the number of characters stored.
 *
 * Note: The caller must provide capacity >= 1.
 */
static uint8_t previous_was_cr = 0;
uint16_t uart_getl(char *buffer, uint16_t capacity)
{
    uint16_t length = 0;
    uint8_t c;

    if (capacity == 0)
        return 0;

    buffer[0] = '\0';

    while (1)
    {
        c = uart_getc();

        /* Skip LF if the previous line ended with CR */
        if (previous_was_cr)
        {
            previous_was_cr = 0;

            if (c == '\n')
                continue;
        }

        /* Handle Enter */
        if (c == '\r' || c == '\n')
        {
            previous_was_cr = (c == '\r');

            uart_puts("\r\n");
            return length;
        }

        /* Handle Backspace and Delete */
        if (c == '\b' || c == 0x7F)
        {
            if (length > 0)
            {
                length--;
                buffer[length] = '\0';
                uart_puts("\b \b");
            }

            continue;
        }

        /* Accept printable ASCII characters */
        if (c >= 0x20 && c <= 0x7E)
        {
            if (length < capacity - 1)
            {
                buffer[length++] = (char)c;
                buffer[length] = '\0';
                uart_putc(c);
            }
        }
    }
}
