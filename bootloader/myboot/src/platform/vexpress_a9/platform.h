#ifndef VEXPRESS_A9_PLATFORM
#define VEXPRESS_A9_PLATFORM

/* ============================================================
 * MPU private timer Configuration
 * ============================================================ */

#define MPCORE_PRIVATE_CLOCK_HZ 23500000U
#define MPCORE_PRIVATE_BASE 0x1E000000U

/* ============================================================
 * UART0 Configuration 
 * ============================================================ */

#define PL011_CLOCK_HZ 24000000U
#define PL011_BASE 0x10009000U
#define PL011_BAUDRATE 115200U

/* ============================================================
 * MMC Configuration
 * ============================================================ */

#define PL181_CLOCK_HZ 23500000U
#define PL181_BASE          0x10005000U

int platform_init(void);

#endif