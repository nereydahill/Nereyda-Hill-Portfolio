// Sound.h
// Runs on MSPM0
// Play sounds on 5-bit DAC.
// Your name
// July 19, 2025
#ifndef SOUND_H
#define SOUND_H
#include <stdint.h>


// initialize a 11kHz SysTick, however no sound should be started
// initialize any global variables
// Initialize the 5 bit DAC
// This is called once
void Sound_Init(void);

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
void Sound_Start(const uint16_t *pt, uint32_t count, uint8_t loop);

// following 8 functions do not output to the DAC
// they configure pointers/counters and initiate the sound by calling Sound_Start
// const unsigned char Attack_Sound[48516];
// const unsigned char Killed_Sound[48516];

void Sound_Shoot(void);
void Sound_Dungeon_Theme(void);
void Sound_Attack(void);
void Sound_Heal(void);
void Sound_Footstep(void);
void Sound_Stop(void);




#endif
