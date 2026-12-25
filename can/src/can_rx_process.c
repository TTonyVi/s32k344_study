#include <stddef.h>
#include "../private/can_rx_internal.h"

CAN_RxQueueType g_canRxQueue;

static uint8_t s_rxMbCount;
/* MB to check first on the next CAN_RxProcess() call (polling mode only). */
static uint8_t s_nextMb;
static CAN_RxModeType s_rxMode;

void CAN_RxProcess_Init(uint8_t rxMbCount, CAN_RxModeType mode)
{
    CAN_RxQueue_Init(&g_canRxQueue);
    s_rxMbCount = rxMbCount;
    s_nextMb = 0U;
    s_rxMode = mode;
}

CAN_StatusType CAN_RxProcess(void)
{
    /* In interrupt mode the ISR is the only producer and the only reader of the MBs. */
    if (s_rxMode != CAN_RX_MODE_POLLING)
    {
        return CAN_ERROR;
    }

    CAN_StatusType status = CAN_NO_DATA;
    CAN_MessageType message;
    uint8_t start = s_nextMb;
    uint8_t processed = 0U;

    /* At most one full round, at most CAN_RX_FRAME_BUDGET frames. */
    for (uint8_t i = 0U; (i < s_rxMbCount) && (processed < CAN_RX_FRAME_BUDGET); i++)
    {
        /* Check before touching an MB, so no frame is read without a place for it. */
        if (CAN_RxQueue_IsFull(&g_canRxQueue))
        {
            status = CAN_QUEUE_FULL;
            break;
        }

        uint8_t mb = (uint8_t)((start + i) % s_rxMbCount);

        if (CAN_ReceivePolling(mb, &message) != CAN_OK)
        {
            continue;
        }

        /* Cannot be full here: this function is the only producer. */
        (void)CAN_RxQueue_Enqueue(&g_canRxQueue, &message);

        processed++;
        status = CAN_OK;
        s_nextMb = (uint8_t)((mb + 1U) % s_rxMbCount);
    }

    return status;
}

CAN_StatusType CAN_ReceiveMessage(CAN_MessageType *message)
{
    if (message == NULL)
    {
        return CAN_INVALID_PARAM;
    }

    /* Agreed order: dequeue first (make room), then re-enable the interrupt. */
    bool received = CAN_RxQueue_Dequeue(&g_canRxQueue, message);

    if (s_rxMode == CAN_RX_MODE_INTERRUPT)
    {
        CAN_RxIrq_ResumeIfMasked();
    }

    return received ? CAN_OK : CAN_NO_DATA;
}
