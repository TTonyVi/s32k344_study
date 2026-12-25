/* Private. Shared by the RX source files of the driver and by the host tests. */
#ifndef CAN_RX_INTERNAL_H
#define CAN_RX_INTERNAL_H

#include <stdbool.h>
#include "can_rx.h"

/* can_rx_process.c ------------------------------------------------------- */

/* The one RX queue. Producer: CAN_RxProcess() (polling) or the ISR (interrupt). */
extern CAN_RxQueueType g_canRxQueue;

/* Called by CAN_Init(). RX MBs are 0..rxMbCount-1. Empties the queue. */
void CAN_RxProcess_Init(uint8_t rxMbCount, CAN_RxModeType mode);

/* can_receive.c ---------------------------------------------------------- */

/*
 * Services one RX MB (RM 73.3.4 order: CS, ID/data, clear IFLAG, read TIMER).
 * waitBusy = false (ISR): returns CAN_BUSY at once if FlexCAN is still writing
 * the MB; the MB is not locked then and its IFLAG stays set.
 */
CAN_StatusType CAN_ReadRxMb(uint8_t mbIndex, CAN_MessageType *message, bool waitBusy);

/* Interrupt mode, called by CAN_Init() after the queue is ready: NVIC, then IMASK1. */
void CAN_RxIrq_Start(uint8_t rxMbCount);

/* Disables IRQ 110 in the NVIC. Safe before the module is clocked. */
void CAN_RxIrq_Stop(void);

/* Called by CAN_ReceiveMessage() after a dequeue: re-enables the RX MB bits of IMASK1
 * if the ISR switched them off. Main context only. */
void CAN_RxIrq_ResumeIfMasked(void);

/* Vector table entry for IRQ 110 (FlexCAN0 MB 0..31). Not for the application. */
void FlexCAN0_1_IRQHandler(void);

#endif
