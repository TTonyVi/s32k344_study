/*
 * RX at MB level: reading one RX MB, and the MB interrupt (IRQ 110).
 * CAN_Init() must have succeeded.
 */
#include <stddef.h>
#include "../private/can_rx_internal.h"
#include "../private/can_regs.h"

#define CAN_MB_LIMIT            32U   /* only IFLAG1/IMASK1 are handled */
/* Bound for the BUSY wait. Arbitrary value, not derived from the RM. */
#define CAN_BUSY_RETRY_LIMIT    1000U

/* Single writer: whoever services the RX MBs (main in polling mode, ISR in interrupt mode).
 * volatile: the application reads it from main while the ISR may increment it. */
static volatile uint32_t s_rxOverrunCount;

/* IMASK1 bits of the RX MBs (bit n = MB n). Written by CAN_RxIrq_Start/Stop only,
 * while IRQ 110 is disabled; read-only for the ISR. 0 = interrupt mode not running. */
static uint32_t s_rxMbMask;

uint32_t CAN_GetRxOverrunCount(void)
{
    return s_rxOverrunCount;
}

static uint32_t GetCode(uint32_t cs)
{
    return (cs >> CAN_CS_CODE_SHIFT) & CAN_CS_CODE_MASK;
}

CAN_StatusType CAN_ReadRxMb(uint8_t mbIndex, CAN_MessageType *message, bool waitBusy)
{
    uint32_t flag = 1UL << mbIndex;

    /* Poll IFLAG, never the CODE field (RM 73.3.4). */
    if ((CAN_ReadReg(CAN_IFLAG1_OFFSET) & flag) == 0U)
    {
        return CAN_NO_DATA;
    }

    /* Reading CS locks the MB, except while BUSY = 1 (RM 73.3.7.3). */
    uint32_t cs = CAN_ReadReg(CAN_MB_OFFSET(mbIndex, CAN_MB_CS));
    uint32_t retry = 0U;

    while ((GetCode(cs) & CAN_CODE_BUSY_BIT) != 0U)
    {
        if (!waitBusy)
        {
            return CAN_BUSY;    /* not locked, flag stays set: read again later */
        }
        if (++retry >= CAN_BUSY_RETRY_LIMIT)
        {
            return CAN_ERROR;   /* flag stays set, so it is retried later */
        }
        cs = CAN_ReadReg(CAN_MB_OFFSET(mbIndex, CAN_MB_CS));
    }

    uint32_t code = GetCode(cs);
    CAN_StatusType status = CAN_ERROR;

    if ((code == CAN_CODE_RX_FULL) || (code == CAN_CODE_RX_OVERRUN))
    {
        if (code == CAN_CODE_RX_OVERRUN)
        {
            s_rxOverrunCount++;
        }

        uint32_t idWord = CAN_ReadReg(CAN_MB_OFFSET(mbIndex, CAN_MB_ID));
        uint32_t word0 = CAN_ReadReg(CAN_MB_OFFSET(mbIndex, CAN_MB_DATA0));
        uint32_t word1 = CAN_ReadReg(CAN_MB_OFFSET(mbIndex, CAN_MB_DATA1));
        uint32_t dlc = (cs >> CAN_CS_DLC_SHIFT) & CAN_CS_DLC_MASK;

        message->id = (idWord >> CAN_ID_STD_SHIFT) & CAN_ID_STD_MASK;
        message->dlc = (uint8_t)((dlc > CAN_MAX_DLC) ? CAN_MAX_DLC : dlc);

        /* The MB is big endian: byte 0 is in bits 31..24. */
        for (uint32_t i = 0U; i < 4U; i++)
        {
            uint32_t shift = 24U - (8U * i);

            message->data[i] = (uint8_t)(word0 >> shift);
            message->data[i + 4U] = (uint8_t)(word1 >> shift);
        }

        status = CAN_OK;
    }

    /* Order matters: clear the flag first, then unlock. */
    CAN_WriteReg(CAN_IFLAG1_OFFSET, flag);   /* only this bit: write 1 to clear */
    (void)CAN_ReadReg(CAN_TIMER_OFFSET);     /* reading TIMER unlocks the MB */

    return status;
}

CAN_StatusType CAN_ReceivePolling(uint8_t mbIndex, CAN_MessageType *message)
{
    if ((message == NULL) || (mbIndex >= CAN_MB_LIMIT))
    {
        return CAN_INVALID_PARAM;
    }

    return CAN_ReadRxMb(mbIndex, message, true);
}

/* ---- Interrupt mode ---------------------------------------------------- */

void CAN_RxIrq_Stop(void)
{
    CAN_IrqDisable();
    s_rxMbMask = 0U;
}

void CAN_RxIrq_Start(uint8_t rxMbCount)
{
    /* rxMbCount <= 32 is checked by CAN_Init(); 1 << 32 is undefined in C. */
    s_rxMbMask = (rxMbCount >= CAN_MB_LIMIT) ? 0xFFFFFFFFUL : ((1UL << rxMbCount) - 1U);

    /* Agreed order: queue ready (done by the caller) -> NVIC -> IMASK1.
     * Frames that arrived since Freeze exit have IFLAG set: the ISR runs at once. */
    CAN_IrqEnable();
    CAN_WriteReg(CAN_IMASK1_OFFSET, CAN_ReadReg(CAN_IMASK1_OFFSET) | s_rxMbMask);
}

void CAN_RxIrq_ResumeIfMasked(void)
{
    /* Masked <=> all RX bits are 0: only the ISR clears them, all at once.
     * Reading without protection is safe: main is the only one that sets them. */
    if ((s_rxMbMask == 0U) || ((CAN_ReadReg(CAN_IMASK1_OFFSET) & s_rxMbMask) != 0U))
    {
        return;
    }

    /* IMASK1 is a plain read/write register: the ISR must not run between our
     * read and write, or its update is lost. Block only this IRQ, not all interrupts. */
    bool wasEnabled = CAN_IrqIsEnabled();

    CAN_IrqDisable();
    CAN_WriteReg(CAN_IMASK1_OFFSET, CAN_ReadReg(CAN_IMASK1_OFFSET) | s_rxMbMask);
    if (wasEnabled)
    {
        /* If a flag is still set, the request is raised now and the ISR runs. */
        CAN_IrqEnable();
    }
}

void FlexCAN0_1_IRQHandler(void)
{
    /* Snapshot once; each MB gives at most one frame per entry, lowest MB first.
     * No budget is needed: the scan is never cut short, so no MB starves. */
    uint32_t pending = CAN_ReadReg(CAN_IFLAG1_OFFSET) & CAN_ReadReg(CAN_IMASK1_OFFSET) & s_rxMbMask;

    for (uint8_t mb = 0U; pending != 0U; mb++, pending >>= 1)
    {
        if ((pending & 1U) == 0U)
        {
            continue;
        }

        /* No place for a frame: leave it in the MB and stop the requests, or this
         * level interrupt would re-enter forever and main could never dequeue. */
        if (CAN_RxQueue_IsFull(&g_canRxQueue))
        {
            CAN_WriteReg(CAN_IMASK1_OFFSET, CAN_ReadReg(CAN_IMASK1_OFFSET) & ~s_rxMbMask);
            break;
        }

        CAN_MessageType message;

        /* CAN_BUSY: skip, the flag stays and brings the ISR back. No waiting here. */
        if (CAN_ReadRxMb(mb, &message, false) == CAN_OK)
        {
            (void)CAN_RxQueue_Enqueue(&g_canRxQueue, &message);   /* not full: checked above */
        }
    }
}
