// File **********IRReceiver.h***********
// IR packet decoder for the main game board (target receivers -> mux -> PA14)
// ECE445L Fall 2026 final project
//
// Hardware: 16 TSOP38238 receivers go through the CD74HC4067 mux; the selected
// receiver's output reaches the MCU on PA14 (IR_MCU_IN). The TSOP output is
// active-low: LOW while 38 kHz carrier is present (a "mark"), HIGH otherwise.
//
// Packet (must match IRLed.c on the blaster), pulse-distance coding, MSB first:
//   leader mark 2400 us | leader space 600 us |
//   3 x [ mark 600 us | space 600 us (bit 0) or 1200 us (bit 1) ] |
//   stop mark 600 us
//   bits = 2-bit player ID, then 1 even-parity bit
// The stop mark is required: the length of the last space is only known when
// the next mark starts.
//
// Uses: PA14 GPIO edge interrupt (GROUP1 / GPIOA, both edges) and TIMG12 as a
// free-running 80 MHz timestamp (TimerG12_Init). Needs an 80 MHz bus clock.
// Do NOT call Clock_Init_HFXT_16_80MHz(1): enablePA14=1 turns PA14 into CLK_OUT.

#ifndef IR_RECEIVER_H
#define IR_RECEIVER_H

#include <stdint.h>

// Debug/test counters (watch in CCS Expressions)
extern volatile uint32_t IRReceiver_GoodPackets;  // frames that passed parity
extern volatile uint32_t IRReceiver_BadPackets;   // frames that failed parity
extern volatile uint32_t IRReceiver_Errors;       // timing errors (noise, partial frames)

// Configure PA14 as an input with edge interrupts and start TIMG12.
// priority 0 (highest) to 3. Interrupts are enabled by the caller (__enable_irq).
void IRReceiver_Init(uint32_t priority);

// Returns 1 and writes the player ID (0-3) if a new valid packet arrived since
// the last call; returns 0 otherwise. Each packet is reported once.
int IRReceiver_Get(uint8_t *playerId);

// Discard any half-received frame and any unread packet.
// Call right after Mux_Select() changes to a different target.
void IRReceiver_Flush(void);

#endif
