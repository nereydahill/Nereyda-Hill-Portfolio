/*
 * Switch.h
 *
 *  Created on: Nov 5, 2023
 *      Author: jonat
 */

#ifndef SWITCH_H_
#define SWITCH_H_


extern uint8_t SelectPressed;
extern uint8_t LeftPressed;
extern uint8_t RightPressed;
extern uint8_t UpPressed;
extern uint8_t DownPressed;
extern uint8_t BackPressed;

uint32_t Menu_Buttons(void);

// initialize your switches
void Switch_Init(void);

// return current state of switches
uint32_t Switch_In(void);


void GROUP1_IRQHandler(void);
void EdgeTriggered_Init(void);
void DisableEdgeTrigInterrupts(void);


#endif /* SWITCH_H_ */
