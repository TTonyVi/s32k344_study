#include <stddef.h>
#include "can_rx_queue.h"

static uint32_t NextIndex(uint32_t index)
{
    return (index + 1U) % CAN_RX_QUEUE_SIZE;
}

void CAN_RxQueue_Init(CAN_RxQueueType *queue)
{
    if (queue == NULL)
    {
        return;
    }

    atomic_init(&queue->head, 0U);
    atomic_init(&queue->tail, 0U);
}

bool CAN_RxQueue_IsFull(CAN_RxQueueType *queue)
{
    if (queue == NULL)
    {
        return true;
    }

    uint32_t head = atomic_load_explicit(&queue->head, memory_order_relaxed);
    uint32_t tail = atomic_load_explicit(&queue->tail, memory_order_acquire);

    return NextIndex(head) == tail;
}

bool CAN_RxQueue_Enqueue(CAN_RxQueueType *queue, const CAN_MessageType *message)
{
    if ((queue == NULL) || (message == NULL) || CAN_RxQueue_IsFull(queue))
    {
        return false;
    }

    uint32_t head = atomic_load_explicit(&queue->head, memory_order_relaxed);

    queue->buffer[head] = *message;
    /* Publish only after the frame is completely written. */
    atomic_store_explicit(&queue->head, NextIndex(head), memory_order_release);

    return true;
}

bool CAN_RxQueue_Dequeue(CAN_RxQueueType *queue, CAN_MessageType *message)
{
    if ((queue == NULL) || (message == NULL))
    {
        return false;
    }

    uint32_t tail = atomic_load_explicit(&queue->tail, memory_order_relaxed);
    uint32_t head = atomic_load_explicit(&queue->head, memory_order_acquire);

    if (head == tail)
    {
        return false;
    }

    *message = queue->buffer[tail];
    /* Free the slot only after the frame is copied out. */
    atomic_store_explicit(&queue->tail, NextIndex(tail), memory_order_release);

    return true;
}
