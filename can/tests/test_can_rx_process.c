/*
 * Host test: CAN_ReceivePolling() is mocked. Build with -DCAN_RX_FRAME_BUDGET=2U
 * together with ../src/can_rx_queue.c and ../src/can_rx_process.c.
 */
#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include "../private/can_rx_internal.h"

#define TEST_MB_COUNT 4U

static bool s_full[TEST_MB_COUNT];
static unsigned s_resumeCalls;

/* Stub: the real one (can_receive.c) touches IMASK1 and the NVIC. */
void CAN_RxIrq_ResumeIfMasked(void)
{
    s_resumeCalls++;
}

CAN_StatusType CAN_ReceivePolling(uint8_t mbIndex, CAN_MessageType *message)
{
    if (!s_full[mbIndex])
    {
        return CAN_NO_DATA;
    }

    s_full[mbIndex] = false;
    message->id = mbIndex;   /* lets the test see which MB was read */
    message->dlc = 0U;
    return CAN_OK;
}

static void SetFull(bool mb0, bool mb1, bool mb2, bool mb3)
{
    s_full[0] = mb0;
    s_full[1] = mb1;
    s_full[2] = mb2;
    s_full[3] = mb3;
}

static void ExpectFrame(uint32_t mb)
{
    CAN_MessageType message;

    assert(CAN_RxQueue_Dequeue(&g_canRxQueue, &message));
    assert(message.id == mb);
}

static void ExpectEmpty(void)
{
    CAN_MessageType message;

    assert(!CAN_RxQueue_Dequeue(&g_canRxQueue, &message));
}

int main(void)
{
    /* Budget, then resume after the last MB read. */
    CAN_RxProcess_Init(TEST_MB_COUNT, CAN_RX_MODE_POLLING);
    SetFull(true, true, true, true);
    assert(CAN_RxProcess() == CAN_OK);
    ExpectFrame(0U); ExpectFrame(1U); ExpectEmpty();
    assert(CAN_RxProcess() == CAN_OK);
    ExpectFrame(2U); ExpectFrame(3U); ExpectEmpty();

    /* Empty MBs are skipped and the scan wraps from 3 to 0. */
    CAN_RxProcess_Init(TEST_MB_COUNT, CAN_RX_MODE_POLLING);
    SetFull(true, false, false, false);
    assert(CAN_RxProcess() == CAN_OK);           /* next = 1 */
    ExpectFrame(0U);
    SetFull(true, false, false, true);
    assert(CAN_RxProcess() == CAN_OK);
    ExpectFrame(3U); ExpectFrame(0U); ExpectEmpty();

    /* Nothing to read. */
    CAN_RxProcess_Init(TEST_MB_COUNT, CAN_RX_MODE_POLLING);
    SetFull(false, false, false, false);
    assert(CAN_RxProcess() == CAN_NO_DATA);
    ExpectEmpty();

    /* One free slot: MB1 must stay untouched and be read first later. */
    CAN_RxProcess_Init(TEST_MB_COUNT, CAN_RX_MODE_POLLING);
    CAN_MessageType filler = { .id = 100U, .dlc = 0U };
    for (uint32_t i = 0U; i < (CAN_RX_QUEUE_SIZE - 2U); i++)
    {
        assert(CAN_RxQueue_Enqueue(&g_canRxQueue, &filler));
    }
    SetFull(true, true, false, false);
    assert(CAN_RxProcess() == CAN_QUEUE_FULL);
    assert(!s_full[0] && s_full[1]);
    for (uint32_t i = 0U; i < (CAN_RX_QUEUE_SIZE - 2U); i++)
    {
        ExpectFrame(100U);
    }
    ExpectFrame(0U); ExpectEmpty();
    assert(CAN_RxProcess() == CAN_OK);
    ExpectFrame(1U); ExpectEmpty();

    /* Public read: works in polling mode, never touches the interrupt. */
    CAN_MessageType message;
    assert(CAN_ReceiveMessage(NULL) == CAN_INVALID_PARAM);
    assert(CAN_ReceiveMessage(&message) == CAN_NO_DATA);
    SetFull(false, false, true, false);
    assert(CAN_RxProcess() == CAN_OK);
    assert((CAN_ReceiveMessage(&message) == CAN_OK) && (message.id == 2U));
    assert(s_resumeCalls == 0U);

    /* Interrupt mode: CAN_RxProcess() is refused and reads no MB;
     * CAN_ReceiveMessage() asks to re-enable the interrupt after each read. */
    CAN_RxProcess_Init(TEST_MB_COUNT, CAN_RX_MODE_INTERRUPT);
    SetFull(true, false, false, false);
    assert(CAN_RxProcess() == CAN_ERROR);
    assert(s_full[0]);
    assert(CAN_ReceiveMessage(&message) == CAN_NO_DATA);
    assert(s_resumeCalls == 1U);

    puts("All CAN_RxProcess tests passed");
    return 0;
}
