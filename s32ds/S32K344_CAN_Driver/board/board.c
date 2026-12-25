/* Pins: UM12406 and RM IOMUX sheet. */
#include "board.h"

#define SIUL2_BASE        0x40290000UL
#define SIUL2_MSCR(n)     (*(volatile uint32_t *)(SIUL2_BASE + 0x240UL + (4UL * (n))))
#define SIUL2_IMCR(n)     (*(volatile uint32_t *)(SIUL2_BASE + 0xA40UL + (4UL * (n))))
/* Byte registers GPDOn are stored in reverse order inside each word. */
#define SIUL2_GPDO(n)     (*(volatile uint8_t *)(SIUL2_BASE + 0x1300UL + ((uint32_t)(n) ^ 3UL)))

#define MSCR_OBE          (1UL << 21)
#define MSCR_IBE          (1UL << 19)

#define PIN_CAN0_RX       6U     /* PTA6 */
#define PIN_CAN0_TX       7U     /* PTA7 */
#define PIN_CAN0_STB      84U    /* PTC20 */
#define PIN_CAN0_EN       85U    /* PTC21 */
#define SSS_CAN0_TX       4UL
#define IMCR_CAN0_RX      0U
#define SSS_CAN0_RX_PTA6  2UL

#define SYST_CSR          (*(volatile uint32_t *)0xE000E010UL)
#define SYST_RVR          (*(volatile uint32_t *)0xE000E014UL)
#define SYST_CVR          (*(volatile uint32_t *)0xE000E018UL)
/* Core runs at 48 MHz after reset: measured on the bus (a 100 ms period came out as 50 ms at 24 MHz). */
#define TICK_RELOAD       (48000UL - 1UL)

static void OutputPin(uint32_t pin, bool level)
{
    SIUL2_GPDO(pin) = level ? 1U : 0U;   /* level first, then drive the pin */
    SIUL2_MSCR(pin) = MSCR_OBE;
}

void Board_LedInit(void)
{
    OutputPin((uint32_t)BOARD_LED_RED, false);
    OutputPin((uint32_t)BOARD_LED_GREEN, false);
    OutputPin((uint32_t)BOARD_LED_BLUE, false);
}

void Board_LedSet(Board_LedType led, bool on)
{
    SIUL2_GPDO(led) = on ? 1U : 0U;
}

void Board_CanInit(void)
{
    SIUL2_MSCR(PIN_CAN0_TX) = MSCR_OBE | SSS_CAN0_TX;
    SIUL2_MSCR(PIN_CAN0_RX) = MSCR_IBE;
    SIUL2_IMCR(IMCR_CAN0_RX) = SSS_CAN0_RX_PTA6;

    OutputPin(PIN_CAN0_STB, true);
    OutputPin(PIN_CAN0_EN, true);
}

void Board_TickInit(void)
{
    SYST_RVR = TICK_RELOAD;
    SYST_CVR = 0U;
    SYST_CSR = 0x5UL;   /* core clock, enabled, no interrupt */
}

bool Board_TickElapsed(void)
{
    return (SYST_CSR & (1UL << 16)) != 0U;   /* COUNTFLAG, cleared by reading */
}

void Board_InterruptsEnable(void)
{
    __asm volatile ("cpsie i" ::: "memory");
}
