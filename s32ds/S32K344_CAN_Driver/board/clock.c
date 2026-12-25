/* Sources: S32K3xx RM Rev. 11 ch. 24, 25, 28, 46. The system clock stays at its
 * reset default (FIRC); FlexCAN needs it to be faster than the 16 MHz PE clock. */
#include "board.h"

#define REG32(addr)          (*(volatile uint32_t *)(addr))

#define FXOSC_CTRL           REG32(0x402D4000UL)
#define FXOSC_STAT           REG32(0x402D4004UL)
#define MC_CGM_MUX_3_CSC     REG32(0x402D83C0UL)
#define MC_CGM_MUX_3_CSS     REG32(0x402D83C4UL)
#define MC_CGM_MUX_3_DC_0    REG32(0x402D83C8UL)
#define MC_CGM_MUX_3_UPD     REG32(0x402D83FCUL)
#define MC_ME_CTL_KEY        REG32(0x402DC000UL)
#define MC_ME_PRTN1_PUPD     REG32(0x402DC304UL)
#define MC_ME_PRTN1_COFB2_ST REG32(0x402DC318UL)
#define MC_ME_PRTN1_COFB2_EN REG32(0x402DC338UL)

/* Comparator on, EOCV = 157, GM_SEL = 12, oscillator on (16 MHz crystal). */
#define FXOSC_CTRL_VALUE     ((1UL << 24) | (157UL << 16) | (12UL << 4) | 1UL)
#define FXOSC_STABLE         (1UL << 31)
#define CGM_SRC_FXOSC        2UL
#define CGM_SEL_SHIFT        24U
#define CGM_CLK_SW           (1UL << 2)
#define CGM_SWIP             (1UL << 16)
#define CGM_DIV_ENABLE       (1UL << 31)   /* DIV = 0: divide by 1 */
#define FLEXCAN0_GATE        (1UL << 1)    /* PRTN1 COFB2 REQ65 */

#define WAIT_LIMIT           2000000UL

static bool WaitFor(volatile uint32_t *reg, uint32_t mask, uint32_t expected)
{
    for (uint32_t i = 0U; i < WAIT_LIMIT; i++)
    {
        if ((*reg & mask) == expected)
        {
            return true;
        }
    }
    return false;
}

bool Clock_Init(void)
{
    if ((FXOSC_STAT & FXOSC_STABLE) == 0U)
    {
        FXOSC_CTRL = FXOSC_CTRL_VALUE;
    }
    if (!WaitFor(&FXOSC_STAT, FXOSC_STABLE, FXOSC_STABLE))
    {
        return false;
    }

    MC_CGM_MUX_3_CSC = (CGM_SRC_FXOSC << CGM_SEL_SHIFT) | CGM_CLK_SW;
    if (!WaitFor(&MC_CGM_MUX_3_CSS, CGM_SWIP, 0U) ||
        !WaitFor(&MC_CGM_MUX_3_CSS, 0x1FUL << CGM_SEL_SHIFT, CGM_SRC_FXOSC << CGM_SEL_SHIFT))
    {
        return false;
    }
    MC_CGM_MUX_3_DC_0 = CGM_DIV_ENABLE;
    if (!WaitFor(&MC_CGM_MUX_3_UPD, 1UL, 0U))
    {
        return false;
    }

    MC_ME_PRTN1_COFB2_EN |= FLEXCAN0_GATE;
    MC_ME_PRTN1_PUPD |= 1UL;
    MC_ME_CTL_KEY = 0x5AF0UL;
    MC_ME_CTL_KEY = 0xA50FUL;

    return WaitFor(&MC_ME_PRTN1_COFB2_ST, FLEXCAN0_GATE, FLEXCAN0_GATE);
}
