#include <stdint.h>
#ifndef STATUS_BAR_H
#define STATUS_BAR_H


extern uint16_t PlayerHP;
extern uint16_t PlayerMaxHP;

extern uint16_t PlayerXP;
extern uint16_t PlayerMaxXP;
extern uint16_t Volume;
extern uint16_t MaxVolume;

void StatusBar_Init(void);
void StatusBar_SetHP(uint16_t hp);
void StatusBar_SetXP(uint16_t xp);
void StatusBar_SetVolume(uint16_t currentVolume);


void StatusBar_Draw(void);  // called once per frame
void VolumeBar_Draw(void); 
#endif
