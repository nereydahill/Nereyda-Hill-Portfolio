// Sound.c
// Runs on MSPM0
// Sound assets in sounds/sounds.h
// your name
// your data 
#include <stdint.h>
#include <ti/devices/msp/msp.h>
#include "Sound.h"
#include "sounds/sounds.h"
#include "../inc/Timer.h"
#include "../inc/DAC.h"

const uint16_t *SoundPt = 0;   // pointer to active sound
uint32_t SoundLength  = 0;    // total length
uint32_t SoundIndex   = 0;    // current index
uint8_t  LoopFlag     = 0;    // 1 = loop forever


void SysTick_IntArm(uint32_t period, uint32_t priority){
    SysTick->CTRL = 0;                  // disable SysTick
    SysTick->LOAD = period - 1;         // reload value
    SysTick->VAL  = 0;                  // clear current value
    SCB->SHP[1] = (SCB->SHP[1] & ~0xC0000000) | (priority << 30);
    SysTick->CTRL = 0x07;               // enable SysTick + IRQ (11 kHz)
}
// initialize a 11kHz SysTick, however no sound should be started
// initialize any global variables
// Initialize the 5-bit DAC
void Sound_Init(void){
    DAC_Init();          // 12-bit DAC
    SoundPt     = 0;
    SoundLength = 0;
    SoundIndex  = 0;
    LoopFlag    = 0;
    // Configure SysTick for 11 kHz
    uint32_t period = 7273; //80000000/11k
    SysTick_IntArm(period, 1);     // priority = 1 (low)
    SysTick->CTRL = 0x07;  // enable SysTick + interrupt
  
}
void SysTick_Handler(void){ // called at 11 kHz
//   // output one value to DAC if a sound is active
//     // output one value to DAC if a sound is active
 // If there is no sound active, skip output.
    if(SoundPt != 0){

        // read one sample
        uint16_t sample = SoundPt[SoundIndex];

        //output to dac
        DAC_Out(sample);  

        // move to next sample
        SoundIndex++;

        // end of sound reached
        if(SoundIndex >= SoundLength){

            if(LoopFlag == 1){
                // LOOP
                SoundIndex = 0;
            }
            else{
                // PLAY ONCE → STOP ENTIRE SOUND SYSTEM
                SysTick->CTRL = 0;     // disable SysTick
                SoundPt     = 0;
                SoundLength = 0;
                SoundIndex  = 0;
                LoopFlag    = 0;
            }
        }
    }

}
//******* Sound_Start ************
// This function does not output to the DAC. 
// Rather, it sets a pointer and counter, and then enables the SysTick interrupt.
// It starts the sound, and the SysTick ISR does the output
// feel free to change the parameters
// Sound should play once and stop
// Input: pt is a pointer to an array of DAC outputs
//        count is the length of the array
// Output: none
// special cases: as you wish to implement
void Sound_Start(const uint16_t *pt, uint32_t count, uint8_t loop){
    // always stop any previous sound
    SoundPt     = pt;
    SoundLength = count;
    SoundIndex  = 0;
    LoopFlag    = loop;
    SysTick->VAL = 0;
    SysTick->CTRL = 0X07;


}

void Sound_Stop(void){

    SoundPt     = 0;
    SoundLength = 0;
    SoundIndex  = 0;
    LoopFlag    = 0;
    SysTick->VAL = 0;
    SysTick->CTRL = 0X07;
}

// void Sound_Shoot(void){
// // write this
//   Sound_Start( shoot, 4080);
// }

void Sound_Dungeon_Theme(void){
    Sound_Start(Grass_Dungeon_Theme, 18912, 0);
}

void Sound_Footstep(void){
    Sound_Start(footstep, 4297, 0);
}

void Sound_Heal(void){
    Sound_Start(Heal, 24917, 0);
}

void Sound_Attack(void){
    Sound_Start(Attack, 18912, 0);
}