/*
 * CAN driver board test. APP_ROLE is set by the build configuration.
 *   LOOPBACK : one board, FlexCAN receives its own frames (no wiring).
 *   SENDER   : sends a simulated speed 0..200 km/h every 100 ms.
 *   RECEIVER : receives it.
 * LEDs: green toggles = OK, blue = speed > 150 km/h, red = problem.
 * Watch g_app in the debugger.
 * APP_RX_INTERRUPT: 1 = RX by interrupt (default), 0 = RX by polling (-DAPP_RX_INTERRUPT=0).
 */
#include "board.h"
#include "can.h"

#define APP_ROLE_LOOPBACK 0
#define APP_ROLE_SENDER   1
#define APP_ROLE_RECEIVER 2

#ifndef APP_ROLE
#error "Define APP_ROLE: 0 loopback, 1 sender, 2 receiver"
#endif

/* A number, not the enum: #if cannot see enum values. */
#ifndef APP_RX_INTERRUPT
#define APP_RX_INTERRUPT 1
#endif

#define ID_SPEED          0x100U
#define SEND_PERIOD_MS    100U
#define LOST_AFTER_MS     500U
#define SPEED_LIMIT_KMH   150U
#define SPEED_MAX_KMH     200U

typedef struct
{
    uint32_t initStep;      /* 1 clock failed, 2 CAN_Init failed, 3 running */
    CAN_StatusType initStatus;
    uint32_t txAccepted;
    uint32_t txBusy;
    uint32_t rxFrames;
    uint32_t overruns;
    CAN_ErrorStateType errorState;
    uint32_t speed;
} App_StatusType;

volatile App_StatusType g_app;

enum { CAN_TX_SPEED };

#if (APP_ROLE != APP_ROLE_SENDER)
static const CAN_RxFilterType s_rxFilters[] = { { ID_SPEED, 0x7FFU } };
#endif
#if (APP_ROLE != APP_ROLE_RECEIVER)
static const uint32_t s_txIds[] = { ID_SPEED };
#endif

static const CAN_ConfigType s_canConfig =
{
    .peClockHz = BOARD_CAN_PE_CLOCK_HZ,
    .bitrate = 500000U,
#if (APP_ROLE != APP_ROLE_SENDER)
    .rxFilters = s_rxFilters,
    .rxCount = 1U,
#endif
#if (APP_ROLE != APP_ROLE_RECEIVER)
    .txIds = s_txIds,
    .txCount = 1U,
#endif
    .loopback = (APP_ROLE == APP_ROLE_LOOPBACK),
    .rxMode = (APP_RX_INTERRUPT != 0) ? CAN_RX_MODE_INTERRUPT : CAN_RX_MODE_POLLING
};

static void Fail(uint32_t step)
{
    g_app.initStep = step;
    Board_LedSet(BOARD_LED_RED, true);
    for (;;)
    {
    }
}

int main(void)
{
    uint32_t sinceSend = 0U;
    uint32_t sinceGood = 0U;
    bool green = false;

    Board_LedInit();
    if (!Clock_Init())
    {
        Fail(1U);
    }
    Board_CanInit();
    g_app.initStatus = CAN_Init(&s_canConfig);
    if (g_app.initStatus != CAN_OK)
    {
        Fail(2U);
    }
    g_app.initStep = 3U;
    Board_TickInit();
    Board_InterruptsEnable();   /* after CAN_Init: the queue is ready for the ISR */

    for (;;)
    {
        bool good = false;

#if (APP_ROLE != APP_ROLE_SENDER)
        CAN_MessageType message;

#if (APP_RX_INTERRUPT == 0)
        (void)CAN_RxProcess();          /* interrupt mode: the ISR fills the queue */
#endif
        while (CAN_ReceiveMessage(&message) == CAN_OK)
        {
            if ((message.id == ID_SPEED) && (message.dlc == 1U))
            {
                g_app.speed = message.data[0];
                g_app.rxFrames++;
                good = true;
                Board_LedSet(BOARD_LED_BLUE, message.data[0] > SPEED_LIMIT_KMH);
            }
        }
#endif

        if (Board_TickElapsed())
        {
            sinceSend++;
            sinceGood++;
            g_app.errorState = CAN_GetErrorState();
            g_app.overruns = CAN_GetRxOverrunCount();
        }

#if (APP_ROLE != APP_ROLE_RECEIVER)
        if (sinceSend >= SEND_PERIOD_MS)
        {
            static uint8_t speed;

            sinceSend = 0U;
            if (CAN_SendMessage(CAN_TX_SPEED, &speed, 1U) == CAN_OK)
            {
                g_app.txAccepted++;
                speed = (uint8_t)((speed >= SPEED_MAX_KMH) ? 0U : (speed + 5U));
#if (APP_ROLE == APP_ROLE_SENDER)
                g_app.speed = speed;
                good = true;
                Board_LedSet(BOARD_LED_BLUE, speed > SPEED_LIMIT_KMH);
#endif
            }
            else
            {
                g_app.txBusy++;
            }
        }
#endif

        if (good)
        {
            sinceGood = 0U;
            green = !green;
            Board_LedSet(BOARD_LED_GREEN, green);
        }
        Board_LedSet(BOARD_LED_RED, (sinceGood > LOST_AFTER_MS) || (g_app.errorState == CAN_BUS_OFF));
    }
}
