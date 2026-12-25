#ifndef CAN_TYPES_H
#define CAN_TYPES_H

#include <stdint.h>

#define CAN_MAX_DLC 8U   /* Classical CAN */

typedef struct
{
    uint32_t id;
    uint8_t  dlc;
    uint8_t  data[CAN_MAX_DLC];
} CAN_MessageType;

typedef enum
{
    CAN_OK,
    CAN_NO_DATA,
    CAN_QUEUE_FULL,
    CAN_BUSY,
    CAN_TIMEOUT,
    CAN_INVALID_PARAM,
    CAN_ERROR
} CAN_StatusType;

/* How received frames get from the RX MBs into the driver's queue. */
typedef enum
{
    CAN_RX_MODE_POLLING = 0,   /* default: the application calls CAN_RxProcess() */
    CAN_RX_MODE_INTERRUPT = 1  /* the FlexCAN0 MB interrupt (IRQ 110) fills the queue */
} CAN_RxModeType;

#endif
