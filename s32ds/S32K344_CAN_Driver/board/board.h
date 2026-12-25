/* FRDM-A-S32K344: clock, pins, TJA1043 and RGB LED. Register level. */
#ifndef BOARD_H
#define BOARD_H

#include <stdbool.h>
#include <stdint.h>

#define BOARD_CAN_PE_CLOCK_HZ 16000000UL   /* FXOSC crystal */

typedef enum
{
    BOARD_LED_RED   = 29,   /* PTA29 */
    BOARD_LED_GREEN = 30,   /* PTA30 */
    BOARD_LED_BLUE  = 31    /* PTA31 */
} Board_LedType;

/* Starts FXOSC, feeds FlexCAN0..2 protocol engine from it, ungates FlexCAN0. */
bool Clock_Init(void);

void Board_LedInit(void);
void Board_LedSet(Board_LedType led, bool on);

/* PTA6 = CAN0_RX, PTA7 = CAN0_TX, TJA1043 EN (PTC21) and STB_N (PTC20) high. */
void Board_CanInit(void);

/* Millisecond tick by polling SysTick. Assumes a 48 MHz core (measured, not from a datasheet). */
void Board_TickInit(void);
bool Board_TickElapsed(void);

/* Global interrupt enable (PRIMASK = 0). startup.S starts with interrupts off (cpsid i). */
void Board_InterruptsEnable(void);

#endif
