/*
 * Host test of the driver on a small simulated FlexCAN (register level).
 * The simulation follows our reading of the RM; it does not replace a board test.
 * Build with -DCAN_HOST_TEST and all files of ../src (private headers: ../private).
 */
#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include "can.h"
#include "../private/can_regs.h"
#include "../private/can_rx_internal.h"
#include "../private/can_timing.h"

static uint32_t s_reg[0x3200U / 4U];
static uint32_t s_writes;
static bool s_noFreezeAck;
static bool s_noFreezeExit;
static bool s_irqEnabled;      /* simulated NVIC enable bit of IRQ 110 */
static bool s_inIsr;
static bool s_checkImaskCs;    /* main may write IMASK1 only with IRQ 110 disabled */

bool CAN_IrqIsEnabled(void) { return s_irqEnabled; }
void CAN_IrqEnable(void)    { s_irqEnabled = true; }
void CAN_IrqDisable(void)   { s_irqEnabled = false; }

static bool InFreeze(void)
{
    return (s_reg[0] & CAN_MCR_FRZACK) != 0U;
}

static void UpdateMcr(uint32_t value)
{
    value &= ~(CAN_MCR_NOTRDY | CAN_MCR_FRZACK | CAN_MCR_LPMACK);
    if ((value & CAN_MCR_MDIS) != 0U)
    {
        value |= CAN_MCR_LPMACK | CAN_MCR_NOTRDY;
    }
    else if (((value & (CAN_MCR_FRZ | CAN_MCR_HALT)) == (CAN_MCR_FRZ | CAN_MCR_HALT)) || s_noFreezeExit)
    {
        value |= CAN_MCR_NOTRDY | (s_noFreezeAck ? 0U : CAN_MCR_FRZACK);
    }
    s_reg[0] = value;
}

uint32_t CAN_ReadReg(uint32_t offset)
{
    return s_reg[offset / 4U];
}

void CAN_WriteReg(uint32_t offset, uint32_t value)
{
    s_writes++;
    if (offset == CAN_MCR_OFFSET)
    {
        UpdateMcr(value);
    }
    else if (offset == CAN_IFLAG1_OFFSET)
    {
        s_reg[offset / 4U] &= ~value;
    }
    else
    {
        if ((offset == CAN_IMASK1_OFFSET) && s_checkImaskCs && !s_inIsr)
        {
            assert(!s_irqEnabled);   /* critical section around the read-modify-write */
        }
        /* Timing and masks are writable in Freeze mode only. */
        assert(InFreeze() || ((offset != CAN_CTRL1_OFFSET) && (offset != CAN_CBT_OFFSET) &&
                              !((offset >= 0x880U) && (offset < 0xA00U))));
        s_reg[offset / 4U] = value;
    }
}

static uint32_t *Mb(uint32_t mb, uint32_t word)
{
    return &s_reg[CAN_MB_OFFSET(mb, word) / 4U];
}

static uint32_t Code(uint32_t mb)
{
    return (*Mb(mb, CAN_MB_CS) >> CAN_CS_CODE_SHIFT) & CAN_CS_CODE_MASK;
}

static void SimReset(void)
{
    memset(s_reg, 0xA5, sizeof(s_reg));   /* RAM is random after reset */
    memset(s_reg, 0, 0x80U);
    s_reg[0] = 0xD890000FUL;
    s_noFreezeAck = false;
    s_noFreezeExit = false;
    s_irqEnabled = false;
    s_checkImaskCs = false;
    s_writes = 0U;
}

/* What the NVIC does: the handler runs while a flag is set and its mask bit is set. */
static bool SimIrqRequested(void)
{
    return s_irqEnabled && ((s_reg[CAN_IFLAG1_OFFSET / 4U] & s_reg[CAN_IMASK1_OFFSET / 4U]) != 0U);
}

static void SimRunIsr(void)
{
    s_inIsr = true;
    FlexCAN0_1_IRQHandler();
    s_inIsr = false;
}

/* Runs the ISR until the request is gone (bounded, a busy MB keeps it pending). */
static void SimServiceIrq(void)
{
    for (uint32_t i = 0U; (i < 10U) && SimIrqRequested(); i++)
    {
        SimRunIsr();
    }
}

/* Delivers a frame to the first matching RX MB; one filter per ID in this test. */
static bool SimReceive(uint32_t id, uint8_t dlc, uint32_t word0, uint32_t word1)
{
    for (uint32_t mb = 0U; mb < 32U; mb++)
    {
        uint32_t code = Code(mb);
        uint32_t mask = s_reg[CAN_RXIMR_OFFSET(mb) / 4U];

        if (((code != CAN_CODE_RX_EMPTY) && (code != CAN_CODE_RX_FULL) && (code != CAN_CODE_RX_OVERRUN)) ||
            ((((id << 18) ^ *Mb(mb, CAN_MB_ID)) & mask) != 0U))
        {
            continue;
        }
        bool unread = (s_reg[CAN_IFLAG1_OFFSET / 4U] & (1UL << mb)) != 0U;
        code = unread ? CAN_CODE_RX_OVERRUN : CAN_CODE_RX_FULL;
        *Mb(mb, CAN_MB_CS) = (code << 24) | ((uint32_t)dlc << 16) | 0x1234U;
        *Mb(mb, CAN_MB_ID) = id << 18;
        *Mb(mb, CAN_MB_DATA0) = word0;
        *Mb(mb, CAN_MB_DATA1) = word1;
        s_reg[CAN_IFLAG1_OFFSET / 4U] |= 1UL << mb;
        return true;
    }
    return false;
}

static void SimTransmitDone(uint32_t mb)
{
    assert(Code(mb) == CAN_CODE_TX_DATA);
    *Mb(mb, CAN_MB_CS) = CAN_CODE_TX_INACTIVE << 24;
    s_reg[CAN_IFLAG1_OFFSET / 4U] |= 1UL << mb;
}

static const CAN_RxFilterType s_filters[] = { { 0x200U, 0x7FFU }, { 0x300U, 0x7F0U } };
static const uint32_t s_txIds[] = { 0x100U, 0x050U };   /* speed, warning */

static CAN_ConfigType Config(void)
{
    CAN_ConfigType config = { 40000000U, 500000U, s_filters, 2U, s_txIds, 2U, false, CAN_RX_MODE_POLLING };
    return config;
}

static void TestTiming(void)
{
    static const uint32_t clocks[] = { 8000000U, 16000000U, 40000000U, 60000000U, 80000000U };
    static const uint32_t rates[] = { 125000U, 250000U, 500000U, 1000000U };
    CAN_BitTimingType t;

    for (uint32_t c = 0U; c < 5U; c++)
    {
        for (uint32_t r = 0U; r < 4U; r++)
        {
            assert(CAN_CalcBitTiming(clocks[c], rates[r], &t));
            uint32_t tq = 1U + t.propSeg + t.phaseSeg1 + t.phaseSeg2;
            assert(clocks[c] == rates[r] * t.prescaler * tq);
            assert((tq >= 8U) && (tq <= 25U) && (t.prescaler >= 1U) && (t.prescaler <= 256U));
            assert((t.propSeg >= 1U) && (t.propSeg <= 8U));
            assert((t.phaseSeg1 >= 2U) && (t.phaseSeg1 <= 8U));
            assert((t.phaseSeg2 >= 2U) && (t.phaseSeg2 <= 8U));
            assert((t.rjw >= 1U) && (t.rjw <= 4U) && (t.rjw <= t.phaseSeg2));
        }
    }

    assert(CAN_CalcBitTiming(40000000U, 500000U, &t));
    assert((t.prescaler == 8U) && (t.propSeg == 5U) && (t.phaseSeg1 == 2U) && (t.phaseSeg2 == 2U));
    assert(!CAN_CalcBitTiming(40000000U, 300000U, &t));   /* not an integer division */
    assert(!CAN_CalcBitTiming(40000000U, 0U, &t));
    assert(!CAN_CalcBitTiming(40000000U, 2000000U, &t));
    assert(!CAN_CalcBitTiming(4000000U, 1000000U, &t));   /* fewer than 8 TQ */
    assert(!CAN_CalcBitTiming(0U, 500000U, &t));
}

static void TestInit(void)
{
    CAN_ConfigType config = Config();
    uint8_t data = 0U;

    SimReset();
    assert(CAN_Init(NULL) == CAN_INVALID_PARAM);
    config.bitrate = 300000U;
    assert(CAN_Init(&config) == CAN_INVALID_PARAM);
    config = Config();
    config.rxCount = 31U;                                 /* 33 MBs in total */
    assert(CAN_Init(&config) == CAN_INVALID_PARAM);
    config = Config();
    config.rxMode = (CAN_RxModeType)2;                    /* not a mode */
    assert(CAN_Init(&config) == CAN_INVALID_PARAM);
    assert(s_writes == 0U);                               /* hardware untouched */

    config = Config();
    s_noFreezeAck = true;
    assert(CAN_Init(&config) == CAN_TIMEOUT);
    SimReset();
    s_noFreezeExit = true;
    assert(CAN_Init(&config) == CAN_TIMEOUT);
    assert(CAN_SendMessage(0U, &data, 1U) == CAN_INVALID_PARAM);   /* not usable */
    assert(CAN_RxProcess() == CAN_NO_DATA);

    SimReset();
    assert(CAN_Init(&config) == CAN_OK);
    assert((s_reg[0] & CAN_MCR_MAXMB_MASK) == 3U);
    assert((s_reg[0] & (CAN_MCR_MDIS | CAN_MCR_HALT | CAN_MCR_RFEN | CAN_MCR_FDEN)) == 0U);
    assert(s_reg[CAN_CTRL1_OFFSET / 4U] == 0x07490004UL);  /* 40 MHz, 500 kbit/s */
    assert((s_reg[CAN_CTRL2_OFFSET / 4U] & CAN_CTRL2_WRMFRZ) == 0U);
    assert((Code(0U) == CAN_CODE_RX_EMPTY) && (Code(1U) == CAN_CODE_RX_EMPTY));
    assert((Code(2U) == CAN_CODE_TX_INACTIVE) && (Code(3U) == CAN_CODE_TX_INACTIVE));
    assert(Code(4U) == 0U);                               /* unused MB inactive */
    assert((s_reg[0] & CAN_MCR_SRXDIS) != 0U);
    assert((s_reg[CAN_IMASK1_OFFSET / 4U] == 0U) && !s_irqEnabled);   /* polling: no interrupt */

    SimReset();
    config.loopback = true;
    assert(CAN_Init(&config) == CAN_OK);
    assert((s_reg[0] & CAN_MCR_SRXDIS) == 0U);
    assert((s_reg[CAN_CTRL1_OFFSET / 4U] & CAN_CTRL1_LPB) != 0U);
}

static void TestReceive(void)
{
    CAN_ConfigType config = Config();
    CAN_MessageType m;
    uint32_t overruns = CAN_GetRxOverrunCount();

    SimReset();
    assert(CAN_Init(&config) == CAN_OK);
    assert(!SimReceive(0x201U, 1U, 0U, 0U));              /* exact filter */
    assert(SimReceive(0x200U, 8U, 0x01020304UL, 0x05060708UL));
    assert(SimReceive(0x305U, 15U, 0xAA000000UL, 0U));    /* masked filter, DLC > 8 */
    assert(CAN_RxProcess() == CAN_OK);
    assert(CAN_RxProcess() == CAN_NO_DATA);

    assert(CAN_ReceiveMessage(&m) == CAN_OK);
    assert((m.id == 0x200U) && (m.dlc == 8U));
    for (uint8_t i = 0U; i < 8U; i++)
    {
        assert(m.data[i] == i + 1U);
    }
    assert(CAN_ReceiveMessage(&m) == CAN_OK);
    assert((m.id == 0x305U) && (m.dlc == 8U) && (m.data[0] == 0xAAU));

    /* A, B, C before the driver reads: C is kept, one overrun is counted. */
    assert(SimReceive(0x200U, 1U, 0x0A000000UL, 0U));
    assert(SimReceive(0x200U, 1U, 0x0B000000UL, 0U));
    assert(SimReceive(0x200U, 1U, 0x0C000000UL, 0U));
    assert(CAN_RxProcess() == CAN_OK);
    assert((CAN_ReceiveMessage(&m) == CAN_OK) && (m.data[0] == 0x0CU));
    assert(CAN_ReceiveMessage(&m) == CAN_NO_DATA);
    assert(CAN_GetRxOverrunCount() == overruns + 1U);
}

static void TestInterrupt(void)
{
    CAN_ConfigType config = Config();
    CAN_MessageType m;
    const uint32_t queueCapacity = CAN_RX_QUEUE_SIZE - 1U;

    config.rxMode = CAN_RX_MODE_INTERRUPT;
    SimReset();
    assert(CAN_Init(&config) == CAN_OK);
    assert(s_irqEnabled);
    assert(s_reg[CAN_IMASK1_OFFSET / 4U] == 0x3UL);       /* RX MB0, MB1 only; TX MB2, MB3 not */
    assert(CAN_RxProcess() == CAN_ERROR);                  /* the ISR owns the RX MBs */
    s_checkImaskCs = true;

    /* One frame: the ISR moves it, the application reads it. */
    assert(SimReceive(0x200U, 1U, 0x11000000UL, 0U));
    assert(SimIrqRequested());
    SimServiceIrq();
    assert(!SimIrqRequested());
    assert((CAN_ReceiveMessage(&m) == CAN_OK) && (m.id == 0x200U) && (m.data[0] == 0x11U));
    assert(CAN_ReceiveMessage(&m) == CAN_NO_DATA);

    /* Two MBs pending in one entry: both served, lower MB first. */
    assert(SimReceive(0x305U, 1U, 0x22000000UL, 0U));     /* MB1 */
    assert(SimReceive(0x200U, 1U, 0x33000000UL, 0U));     /* MB0 */
    SimRunIsr();
    assert(!SimIrqRequested());
    assert((CAN_ReceiveMessage(&m) == CAN_OK) && (m.data[0] == 0x33U));
    assert((CAN_ReceiveMessage(&m) == CAN_OK) && (m.data[0] == 0x22U));

    /* BUSY: the ISR does not wait, the flag stays, a later entry reads it. */
    assert(SimReceive(0x200U, 1U, 0x44000000UL, 0U));
    *Mb(0U, CAN_MB_CS) |= CAN_CODE_BUSY_BIT << CAN_CS_CODE_SHIFT;
    SimRunIsr();
    assert(SimIrqRequested());                             /* still pending */
    assert(CAN_ReceiveMessage(&m) == CAN_NO_DATA);
    *Mb(0U, CAN_MB_CS) &= ~(CAN_CODE_BUSY_BIT << CAN_CS_CODE_SHIFT);
    SimServiceIrq();
    assert((CAN_ReceiveMessage(&m) == CAN_OK) && (m.data[0] == 0x44U));

    /* Fill the queue, frame by frame, as the bus would. */
    for (uint32_t i = 0U; i < queueCapacity; i++)
    {
        assert(SimReceive(0x200U, 1U, (uint32_t)i << 24, 0U));
        SimServiceIrq();
    }
    /* One more: the queue is full, so it stays in MB0 and the RX bits are masked. */
    assert(SimReceive(0x200U, 1U, 0x77000000UL, 0U));
    SimServiceIrq();
    assert((s_reg[CAN_IMASK1_OFFSET / 4U] & 0x3UL) == 0U);
    assert(!SimIrqRequested());                            /* no interrupt storm */
    assert((s_reg[CAN_IFLAG1_OFFSET / 4U] & 1UL) != 0U);   /* frame still in the MB */
    assert(Code(0U) == CAN_CODE_RX_FULL);
    assert(s_irqEnabled);

    /* Reading one frame re-enables the RX bits (inside the critical section,
     * checked by CAN_WriteReg); the waiting flag raises the interrupt at once. */
    assert((CAN_ReceiveMessage(&m) == CAN_OK) && (m.data[0] == 0U));
    assert(s_reg[CAN_IMASK1_OFFSET / 4U] == 0x3UL);
    assert(s_irqEnabled);                                  /* NVIC state restored */
    assert(SimIrqRequested());
    SimServiceIrq();

    /* Order kept: 1..6, then the frame that waited in the MB. */
    for (uint32_t i = 1U; i < queueCapacity; i++)
    {
        assert((CAN_ReceiveMessage(&m) == CAN_OK) && (m.data[0] == i));
    }
    assert((CAN_ReceiveMessage(&m) == CAN_OK) && (m.data[0] == 0x77U));
    assert(CAN_ReceiveMessage(&m) == CAN_NO_DATA);

    /* Re-init stops the interrupt before touching anything. */
    s_checkImaskCs = false;
    config.rxMode = CAN_RX_MODE_POLLING;
    assert(CAN_Init(&config) == CAN_OK);
    assert(!s_irqEnabled && (s_reg[CAN_IMASK1_OFFSET / 4U] == 0U));
    assert(CAN_RxProcess() == CAN_NO_DATA);
}

static void TestSend(void)
{
    CAN_ConfigType config = Config();
    const uint8_t data[5] = { 0x11U, 0x22U, 0x33U, 0x44U, 0x55U };

    SimReset();
    assert(CAN_Init(&config) == CAN_OK);
    assert(CAN_SendMessage(2U, data, 5U) == CAN_INVALID_PARAM);
    assert(CAN_SendMessage(0U, data, 9U) == CAN_INVALID_PARAM);
    assert(CAN_SendMessage(0U, NULL, 1U) == CAN_INVALID_PARAM);

    assert(CAN_SendMessage(0U, data, 5U) == CAN_OK);
    assert(*Mb(2U, CAN_MB_CS) == 0x0C050000UL);
    assert(*Mb(2U, CAN_MB_ID) == (0x100UL << 18));
    assert((*Mb(2U, CAN_MB_DATA0) == 0x11223344UL) && (*Mb(2U, CAN_MB_DATA1) == 0x55000000UL));

    /* Speed is stuck (no ACK): it is busy, the warning is not. */
    assert(CAN_SendMessage(0U, data, 1U) == CAN_BUSY);
    assert(*Mb(2U, CAN_MB_DATA1) == 0x55000000UL);        /* pending frame untouched */
    assert(CAN_SendMessage(1U, data, 1U) == CAN_OK);

    /* Finishing one message must not clear the flag of the other. */
    SimTransmitDone(2U);
    SimTransmitDone(3U);
    assert(CAN_SendMessage(0U, NULL, 0U) == CAN_OK);
    assert(CAN_SendMessage(0U, NULL, 0U) == CAN_BUSY);
    assert(CAN_SendMessage(1U, data, 1U) == CAN_OK);
}

static void TestErrorState(void)
{
    s_reg[CAN_ESR1_OFFSET / 4U] = 0x00U;
    assert(CAN_GetErrorState() == CAN_ERROR_ACTIVE);
    s_reg[CAN_ESR1_OFFSET / 4U] = 0x10U;
    assert(CAN_GetErrorState() == CAN_ERROR_PASSIVE);
    s_reg[CAN_ESR1_OFFSET / 4U] = 0x20U;
    assert(CAN_GetErrorState() == CAN_BUS_OFF);
    s_reg[CAN_ESR1_OFFSET / 4U] = 0x30U;
    assert(CAN_GetErrorState() == CAN_BUS_OFF);
}

int main(void)
{
    TestTiming();
    TestInit();
    TestReceive();
    TestInterrupt();
    TestSend();
    TestErrorState();
    puts("All CAN driver tests passed");
    return 0;
}
