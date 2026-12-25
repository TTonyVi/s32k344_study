/* Public API: CAN0, classical CAN, standard (11-bit) IDs, RX by polling or interrupt. */
#ifndef CAN_H
#define CAN_H

#include <stdbool.h>
#include "can_types.h"
#include "can_rx.h"

/* RX filters and TX messages together; one message buffer (MB) each. */
#define CAN_MB_TOTAL_MAX 32U

typedef struct
{
    uint32_t id;
    uint32_t mask;   /* bit = 1: this ID bit must match */
} CAN_RxFilterType;

typedef struct
{
    uint32_t                peClockHz;   /* actual FlexCAN protocol engine clock */
    uint32_t                bitrate;     /* bit/s, up to 1 Mbit/s */
    const CAN_RxFilterType *rxFilters;
    uint8_t                 rxCount;
    const uint32_t         *txIds;       /* index = logical TX message */
    uint8_t                 txCount;
    bool                    loopback;    /* internal self test: pins not used, no ACK needed */
    CAN_RxModeType          rxMode;      /* 0 (not set) = polling, as before */
} CAN_ConfigType;

typedef enum
{
    CAN_ERROR_ACTIVE,    /* normal */
    CAN_ERROR_PASSIVE,
    CAN_BUS_OFF
} CAN_ErrorStateType;

/*
 * Clocks, pins and the transceiver must be set up before this call.
 * CAN_INVALID_PARAM: bad config, or the bitrate cannot be generated exactly;
 *                    hardware not touched.
 * CAN_TIMEOUT:       the controller did not acknowledge; driver not usable.
 */
CAN_StatusType CAN_Init(const CAN_ConfigType *config);

/*
 * Non-blocking.
 * CAN_OK:   the request was accepted. The frame is not necessarily sent yet.
 * CAN_BUSY: the previous frame of this TX message is still waiting.
 */
CAN_StatusType CAN_SendMessage(uint8_t txIndex, const uint8_t *data, uint8_t dlc);

/* Call only after CAN_Init() returned CAN_OK. */
CAN_ErrorStateType CAN_GetErrorState(void);

#endif
