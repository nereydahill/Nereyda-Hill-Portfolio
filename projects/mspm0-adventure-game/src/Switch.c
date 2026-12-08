/*
 * Switch.c
 *
 *  Created on: Nov 5, 2023
 *      Author:
 */
#include <ti/devices/msp/msp.h>
#include "../inc/LaunchPad.h"
#include "Player.h"
// LaunchPad.h defines all the indices into the PINCM table
// Initialize switch pins
void Switch_Init(void){
    IOMUX->SECCFG.PINCM[PA12INDEX] = 0x00040081; // Left  (PA12)
    IOMUX->SECCFG.PINCM[PA17INDEX] = 0x00040081; // Up    (PA17)
    IOMUX->SECCFG.PINCM[PB19INDEX] = 0x00040081; // Down  (PB19)
    IOMUX->SECCFG.PINCM[PB16INDEX] = 0x00040081; // Select (PB16)
    // // IOMUX->SECCFG.PINCM[PB17INDEX] = 0x00040081; // Back   (PB17)
    IOMUX->SECCFG.PINCM[PB13INDEX] = 0x00040081; // Right  (PB13)
}


uint32_t Switch_In(void){
    uint32_t b = GPIOB->DIN31_0;
    uint32_t a = GPIOA->DIN31_0;


    uint32_t select = (b >> 16) & 1;   // 1
    // // uint32_t back   = (b >> 17) & 1;   // PB17
    uint32_t up     = (a >> 17) & 1;   // 2
    uint32_t down   = (b >> 19) & 1;   // 4
    uint32_t left   = (a >> 12) & 1;   // 8
    uint32_t right  = (b >> 13) & 1;   // 16


    uint32_t d = 0;
    d |= (select << 0);
    // d |= (back   << 5); 32
    d |= (up     << 1);
    d |= (down   << 2);
    d |= (left   << 3);
    d |= (right  << 4);


    return d;
}

uint32_t Menu_Buttons(void){
    uint32_t a = GPIOA->DIN31_0;
    uint32_t b = GPIOB->DIN31_0;

    uint32_t m = 0;

    // UP = PA17
    if((a & (1<<17)) == 0) 
      m |= 2;

    // DOWN = PB19
    if((b & (1<<19)) == 0) 
      m |= 4;

    // SELECT = PA15
    if((a & (1<<15)) == 0)
     m |= 1;

    return m;
}



void EdgeTriggered_Init(void){
  //   POLARITY: rising edges  
  // PA12 rising → POLARITY15_0, bits for pin 12
  GPIOA->POLARITY15_0 |= (1 << (12*2));


  // PA17 rising → POLARITY31_16, pin 17 -> (17-16)
  GPIOA->POLARITY31_16 |= (1 << ((17-16)*2));


  // PB13 rising → POLARITY15_0, pin 13
  GPIOB->POLARITY15_0 |= (1 << (13*2));


  // PB16 rising → POLARITY31_16, pin 16 -> (16-16)
  GPIOB->POLARITY31_16 |= (1 << ((16-16)*2));


  // PB19 rising → POLARITY31_16, pin 19 -> (19-16)
  GPIOB->POLARITY31_16 |= (1 << ((19-16)*2));

  GPIOB->POLARITY31_16 |= (1 << ((17-16)*2));

  //CLEAR any pending flags  
  GPIOA->CPU_INT.ICLR = (1<<12) | (1<<17);
  GPIOB->CPU_INT.ICLR = (1<<13) | (1<<16) | (1<<19) | (1 << 17);

  //ARM the interrupts (IMASK)  
  GPIOA->CPU_INT.IMASK |= (1<<12) | (1<<17);
  GPIOB->CPU_INT.IMASK |= (1<<13) | (1<<16) | (1<<19)| (1 << 17);

  //   NVIC setup (Group1)  
  NVIC->IP[0]  = (NVIC->IP[0] & (~0x0000FF00)) | (2<<14); // priority
  NVIC->ISER[0] = 1 << 1; // enable GROUP1 interrupt
}

uint8_t SelectPressed = 0;
uint8_t UpPressed = 0;
uint8_t DownPressed = 0;
uint8_t LeftPressed = 0;
uint8_t RightPressed = 0;

uint8_t BackPressed = 0;

//Temporarily Disable any Edge-Triggered Interrupts for Main Menu (just want regular input swithces)
void DisableEdgeTrigInterrupts(void){
  GPIOA->CPU_INT.ICLR = (1<<12) | (1<<17);
  GPIOB->CPU_INT.ICLR = (1<<13) | (1<<16) | (1<<19) | (1 << 17);
}

void GROUP1_IRQHandler(void){
  uint32_t risA = GPIOA->CPU_INT.RIS;
  uint32_t risB = GPIOB->CPU_INT.RIS;


  // PA12 – LEFT
  if(risA & (1<<12)){
    GPIOA->CPU_INT.ICLR = (1<<12);
    Player_StartMove(3);  // left
  }

  // PA17 – UP
  if(risA & (1<<17)){
    GPIOA->CPU_INT.ICLR = (1<<17);
    Player_StartMove(1);  // up
  }


  // PB19 – DOWN
  if(risB & (1<<19)){
    GPIOB->CPU_INT.ICLR = (1<<19);
    Player_StartMove(2);  // down
  }

  // PB13 – RIGHT
  if(risB & (1<<13)){
    GPIOB->CPU_INT.ICLR = (1<<13);
    Player_StartMove(4);  // right
  }

  // PB16 – SELECT
  if(risB & (1<<16)){
    GPIOB->CPU_INT.ICLR = (1<<16);
    //SelectPressed = 1;   // you can handle this in main/game logic
  }

  //PB17 - BACK
  if(risB & (1<<17)){
    GPIOB->CPU_INT.ICLR = (1<<17);
    BackPressed = 1;  // or Player_StartMove(), or open a menu
}

}

