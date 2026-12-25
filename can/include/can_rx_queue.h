#ifndef CAN_RX_QUEUE_H
#define CAN_RX_QUEUE_H

#include <stdbool.h>
#include <stdatomic.h>
#include "can_types.h"

/* One slot is kept empty, so the queue holds CAN_RX_QUEUE_SIZE - 1 frames. */
#ifndef CAN_RX_QUEUE_SIZE
#define CAN_RX_QUEUE_SIZE 8U
#endif

/* Single producer, single consumer. head: producer only. tail: consumer only. */
typedef struct
{
    CAN_MessageType  buffer[CAN_RX_QUEUE_SIZE];
    _Atomic uint32_t head;
    _Atomic uint32_t tail;
} CAN_RxQueueType;

/* Call before any producer or consumer runs. */
void CAN_RxQueue_Init(CAN_RxQueueType *queue);

/* Producer side. A NULL queue counts as full. */
bool CAN_RxQueue_IsFull(CAN_RxQueueType *queue);
bool CAN_RxQueue_Enqueue(CAN_RxQueueType *queue, const CAN_MessageType *message);

/* Consumer side. */
bool CAN_RxQueue_Dequeue(CAN_RxQueueType *queue, CAN_MessageType *message);

#endif
