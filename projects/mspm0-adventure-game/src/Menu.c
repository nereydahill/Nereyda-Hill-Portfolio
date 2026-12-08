#include <stdio.h>
#include <stdint.h>
#include <ti/devices/msp/msp.h>
#include "../inc/ST7735.h"
#include "../inc/Clock.h"
#include "../inc/LaunchPad.h"
#include "../inc/TExaS.h"
#include "../inc/Timer.h"
#include "SmallFont.h"
#include "LED.h"
#include "Switch.h"
#include "IceDungeon.h"
#include "Sprite.h"
#include "Player.h"
#include "GrassDungeon.h"
#include "Battle.h"
#include "StatusBar.h"
#include "Menu.h"

GameState_t CurrentGameState = STATE_MENU;
GameState_t PrevGameState;

const char Title_English[] = "Pok\x82mon Mystery Dungeon";
const char Title_Spanish[] = "Pok\x82mon Mundo Misterioso";

const char Start_English[] = "Start";
const char Start_Spanish[] = "Comenzar";

const char Settings_English[] = "Settings";
const char Settings_Spanish[] = "Ajustes";

const char Spa_English[]="Spanish";
const char Spa_Spanish[]="Espa\xA4ol";

const char Eng_English[]="English";
const char Eng_Spanish[]="Ingle\x82s";

const char Language_English[]="Language";
const char Language_Spanish[]="Lengua";


const char END_English[]="DUNGEON COMPLETE!";
const char END_Spanish[]="MUNDO COMPLETA!";

uint8_t MenuIndex = 0;      // 0 = Start, 1 = Settings
uint8_t LangIndex = 0;      // 0 = English, 1 = Spanish
uint8_t CursorIndex = 0;    // 0 = Didn't Move, 1 = Moved


void Draw_InitScreen(void){
    ST7735_FillScreen(ST7735_BLACK);
}

void DrawSettingsMenu(void){    
        // Title
    ST7735_SetCursor(2, 1);
    if(LangIndex == 0)
        ST7735_OutString((char*)Settings_English);
    else
        ST7735_OutString((char*)Settings_Spanish);

    // "Language:" label
    ST7735_SetCursor(2, 4);
    if(LangIndex == 0)
        ST7735_OutString((char*)Language_English);
    else
        ST7735_OutString((char*)Language_Spanish);

    // ---- OPTION 1: English ----
    ST7735_SetCursor(4, 7);
    if(CursorIndex == 0)
        ST7735_OutString("> ");
    else
        ST7735_OutString("  ");

    if(LangIndex == 0)
        ST7735_OutString((char*)Eng_English);
    else
        ST7735_OutString((char*)Eng_Spanish);

    // ---- OPTION 2: Spanish ----
    ST7735_SetCursor(4, 9);
    if(CursorIndex == 1)
        ST7735_OutString("> ");
    else
        ST7735_OutString("  ");

    if(LangIndex == 0)
        ST7735_OutString((char*)Spa_English);
    else
        ST7735_OutString((char*)Spa_Spanish);
}



void DrawMainMenu(void){
    ST7735_SetCursor(1, 1);
    // pick language based on setting
    if(LangIndex == 0){
        ST7735_OutString("Pok\x82mon Mystery");
        ST7735_SetCursor(1, 2);
        ST7735_OutString("Dungeon");
    } else {
        ST7735_OutString("Pok\x82mon Mundo");
        ST7735_SetCursor(1, 2);
        ST7735_OutString("Misterioso");
    }
    // Start Dialogue
    ST7735_SetCursor(4, 6);
    if(MenuIndex == 0)
        ST7735_OutString("> ");
    else 
        ST7735_OutString("  ");

    if(LangIndex == 0) 
        ST7735_OutString((char*)Start_English);
    else 
        ST7735_OutString((char*)Start_Spanish);

    // Settings Dialgue 
    ST7735_SetCursor(4, 8);
    if(MenuIndex == 1) 
        ST7735_OutString("> ");
    else
        ST7735_OutString("  ");

    if(LangIndex == 0) 
        ST7735_OutString((char*)Settings_English);
    else 
        ST7735_OutString((char*)Settings_Spanish);
}

