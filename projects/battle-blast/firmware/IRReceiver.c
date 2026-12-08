// File **********IRReceiver.c***********
// IR packet decoder for the main game board. See IRReceiver.h for the protocol.
// ECE445L Fall 2026 final project

#include <stdint.h>
#include <ti/devices/msp/msp.h>
#include "../inc/LaunchPad.h"
#include "../inc/Timer.h"
#include "IRReceiver.h"

#define IR_PIN        (1U << 14)          // PA14 = IR_MCU_IN
#define CYC(us)       ((us) * 80U)        // microseconds -> 80 MHz bus cycles

// Accept windows (bus cycles). The TSOP shortens bursts when the signal is weak,
// and the time cut from a burst is added to the gap after it. So bits are decoded
// from burst + gap (the "period"), which stays nearly constant, not from the gap alone.
#define LEADER_MIN    CYC(1500)           // leader burst, nominal 2400 us
#define LEADER_MAX    CYC(3200)
#define LEADER_PERIOD_MIN CYC(2400)       // leader burst + gap, nominal 2400 + 600 = 3000 us
#define LEADER_PERIOD_MAX CYC(3600)
#define MARK_MIN      CYC(200)            // bit/stop burst, nominal 600 us; shorter = noise
#define MARK_MAX      CYC(1000)
#define PERIOD_MIN    CYC(900)            // bit burst + gap: nominal 1200 us (bit 0) or 1800 us (bit 1)
#define PERIOD_SPLIT  CYC(1500)           // halfway: above = 1, at or below = 0
#define PERIOD_MAX    CYC(2100)
#define NUM_BITS      3U                  // 2 ID bits + 1 parity bit

enum { ST_IDLE, ST_LEADER_MARK, ST_LEADER_SPACE, ST_BIT_MARK, ST_BIT_SPACE };

volatile uint32_t IRReceiver_GoodPackets;
volatile uint32_t IRReceiver_BadPackets;
volatile uint32_t IRReceiver_Errors;
volatile uint32_t IRReceiver_DebugUs[32];   // [watch] pulse/gap lengths in us; bit 31 set = burst (IR seen)
volatile uint32_t IRReceiver_DebugN;        // [watch/edit] set to 0 in the debugger to record again

static uint32_t LastEdge;                 // TIMG12 count at the previous edge
static uint8_t  State;
static uint32_t LastMark;                 // length of the most recent accepted burst (bus cycles)
static uint8_t  NBits;
static uint8_t  Bits;
static volatile uint8_t NewPacket;        // 1 = Packet not read yet
static volatile uint8_t Packet;           // player ID 0-3

void IRReceiver_Init(uint32_t priority){
  // LaunchPad_Init() must already have powered GPIOA.
  TimerG12_Init();                                   // free-running down counter, 80 MHz
  IOMUX->SECCFG.PINCM[PA14INDEX] = 0x00060081U;      // GPIO input, pull-up (bus idles high while the mux switches)
  GPIOA->DOECLR31_0 = IR_PIN;
  GPIOA->POLARITY15_0 = (GPIOA->POLARITY15_0 & ~(3U << 28)) | (3U << 28); // DIO14: both edges
  IRReceiver_Flush();
  IRReceiver_GoodPackets = IRReceiver_BadPackets = IRReceiver_Errors = 0;
  GPIOA->CPU_INT.ICLR  = IR_PIN;
  GPIOA->CPU_INT.IMASK |= IR_PIN;
  NVIC->IP[0] = (NVIC->IP[0] & ~0x0000FF00U) | ((priority & 3U) << 14); // GROUP1 is IRQ 1
  NVIC->ISER[0] = 1U << 1;
}

void IRReceiver_Flush(void){
  uint32_t sr = __get_PRIMASK();
  __disable_irq();
  State = ST_IDLE;
  NBits = 0;
  Bits = 0;
  NewPacket = 0;
  __set_PRIMASK(sr);
}

int IRReceiver_Get(uint8_t *playerId){
  int got = 0;
  uint32_t sr = __get_PRIMASK();
  __disable_irq();
  if(NewPacket){
    *playerId = Packet;
    NewPacket = 0;
    got = 1;
  }
  __set_PRIMASK(sr);
  return got;
}

static void FrameDone(void){
  uint8_t id = (Bits >> 1) & 0x03U;
  uint8_t parity = Bits & 0x01U;
  uint8_t even = ((id >> 1) ^ id) & 0x01U;          // XOR of the two ID bits, same as EvenParity() in IRLed.c
  if(parity == even){
    Packet = id;
    NewPacket = 1;
    IRReceiver_GoodPackets++;
  }else{
    IRReceiver_BadPackets++;
  }
  State = ST_IDLE;
}

// A falling edge (mark starts) ends a space; a rising edge (mark ends) ends a mark.
// Any timing that does not fit restarts the decoder, so it resyncs on the next leader.
static void Edge(uint32_t dt, uint32_t pinHigh){
  if(pinHigh == 0U){                                 // ---- falling edge: a space just ended
    switch(State){
      case ST_LEADER_SPACE: {
        uint32_t period = LastMark + dt;             // leader burst + leader gap
        if(period >= LEADER_PERIOD_MIN && period <= LEADER_PERIOD_MAX){ State = ST_BIT_MARK; return; }
        break;
      }
      case ST_BIT_SPACE: {
        uint32_t period = LastMark + dt;             // bit burst + gap: ~1200 us = 0, ~1800 us = 1
        if(period >= PERIOD_MIN && period <= PERIOD_MAX){
          Bits = (Bits << 1) | (period > PERIOD_SPLIT ? 1U : 0U);
          NBits++;
          State = ST_BIT_MARK;                       // next data mark, or the stop mark
          return;
        }
        break;
      }
      default:                                       // idle, or edge out of sequence
        break;
    }
    if(State != ST_IDLE) IRReceiver_Errors++;
    State = ST_LEADER_MARK;                          // treat this mark as a possible leader
    NBits = 0;
    Bits = 0;
  }else{                                             // ---- rising edge: a mark just ended
    switch(State){
      case ST_LEADER_MARK:
        if(dt >= LEADER_MIN && dt <= LEADER_MAX){ LastMark = dt; State = ST_LEADER_SPACE; return; }
        break;
      case ST_BIT_MARK:
        if(dt >= MARK_MIN && dt <= MARK_MAX){
          if(NBits == NUM_BITS){ FrameDone(); return; }  // this was the stop mark
          LastMark = dt;
          State = ST_BIT_SPACE;
          return;
        }
        break;
      default:
        break;
    }
    if(State != ST_IDLE) IRReceiver_Errors++;
    State = ST_IDLE;
  }
}

// GPIOA edge interrupts arrive through GROUP1. If another module later needs a
// GPIOA/GPIOB edge interrupt, it must share this handler.
void GROUP1_IRQHandler(void){
  if(GPIOA->CPU_INT.RIS & IR_PIN){
    uint32_t now = TIMG12->COUNTERREGS.CTR;          // down counter
    uint32_t pinHigh = GPIOA->DIN31_0 & IR_PIN;
    GPIOA->CPU_INT.ICLR = IR_PIN;
    uint32_t dt = LastEdge - now;                    // unsigned subtraction handles wrap
    if(IRReceiver_DebugN < 32U){                     // debug: record the first 32 edges
      IRReceiver_DebugUs[IRReceiver_DebugN++] = (dt / 80U) | (pinHigh ? 0x80000000U : 0U);
    }
    Edge(dt, pinHigh);
    LastEdge = now;
  }
}
