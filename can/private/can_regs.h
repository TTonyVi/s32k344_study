/* Private. FlexCAN registers, S32K3xx Reference Manual Rev. 11, chapter 73. */
#ifndef CAN_REGS_H
#define CAN_REGS_H

#include <stdbool.h>
#include <stdint.h>

/* FlexCAN0_1 = MB 0..31 interrupt: vector 126, IRQ 110 (docs/05, S32K3xx_interrupt_map.xlsx). */
#define CAN_MB_IRQ              110U

#ifdef CAN_HOST_TEST
/* Supplied by the test: simulated FlexCAN and NVIC. */
uint32_t CAN_ReadReg(uint32_t offset);
void CAN_WriteReg(uint32_t offset, uint32_t value);
bool CAN_IrqIsEnabled(void);
void CAN_IrqEnable(void);
void CAN_IrqDisable(void);
#else
/*
 * NVIC set/clear-enable registers: ARMv7-M architecture (Cortex-M7), general knowledge,
 * not checked against an S32K344 document in this workspace.
 */
#define CAN_NVIC_ISER           (*(volatile uint32_t *)(0xE000E100UL + (4UL * (CAN_MB_IRQ / 32U))))
#define CAN_NVIC_ICER           (*(volatile uint32_t *)(0xE000E180UL + (4UL * (CAN_MB_IRQ / 32U))))
#define CAN_NVIC_BIT            (1UL << (CAN_MB_IRQ % 32U))

static inline bool CAN_IrqIsEnabled(void)
{
    return (CAN_NVIC_ISER & CAN_NVIC_BIT) != 0U;   /* ISER reads back the enable state */
}

static inline void CAN_IrqEnable(void)
{
    CAN_NVIC_ISER = CAN_NVIC_BIT;   /* write 1 to set; other bits unaffected */
}

static inline void CAN_IrqDisable(void)
{
    CAN_NVIC_ICER = CAN_NVIC_BIT;   /* write 1 to clear */
    /* Make sure the disable has taken effect before the next instruction. */
    __asm volatile ("dsb 0xF" ::: "memory");
    __asm volatile ("isb 0xF" ::: "memory");
}

#define CAN0_BASE_ADDR 0x40304000UL

static inline uint32_t CAN_ReadReg(uint32_t offset)
{
    return *(volatile uint32_t *)(CAN0_BASE_ADDR + offset);
}

static inline void CAN_WriteReg(uint32_t offset, uint32_t value)
{
    *(volatile uint32_t *)(CAN0_BASE_ADDR + offset) = value;
}
#endif

#define CAN_MCR_OFFSET          0x000U
#define CAN_CTRL1_OFFSET        0x004U
#define CAN_TIMER_OFFSET        0x008U
#define CAN_RXMGMASK_OFFSET     0x010U
#define CAN_RX14MASK_OFFSET     0x014U
#define CAN_RX15MASK_OFFSET     0x018U
#define CAN_ESR1_OFFSET         0x020U
#define CAN_IMASK1_OFFSET       0x028U
#define CAN_IFLAG1_OFFSET       0x030U   /* MB0..MB31, write 1 to clear */
#define CAN_CTRL2_OFFSET        0x034U
#define CAN_RXFGMASK_OFFSET     0x048U
#define CAN_CBT_OFFSET          0x050U
#define CAN_RXIMR_OFFSET(mb)    (0x880U + (4U * (uint32_t)(mb)))

#define CAN_MCR_MDIS            (1UL << 31)
#define CAN_MCR_FRZ             (1UL << 30)
#define CAN_MCR_RFEN            (1UL << 29)
#define CAN_MCR_HALT            (1UL << 28)
#define CAN_MCR_NOTRDY          (1UL << 27)
#define CAN_MCR_FRZACK          (1UL << 24)
#define CAN_MCR_LPMACK          (1UL << 20)
#define CAN_MCR_SRXDIS          (1UL << 17)
#define CAN_MCR_IRMQ            (1UL << 16)
#define CAN_MCR_DMA             (1UL << 15)
#define CAN_MCR_LPRIOEN         (1UL << 13)
#define CAN_MCR_AEN             (1UL << 12)
#define CAN_MCR_FDEN            (1UL << 11)
#define CAN_MCR_MAXMB_MASK      0x7FUL

#define CAN_CTRL1_LPB           (1UL << 12)

#define CAN_CTRL2_WRMFRZ        (1UL << 28)
#define CAN_CTRL2_RRS           (1UL << 17)
#define CAN_CTRL2_EACEN         (1UL << 16)
#define CAN_CTRL2_BTE           (1UL << 13)

#define CAN_ESR1_FLTCONF_SHIFT  4U
#define CAN_ESR1_FLTCONF_MASK   0x3UL

/* RAM to initialize for ECC (73.3.15); end offsets are exclusive. */
#define CAN_RAM1_START          0x0080U
#define CAN_RAM1_END            0x0AE0U
#define CAN_RAM2_START          0x0C20U
#define CAN_RAM2_END            0x3200U

/* Message buffer: 16 bytes for an 8-byte payload. Data byte 0 is in bits 31..24. */
#define CAN_MB_OFFSET(mb, word) (0x80U + (16U * (uint32_t)(mb)) + (4U * (word)))
#define CAN_MB_CS               0U
#define CAN_MB_ID               1U
#define CAN_MB_DATA0            2U       /* bytes 0..3 */
#define CAN_MB_DATA1            3U       /* bytes 4..7 */

#define CAN_CS_CODE_SHIFT       24U
#define CAN_CS_CODE_MASK        0x0FUL
#define CAN_CS_DLC_SHIFT        16U
#define CAN_CS_DLC_MASK         0x0FUL
#define CAN_ID_STD_SHIFT        18U
#define CAN_ID_STD_MASK         0x7FFUL

#define CAN_CODE_BUSY_BIT       0x1UL
#define CAN_CODE_RX_FULL        0x2UL
#define CAN_CODE_RX_EMPTY       0x4UL
#define CAN_CODE_RX_OVERRUN     0x6UL
#define CAN_CODE_TX_INACTIVE    0x8UL
#define CAN_CODE_TX_DATA        0xCUL

#endif
