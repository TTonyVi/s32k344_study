#include <stdbool.h>
#include <stddef.h>
#include "can.h"
#include "../private/can_regs.h"
#include "../private/can_rx_internal.h"
#include "../private/can_timing.h"

/* Bound for acknowledge waits. Arbitrary value, not derived from the RM. */
#define CAN_ACK_RETRY_LIMIT 1000000UL

/* MB layout: RX MBs first (0..rxCount-1), then one MB per TX message. */
static uint8_t  s_txFirstMb;
static uint8_t  s_txCount;                    /* 0 until CAN_Init() succeeds */
static uint32_t s_txId[CAN_MB_TOTAL_MAX];
static uint32_t s_txPending;                  /* bit n: MB n has an unfinished request */

static bool IsConfigValid(const CAN_ConfigType *config)
{
    if (config == NULL)
    {
        return false;
    }

    uint32_t total = (uint32_t)config->rxCount + config->txCount;

    /* An enum does not stop other values in C, so the mode is checked too. */
    if ((config->rxMode != CAN_RX_MODE_POLLING) && (config->rxMode != CAN_RX_MODE_INTERRUPT))
    {
        return false;
    }

    if ((total == 0U) || (total > CAN_MB_TOTAL_MAX) ||
        ((config->rxCount > 0U) && (config->rxFilters == NULL)) ||
        ((config->txCount > 0U) && (config->txIds == NULL)))
    {
        return false;
    }

    for (uint32_t i = 0U; i < config->rxCount; i++)
    {
        if ((config->rxFilters[i].id > CAN_ID_STD_MASK) ||
            (config->rxFilters[i].mask > CAN_ID_STD_MASK))
        {
            return false;
        }
    }

    for (uint32_t i = 0U; i < config->txCount; i++)
    {
        if (config->txIds[i] > CAN_ID_STD_MASK)
        {
            return false;
        }
    }

    return true;
}

static bool WaitMcr(uint32_t mask, uint32_t expected)
{
    for (uint32_t retry = 0U; retry < CAN_ACK_RETRY_LIMIT; retry++)
    {
        if ((CAN_ReadReg(CAN_MCR_OFFSET) & mask) == expected)
        {
            return true;
        }
    }

    return false;
}

static bool EnableAndFreeze(void)
{
    CAN_WriteReg(CAN_MCR_OFFSET, CAN_ReadReg(CAN_MCR_OFFSET) & ~CAN_MCR_MDIS);
    if (!WaitMcr(CAN_MCR_LPMACK, 0U))
    {
        return false;
    }

    CAN_WriteReg(CAN_MCR_OFFSET, CAN_ReadReg(CAN_MCR_OFFSET) | CAN_MCR_FRZ | CAN_MCR_HALT);
    return WaitMcr(CAN_MCR_FRZACK, CAN_MCR_FRZACK);
}

static void ConfigureModule(uint32_t mbCount, const CAN_BitTimingType *timing, bool loopback)
{
    uint32_t mcr = CAN_ReadReg(CAN_MCR_OFFSET);

    mcr &= ~(CAN_MCR_RFEN | CAN_MCR_DMA | CAN_MCR_LPRIOEN | CAN_MCR_FDEN | CAN_MCR_MAXMB_MASK);
    mcr &= ~CAN_MCR_SRXDIS;
    mcr |= CAN_MCR_IRMQ | CAN_MCR_AEN | (mbCount - 1U);
    if (!loopback)
    {
        mcr |= CAN_MCR_SRXDIS;   /* loopback needs self reception */
    }
    CAN_WriteReg(CAN_MCR_OFFSET, mcr);

    /* Remote frames are not stored; standard/extended format must match the MB. */
    CAN_WriteReg(CAN_CTRL2_OFFSET, CAN_ReadReg(CAN_CTRL2_OFFSET) &
                                       ~(CAN_CTRL2_RRS | CAN_CTRL2_EACEN | CAN_CTRL2_BTE));

    /* CBT = 0 selects the CTRL1 timing fields. The other CTRL1 bits stay 0:
     * lowest ID is sent first (LBUF), automatic bus-off recovery (BOFFREC). */
    CAN_WriteReg(CAN_CBT_OFFSET, 0U);
    CAN_WriteReg(CAN_CTRL1_OFFSET, ((timing->prescaler - 1U) << 24) |
                                       ((timing->rjw - 1U) << 22) |
                                       ((timing->phaseSeg1 - 1U) << 19) |
                                       ((timing->phaseSeg2 - 1U) << 16) |
                                       (timing->propSeg - 1U) |
                                       (loopback ? CAN_CTRL1_LPB : 0U));
}

static void ClearRam(uint32_t start, uint32_t end)
{
    for (uint32_t offset = start; offset < end; offset += 4U)
    {
        CAN_WriteReg(offset, 0U);
    }
}

/* Reset does not initialize this RAM, so its ECC is invalid until written. */
static void InitRam(void)
{
    CAN_WriteReg(CAN_CTRL2_OFFSET, CAN_ReadReg(CAN_CTRL2_OFFSET) | CAN_CTRL2_WRMFRZ);

    ClearRam(CAN_RAM1_START, CAN_RAM1_END);
    ClearRam(CAN_RAM2_START, CAN_RAM2_END);
    CAN_WriteReg(CAN_RXMGMASK_OFFSET, 0U);
    CAN_WriteReg(CAN_RX14MASK_OFFSET, 0U);
    CAN_WriteReg(CAN_RX15MASK_OFFSET, 0U);
    CAN_WriteReg(CAN_RXFGMASK_OFFSET, 0U);

    CAN_WriteReg(CAN_CTRL2_OFFSET, CAN_ReadReg(CAN_CTRL2_OFFSET) & ~CAN_CTRL2_WRMFRZ);
}

static void ConfigureMbs(const CAN_ConfigType *config)
{
    for (uint32_t i = 0U; i < config->rxCount; i++)
    {
        CAN_WriteReg(CAN_RXIMR_OFFSET(i), config->rxFilters[i].mask << CAN_ID_STD_SHIFT);
        CAN_WriteReg(CAN_MB_OFFSET(i, CAN_MB_ID), config->rxFilters[i].id << CAN_ID_STD_SHIFT);
        CAN_WriteReg(CAN_MB_OFFSET(i, CAN_MB_CS), CAN_CODE_RX_EMPTY << CAN_CS_CODE_SHIFT);
    }

    for (uint32_t i = 0U; i < config->txCount; i++)
    {
        s_txId[i] = config->txIds[i];
        CAN_WriteReg(CAN_MB_OFFSET(config->rxCount + i, CAN_MB_CS),
                     CAN_CODE_TX_INACTIVE << CAN_CS_CODE_SHIFT);
    }

    CAN_WriteReg(CAN_IMASK1_OFFSET, 0U);             /* interrupt mode enables it at the end of Init */
    CAN_WriteReg(CAN_IFLAG1_OFFSET, 0xFFFFFFFFUL);   /* drop stale flags */
}

CAN_StatusType CAN_Init(const CAN_ConfigType *config)
{
    CAN_BitTimingType timing;

    /* Everything that can be rejected is rejected before touching hardware. */
    if (!IsConfigValid(config) ||
        !CAN_CalcBitTiming(config->peClockHz, config->bitrate, &timing))
    {
        return CAN_INVALID_PARAM;
    }

    /* From here until success the driver accepts no TX and reads no RX MB.
     * IRQ 110 first: an ISR left running from an earlier Init must not touch the queue. */
    CAN_RxIrq_Stop();
    s_txCount = 0U;
    s_txPending = 0U;
    CAN_RxProcess_Init(0U, CAN_RX_MODE_POLLING);

    if (!EnableAndFreeze())
    {
        return CAN_TIMEOUT;
    }

    ConfigureModule((uint32_t)config->rxCount + config->txCount, &timing, config->loopback);
    InitRam();
    ConfigureMbs(config);

    /* Leave Freeze mode: the controller joins the bus from here on. */
    CAN_WriteReg(CAN_MCR_OFFSET, CAN_ReadReg(CAN_MCR_OFFSET) & ~CAN_MCR_HALT);
    if (!WaitMcr(CAN_MCR_FRZACK | CAN_MCR_NOTRDY, 0U))
    {
        return CAN_TIMEOUT;
    }

    /* Queue ready before any interrupt can fill it. */
    CAN_RxProcess_Init(config->rxCount, config->rxMode);
    s_txFirstMb = config->rxCount;
    s_txCount = config->txCount;

    if ((config->rxMode == CAN_RX_MODE_INTERRUPT) && (config->rxCount > 0U))
    {
        CAN_RxIrq_Start(config->rxCount);
    }

    return CAN_OK;
}

CAN_StatusType CAN_SendMessage(uint8_t txIndex, const uint8_t *data, uint8_t dlc)
{
    if ((txIndex >= s_txCount) || (dlc > CAN_MAX_DLC) || ((data == NULL) && (dlc > 0U)))
    {
        return CAN_INVALID_PARAM;
    }

    uint32_t mb = (uint32_t)s_txFirstMb + txIndex;
    uint32_t flag = 1UL << mb;

    /* IFLAG reports completion; the MB stays blocked until the flag is cleared. */
    if ((s_txPending & flag) != 0U)
    {
        if ((CAN_ReadReg(CAN_IFLAG1_OFFSET) & flag) == 0U)
        {
            return CAN_BUSY;
        }
        CAN_WriteReg(CAN_IFLAG1_OFFSET, flag);
    }

    uint32_t word[2] = { 0U, 0U };
    for (uint32_t i = 0U; i < dlc; i++)
    {
        word[i / 4U] |= (uint32_t)data[i] << (24U - (8U * (i % 4U)));
    }

    CAN_WriteReg(CAN_MB_OFFSET(mb, CAN_MB_ID), s_txId[txIndex] << CAN_ID_STD_SHIFT);
    CAN_WriteReg(CAN_MB_OFFSET(mb, CAN_MB_DATA0), word[0]);
    CAN_WriteReg(CAN_MB_OFFSET(mb, CAN_MB_DATA1), word[1]);
    /* Must be last: writing CODE starts the transmission request. */
    CAN_WriteReg(CAN_MB_OFFSET(mb, CAN_MB_CS),
                 (CAN_CODE_TX_DATA << CAN_CS_CODE_SHIFT) | ((uint32_t)dlc << CAN_CS_DLC_SHIFT));
    s_txPending |= flag;

    return CAN_OK;
}

CAN_ErrorStateType CAN_GetErrorState(void)
{
    uint32_t state = (CAN_ReadReg(CAN_ESR1_OFFSET) >> CAN_ESR1_FLTCONF_SHIFT) & CAN_ESR1_FLTCONF_MASK;

    if (state == 0U)
    {
        return CAN_ERROR_ACTIVE;
    }

    return (state == 1U) ? CAN_ERROR_PASSIVE : CAN_BUS_OFF;
}
