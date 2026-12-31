#ifndef PL181_H
#define PL181_H

#define MMCIPOWER           0x000U
#define MCI_PWR_OFF         0x00U
#define MCI_PWR_UP          0x02U
#define MCI_PWR_ON          0x03U


#define MMCICLOCK           0x004U
#define MCI_CLK_ENABLE      (1U << 8)
#define MCI_CLK_PWRSAVE     (1U << 9)
#define MCI_CLK_BYPASS      (1U << 10)
#define MCI_4BIT_BUS        (1U << 11)

#define MMCIARGUMENT        0x008U
#define MMCIRESPONSE0       0x014U
#define MMCISTATUS          0x034U
#define MMCICLEAR           0x038U

#define MMCICOMMAND		0x00cU
#define MCI_CPSM_RESPONSE   (1U << 6)
#define MCI_CPSM_LONGRSP    (1U << 7)
#define MCI_CPSM_INTERRUPT  (1U << 8)
#define MCI_CPSM_PENDING    (1U << 9)
#define MCI_CPSM_ENABLE     (1U << 10)

#include <stdint.h>

void pl181_init(const uint32_t base,uint32_t mmc_clk_hz);

#endif