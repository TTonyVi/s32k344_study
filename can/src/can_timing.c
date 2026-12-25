#include "../private/can_timing.h"

#define CAN_MAX_BITRATE            1000000UL
#define CAN_TQ_MIN                 8U
#define CAN_TQ_MAX                 25U
#define CAN_PRESCALER_MAX          256U
#define CAN_SAMPLE_POINT_PERMILLE  800U   /* design choice: aim for 80 % */

bool CAN_CalcBitTiming(uint32_t peClockHz, uint32_t bitrate, CAN_BitTimingType *timing)
{
    if ((bitrate == 0U) || (bitrate > CAN_MAX_BITRATE) || ((peClockHz % bitrate) != 0U))
    {
        return false;
    }

    uint32_t clocksPerBit = peClockHz / bitrate;
    uint32_t bestError = UINT32_MAX;

    for (uint32_t tq = CAN_TQ_MAX; tq >= CAN_TQ_MIN; tq--)
    {
        uint32_t prescaler = clocksPerBit / tq;

        if (((clocksPerBit % tq) != 0U) || (prescaler == 0U) || (prescaler > CAN_PRESCALER_MAX))
        {
            continue;
        }

        for (uint32_t seg2 = 2U; seg2 <= 8U; seg2++)
        {
            /* RM Table 508: seg1 (prop + phase 1) limits for each seg2. */
            uint32_t seg1 = tq - 1U - seg2;   /* 1 TQ is the sync segment */
            uint32_t seg1Min = (seg2 == 2U) ? 5U : (seg2 + 1U);

            if ((seg1 < seg1Min) || (seg1 > (seg2 + 8U)))
            {
                continue;
            }

            uint32_t sample = (1000U * (1U + seg1)) / tq;
            uint32_t error = (sample > CAN_SAMPLE_POINT_PERMILLE)
                                 ? (sample - CAN_SAMPLE_POINT_PERMILLE)
                                 : (CAN_SAMPLE_POINT_PERMILLE - sample);

            if (error < bestError)
            {
                bestError = error;
                timing->prescaler = prescaler;
                timing->phaseSeg2 = seg2;
                timing->phaseSeg1 = seg2;
                timing->propSeg = seg1 - seg2;
                timing->rjw = (seg2 < 4U) ? seg2 : 4U;
            }
        }
    }

    return bestError != UINT32_MAX;
}
