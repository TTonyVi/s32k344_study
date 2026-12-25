#ifndef CAN_RX_H
#define CAN_RX_H

#include "can_types.h"
#include "can_rx_queue.h"

/* Maximum frames moved per CAN_RxProcess() call. Default: one full round. */
#ifndef CAN_RX_FRAME_BUDGET
#define CAN_RX_FRAME_BUDGET 32U
#endif

/*
 * Non-blocking read of one RX MB (0..31) of CAN0, polling mode only by convention:
 * in interrupt mode the ISR owns the RX MBs.
 * CAN_OK: a frame was copied to *message and the MB was serviced.
 */
CAN_StatusType CAN_ReceivePolling(uint8_t mbIndex, CAN_MessageType *message);

/* Number of reads that found OVERRUN (not the number of lost frames). */
uint32_t CAN_GetRxOverrunCount(void);

/*
 * Polling mode: moves frames from the RX MBs into the driver's queue, round-robin.
 * CAN_QUEUE_FULL: stopped because the queue is full; read frames, then call again.
 * CAN_OK:         at least one frame moved.
 * CAN_NO_DATA:    no MB had a frame.
 * CAN_ERROR:      the driver is in interrupt mode (the ISR fills the queue).
 */
CAN_StatusType CAN_RxProcess(void);

/*
 * Takes the oldest received frame from the driver's queue. Both modes.
 * The only way for the application to read frames: in interrupt mode it also
 * re-enables the RX interrupt that the ISR switched off when the queue was full.
 * CAN_OK: *message is valid. CAN_NO_DATA: queue empty. CAN_INVALID_PARAM: NULL.
 */
CAN_StatusType CAN_ReceiveMessage(CAN_MessageType *message);

#endif
