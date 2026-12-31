#include "pl181.h"
#include "myhelpers.h"

static uint32_t pl181_base;

static uint8_t pl181_getclkdiv(uint32_t sd_clk_hz, uint32_t mmc_clk_hz)
{
    return (mmc_clk_hz - 1U) / (2U * sd_clk_hz);
}

void pl181_init(const uint32_t base, uint32_t mmc_clk_hz)
{
    pl181_base = base;

    REG(pl181_base, MMCIPOWER) = MCI_PWR_ON;
    
    // config clk 400KHZ
    REG(pl181_base, MMCICLOCK) =
    MCI_CLK_ENABLE | pl181_getclkdiv(400000, mmc_clk_hz);

    // send at least 74 cycles with CMD high
}
