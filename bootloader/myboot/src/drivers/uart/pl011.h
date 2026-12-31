#ifndef PL011_H
#define PL011_H

/* ============================================================
 * Register Offsets
 * ============================================================ */

#define UART0_UARTDR_OFFSET 0x000U
#define UART0_UARTFR_OFFSET 0x018U
#define UART0_UARTIBRD_OFFSET 0x024U
#define UART0_UARTFBRD_OFFSET 0x028U
#define UART0_UARTLCR_H_OFFSET 0x02CU
#define UART0_UARTCR_OFFSET 0x030U
#define UART0_UARTIMSC_OFFSET 0x038U
#define UART0_UARTICR_OFFSET 0x044U

/* ============================================================
 * Register Definitions
 * ============================================================ */

#define UART0_DATA \
    (*(volatile uint32_t *)(UART0_BASE + UART0_UARTDR_OFFSET))

#define UART0_STATUS \
    (*(volatile uint32_t *)(UART0_BASE + UART0_UARTFR_OFFSET))

#define UART0_IBRD \
    (*(volatile uint32_t *)(UART0_BASE + UART0_UARTIBRD_OFFSET))

#define UART0_FBRD \
    (*(volatile uint32_t *)(UART0_BASE + UART0_UARTFBRD_OFFSET))

#define UART0_LCR_H \
    (*(volatile uint32_t *)(UART0_BASE + UART0_UARTLCR_H_OFFSET))

#define UART0_CONTROL \
    (*(volatile uint32_t *)(UART0_BASE + UART0_UARTCR_OFFSET))



/* ============================================================
 * UART Bits
 * ============================================================ */

/* Flag Register */
#define UART0_STATUS_BUSY (1U << 3)
#define UART0_STATUS_RXFE (1U << 4)
#define UART0_STATUS_TXFF (1U << 5)

/* Line Control Register */
#define UART0_LCR_H_PEN (1U << 1)
#define UART0_LCR_H_EPS (1U << 2)
#define UART0_LCR_H_STP2 (1U << 3)
#define UART0_LCR_H_FEN (1U << 4)
#define UART0_LCR_H_WLEN_MASK (3U << 5)
#define UART0_LCR_H_WLEN_8BIT (3U << 5)

/* Control Register */
#define UART0_CR_UARTEN (1U << 0)
#define UART0_CR_TXE (1U << 8)
#define UART0_CR_RXE (1U << 9)

#include <stdint.h>

void uart_init(uint32_t base,uint32_t uart_clock_hz, uint32_t baud_rate);
void uart_putc(uint8_t c);
void uart_puts(const char *str);
uint8_t uart_getc(void);
uint16_t uart_getl(char *buffer, uint16_t capacity);


#endif