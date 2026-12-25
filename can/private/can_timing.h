/* Private. Bit timing in time quanta (TQ), limited to the CTRL1 ranges. */
#ifndef CAN_TIMING_H
#define CAN_TIMING_H

#include <stdbool.h>
#include <stdint.h>

typedef struct
{
    uint32_t prescaler;   /* 1..256 */
    uint32_t propSeg;     /* 1..8 */
    uint32_t phaseSeg1;   /* 2..8 */
    uint32_t phaseSeg2;   /* 2..8 */
    uint32_t rjw;         /* 1..4 */
} CAN_BitTimingType;

/* Returns false if the bitrate cannot be generated exactly. */
bool CAN_CalcBitTiming(uint32_t peClockHz, uint32_t bitrate, CAN_BitTimingType *timing);

#endif
