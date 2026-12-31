#include "mpcoreprivate.h"
#include "myhelpers.h"

static uint32_t mpcoreprivate_base;
static uint32_t mpcoreprivate_clock_hz;
static uint64_t counter = 0;

static int timer_calc(uint8_t *prescaler, uint32_t *load, uint32_t interval_ms)
{
    if (prescaler == 0 || load == 0 || interval_ms == 0)
    {
        return -1;
    }

    uint16_t pres = 0;
    uint64_t result = 0;
    while (pres <= UINT8_MAX)
    {
        result = ((uint64_t)mpcoreprivate_clock_hz * interval_ms) / (1000 * (pres + 1));
        if (result <= UINT32_MAX)
        {
            *load = result;
            *prescaler = pres;
            return 0;
        }
        pres++;
    }
    return -1;
}

int timer_init(const uint32_t base, uint32_t peripheral_clock_hz)
{
    if (base == 0 || peripheral_clock_hz == 0)
    {
        return -1;
    }

    mpcoreprivate_base = base;
    mpcoreprivate_clock_hz = peripheral_clock_hz;
    counter = 0;

    REG(base, PRIVATE_TIMER_CONTROL_OFFSET) &= ~(PRIVATE_TIMER_CTRL_ENABLE | PRIVATE_TIMER_CTRL_IRQ_ENABLE | PRIVATE_TIMER_CTRL_AUTO_RELOAD);
    REG(base, PRIVATE_TIMER_CONTROL_OFFSET) &= ~PRIVATE_TIMER_CTRL_PRESCALER_MASK;
    REG(base, PRIVATE_TIMER_INT_STATUS_OFFSET) = PRIVATE_TIMER_INT_EVENT_FLAG;

    return 0;
}
int timer_start(uint32_t interval_ms)
{
    uint8_t pres;
    uint32_t load;

    if (timer_calc(&pres, &load, interval_ms) != 0)
    {
        return -1;
    }

    REG(mpcoreprivate_base, PRIVATE_TIMER_CONTROL_OFFSET) &= ~(PRIVATE_TIMER_CTRL_ENABLE | PRIVATE_TIMER_CTRL_IRQ_ENABLE);

    REG(mpcoreprivate_base, PRIVATE_TIMER_CONTROL_OFFSET) &= ~PRIVATE_TIMER_CTRL_PRESCALER_MASK;
    REG(mpcoreprivate_base, PRIVATE_TIMER_CONTROL_OFFSET) |= (pres << PRIVATE_TIMER_CTRL_PRESCALER_SHIFT);
    REG(mpcoreprivate_base, PRIVATE_TIMER_LOAD_OFFSET) &= 0;
    REG(mpcoreprivate_base, PRIVATE_TIMER_LOAD_OFFSET) |= load;

    REG(mpcoreprivate_base, PRIVATE_TIMER_CONTROL_OFFSET) |= (PRIVATE_TIMER_CTRL_ENABLE | PRIVATE_TIMER_CTRL_IRQ_ENABLE | PRIVATE_TIMER_CTRL_AUTO_RELOAD);

    return 0;
}

uint64_t timer_get_counter(void)
{
    return 0 - counter;
}
