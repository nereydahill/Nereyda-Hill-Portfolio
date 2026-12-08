// Lab9Main.c
// Runs on MSPM0G3507
// Lab 9 ECE319K
// Your name
// Last Modified: July 19, 2025

#include <stdio.h>
#include <stdint.h>
#include <ti/devices/msp/msp.h>
#include "../inc/ST7735.h"
#include "../inc/Clock.h"
#include "../inc/LaunchPad.h"
#include "../inc/TExaS.h"
#include "../inc/Timer.h"
#include "../inc/ADC1.h"
#include "../inc/DAC.h"
#include "../inc/Arabic.h"
#include "SmallFont.h"
#include "LED.h"
#include "Switch.h"
#include "Sound.h"
#include "images/images.h"
#include "IceDungeon.h"
#include "Sprite.h"
#include "Player.h"
#include "UART.h"
#include "GrassDungeon.h"
#include "Battle.h"
#include "StatusBar.h"
#include "Menu.h"
// ****note to ECE319K students****
// the data sheet says the ADC does not work when clock is 80 MHz
// however, the ADC seems to work on my boards at 80 MHz
// I suggest you try 80MHz, but if it doesn't work, switch to 40MHz
void PLL_Init(void){ // set phase lock loop (PLL)
  // Clock_Init40MHz(); // run this line for 40MHz
  Clock_Init80MHz(0);   // run this line for 80MHz
}

uint8_t Flag_Move;
uint8_t Flag_Draw;
uint8_t Flag_Cursor; 

Arabic_t ArabicAlphabet[]={
alif,ayh,baa,daad,daal,dhaa,dhaal,faa,ghayh,haa,ha,jeem,kaaf,khaa,laam,meem,noon,qaaf,raa,saad,seen,sheen,ta,thaa,twe,waaw,yaa,zaa,space,dot,null
};
Arabic_t Hello[]={alif,baa,ha,raa,meem,null}; // hello
Arabic_t WeAreHonoredByYourPresence[]={alif,noon,waaw,ta,faa,raa,sheen,null}; // we are honored by your presence
int main0(void){ // main 0, demonstrate Arabic output
  Clock_Init80MHz(0);
  LaunchPad_Init();
  ST7735_InitR(INITR_REDTAB);
  ST7735_FillScreen(ST7735_WHITE);
  Arabic_SetCursor(0,15);
  Arabic_OutString(Hello);
  Arabic_SetCursor(0,31);
  Arabic_OutString(WeAreHonoredByYourPresence);
  Arabic_SetCursor(0,63);
  Arabic_OutString(ArabicAlphabet);
  while(1){
  }
}
uint32_t M=1;
uint32_t Random32(void){
  M = 1664525*M+1013904223;
  return M;
}
uint32_t Random(uint32_t n){
  return (Random32()>>16)%n;
}

uint32_t LastSwitch = 0xFFFFFFFF;   // last raw reading
uint32_t DebouncedSwitch = 0;       // stable debounced value

// games  engine runs at 30Hz
void TIMG12_IRQHandler(void){uint32_t pos,msg;
   uint32_t irq = TIMG12->CPU_INT.IIDX;// this will acknowledge
    
    
    GPIOB->DOUTTGL31_0 = GREEN; // toggle PB27 (minimally intrusive debugging)
    GPIOB->DOUTTGL31_0 = GREEN; // toggle PB27 (minimally intrusive debugging)
        // --- SWITCH DEBOUNCING HERE ---
    uint32_t raw = Switch_In();   // read your existing function

    // Detect falling edges (button press)
    if((raw == 0) && (LastSwitch != 0)){
        if((LastSwitch & 1) && !(raw & 1)){
            SelectPressed = 1;
        }
         if((LastSwitch & 2) && !(raw & 2)) { UpPressed = 1; }
         if((LastSwitch & 4) && !(raw & 4)) { DownPressed = 1; }
         if((LastSwitch & 8) && !(raw & 8)) { LeftPressed = 1; }
         if((LastSwitch & 16) && !(raw & 16)) { RightPressed = 1; }
    }
    LastSwitch = raw;
    // game engine goes here
    // 1) sample slide pot
    // 2) read input switches
    // 3) move sprites
    if(irq == 1){
      Flag_Move = 1;
      Flag_Draw = 1;
      Flag_Cursor = 1;
    // 4) start sounds
    // 5) set semaphore 
    // NO LCD OUTPUT IN INTERRUPT SERVICE ROUTINES
    GPIOB->DOUTTGL31_0 = GREEN; // toggle PB27 (minimally intrusive debugging)
  }
}

uint8_t TExaS_LaunchPadLogicPB27PB26(void){
  return (0x80|((GPIOB->DOUT31_0>>26)&0x03));
}

//Language logic
typedef enum {English, Spanish, Portuguese, French} Language_t;
Language_t myLanguage=English;
typedef enum {HELLO, GOODBYE, LANGUAGE} phrase_t;
const char Hello_English[] ="Hello";
const char Hello_Spanish[] ="\xADHola!";
const char Hello_Portuguese[] = "Ol\xA0";
const char Hello_French[] ="All\x83";
const char Goodbye_English[]="Goodbye";
const char Goodbye_Spanish[]="Adi\xA2s";
const char Goodbye_Portuguese[] = "Tchau";
const char Goodbye_French[] = "Au revoir";
const char Language_Portuguese[]="Portugu\x88s";
const char Language_French[]="Fran\x87" "ais";
const char *Phrases[3][4]={
  {Hello_English,Hello_Spanish,Hello_Portuguese,Hello_French},
  {Goodbye_English,Goodbye_Spanish,Goodbye_Portuguese,Goodbye_French},
  {Language_English,Language_Spanish,Language_Portuguese,Language_French}
};


// use main1 to observe special characters
int main1(void){ // main1
    char l;
  __disable_irq();
  PLL_Init(); // set bus speed
  LaunchPad_Init();
  ST7735_InitPrintf();
  ST7735_FillScreen(0x0000);            // set screen to black
  for(phrase_t myPhrase=HELLO; myPhrase<= GOODBYE; myPhrase++){
    for(Language_t myL=English; myL<= French; myL++){
         ST7735_OutString((char *)Phrases[LANGUAGE][myL]);
      ST7735_OutChar(' ');
         ST7735_OutString((char *)Phrases[myPhrase][myL]);
      ST7735_OutChar(13);
    }
  }
  Clock_Delay1ms(3000);
  ST7735_FillScreen(0x0000);       // set screen to black
  l = 128;
  while(1){
    Clock_Delay1ms(2000);
    for(int j=0; j < 3; j++){
      for(int i=0;i<16;i++){
        ST7735_SetCursor(7*j+0,i);
        ST7735_OutUDec(l);
        ST7735_OutChar(' ');
        ST7735_OutChar(' ');
        ST7735_SetCursor(7*j+4,i);
        ST7735_OutChar(l);
        l++;
      }
    }
  }
}

// use main3 to test switches and LEDs
int main3(void){ // main3
  __disable_irq();
  PLL_Init(); // set bus speed
  LaunchPad_Init();
  Switch_Init(); // initialize switches
  LED_Init(); // initialize LED
  UART_Init();        
  UART_OutString("Switch Test Running...\n");

    while(1){
        uint32_t s = Switch_In();

        UART_OutString("Switches: ");
        UART_OutUDec(s);
        UART_OutString("\n");

        Clock_Delay(800000); // ~10ms
    }
  
}
// use main4 to test sound outputs
int main4(void){ uint32_t last=0,now;
  __disable_irq();
  PLL_Init(); // set bus speed
  LaunchPad_Init();
  Switch_Init(); // initialize switches
  LED_Init(); // initialize LED
  DAC_Init();
  //EdgeTriggered_Init();
  Sound_Init();  // initialize sound
  TExaS_Init(ADC0,6,0); // ADC1 channel 6 is PB20, TExaS scope
  __enable_irq();
  while(1){
    now = Switch_In(); // one of your buttons
    if(now == 1){
      Sound_Heal(); // call one of your sounds
    }
      if(now == 2){
      Sound_Heal(); // call one of your sounds
    }
      if(now == 4){
      Sound_Attack(); // call one of your sounds
    }
      if(now == 8){
      Sound_Footstep(); // call one of your sounds
    }
  }
}
int main(void){
    PLL_Init();            // 80 MHz
    LaunchPad_Init();
    Switch_Init();
    UART_Init();
    Sound_Init();

    TimerG12_IntArm(80000000/30, 3); // 30 Hz, priority 3

    ST7735_InitPrintf();
    ST7735_FillScreen(ST7735_BLACK);

    CurrentGameState = STATE_MENU;
    static int frame = 0;
    static int animCounter = 0;

    DisableEdgeTrigInterrupts();
    DrawMainMenu();
    __enable_irq();

    while(1){

    // MAIN MENU
    if(CurrentGameState == STATE_MENU){
       uint32_t s = Switch_In();
        Sound_Stop();
         DisableEdgeTrigInterrupts();
        // read inputs ONLY
        if(s  == 2){// pointing to start button
            MenuIndex = 0;
        }
        if(s  == 4){ //pointing to settings button
            MenuIndex = 1;
            
        }

        if(s  == 1){ // hit select
            if(MenuIndex == 0){ // if you hit select button, and menu index is zero you were pointing to the start button and should init game
                CurrentGameState = STATE_GAME;
            } else { //triggered switch tp settings menu
                CurrentGameState = STATE_SETTINGS;
            }
            Clock_Delay1ms(200);
            SelectPressed = 0;
        }
}

    // SETTINGS MENU
    if(CurrentGameState == STATE_SETTINGS){
        Sound_Stop();
        DisableEdgeTrigInterrupts();
        uint32_t s = Switch_In();
        if(s  == 2){
            CursorIndex = 0;
        }
        if(s  == 4){
            CursorIndex = 1;
        }

        if(s  == 1){
            LangIndex = CursorIndex;
            CurrentGameState = STATE_MENU;
            Clock_Delay1ms(200);
            SelectPressed = 0;
        }
    }

    // GAME LOOP
    if(CurrentGameState == STATE_GAME){
        Sound_Dungeon_Theme();
        if(SelectPressed){
          SelectPressed = 0;
          LoadNextDungeon();
        }  
}
    if(Flag_Draw){
      Flag_Draw = 0;
        // Only clear on actual screen change
    if(CurrentGameState != PrevGameState){
        Draw_InitScreen();        // full clear
    }
    // Draw active screen
    if(CurrentGameState == STATE_MENU ){
        DrawMainMenu();           // this will redraw cursor changes
    }
    else if(CurrentGameState == STATE_SETTINGS){
        DrawSettingsMenu();
    }
    else if(CurrentGameState == STATE_GAME){
          DrawPlayer();     
          StatusBar_Draw();
          if(PrevGameState != STATE_GAME){
            SelectPressed = 0;
            EdgeTriggered_Init();
            ST7735_FillScreen(ST7735_BLACK);
            CurrentDungeon = DUNGEON_GRASS;
            DrawGrassDungeon();
            Player_Init();
            InitSprite(&Player, 40, 80, 16, 16, eevee_idle_grass, eevee_idle_grass);
            PlayerSprites_LoadForDungeon(DUNGEON_GRASS);
            PlaceBulbasaur();
        } else { 
          if(Flag_Move){
            Flag_Move = 0;
            Player_Update();     //update held buttons
            // TODO: collisions with Pokémon
        }
          if(SelectPressed){
            SelectPressed = 0;
            LoadNextDungeon();
       }
            // DRAWING (LCD OUTPUT)
        if(CurrentDungeon == DUNGEON_GRASS && CurrentGameState == STATE_GAME){
           animCounter++;
           if(animCounter >= 15){   // toggle every 15 draw frames → 30Hz/15 = 2Hz blink
               animCounter = 0;
               frame = 1 - frame;
           }

            for(int i = 0; i < bulbasaur_count; i++){
              if(Bulbasaur_Sprite[i].Alive){
                DrawSprite(&Bulbasaur_Sprite[i], frame);
            }
        }
    }

        if(CurrentDungeon == DUNGEON_ICE && CurrentGameState == STATE_GAME){
          animCounter++;
           if(animCounter >= 15){   // toggle every 15 draw frames → 30Hz/15 = 2Hz blink
               animCounter = 0;
               frame = 1 - frame;
           } 
          for(int i = 0; i < cubchoo_count; i++){
              if(Cubchoo_Sprite[i].Alive){
                DrawSprite(&Cubchoo_Sprite[i],frame);
            }
        }
              if(Beartic_Sprite.Alive){
                DrawSprite(&Beartic_Sprite,frame);
        }
}
          
            if(CurrentDungeon == DUNGEON_FIRE && CurrentGameState == STATE_GAME){
            animCounter++;
           if(animCounter >= 15){   // toggle every 15 draw frames → 30Hz/15 = 2Hz blink
               animCounter = 0;
               frame = 1 - frame;
           }
              for(int i = 0; i < tepig_count; i++){
                if(Tepig_Sprite[i].Alive){
                  DrawSprite(&Tepig_Sprite[i],frame);
            }
        }
  }
        
}


}

}
 PrevGameState = CurrentGameState;   // update last state

}

}