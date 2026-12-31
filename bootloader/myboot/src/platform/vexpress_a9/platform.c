#include "platform.h"
#include "mpcoreprivate.h"
#include "pl011.h"
#include "pl181.h"

int platform_init(void)
{
    timer_init(MPCORE_PRIVATE_BASE,MPCORE_PRIVATE_CLOCK_HZ);
    uart_init(PL011_BASE,PL011_CLOCK_HZ,PL011_BAUDRATE);
    pl181_init(PL181_BASE,PL181_CLOCK_HZ);
    return 0;
}