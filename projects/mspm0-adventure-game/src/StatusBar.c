#include <stdint.h>
#include "../inc/ST7735.h"
#include "StatusBar.h"

// Player Stats
uint16_t PlayerHP     = 40;
uint16_t PlayerMaxHP  = 40;

uint16_t PlayerXP     = 0;
uint16_t PlayerMaxXP  = 50;   // change based on leve

uint16_t  Volume     = 0;
uint16_t MaxVolume  = 50;   // change based on level

// Bar Positions
#define HP_BAR_X 14
#define HP_BAR_Y 140
#define HP_BAR_W 108
#define HP_BAR_H 6

#define XP_BAR_X 14
#define XP_BAR_Y 150
#define XP_BAR_W 108
#define XP_BAR_H 4

#define V_BAR_X 2
#define V_BAR_Y 30
#define V_BAR_W 4
#define V_BAR_H 70


// Initialize bars
void StatusBar_Init(void){

    ST7735_DrawChar(2, 140, 'H', ST7735_WHITE, ST7735_BLACK, 1);
    ST7735_DrawChar(8, 140, 'P', ST7735_WHITE, ST7735_BLACK, 1);

    ST7735_DrawChar(2, 150, 'X', ST7735_WHITE, ST7735_BLACK, 1);
    ST7735_DrawChar(8, 150, 'P', ST7735_WHITE, ST7735_BLACK, 1);

}

// Update HP and XP values
void StatusBar_SetHP(uint16_t hp){
    if(hp > PlayerMaxHP) hp = PlayerMaxHP;
    PlayerHP = hp;
}

void StatusBar_SetXP(uint16_t xp){
    if(xp > PlayerMaxXP) xp = PlayerMaxXP;
    PlayerXP = xp;
}

void StatusBar_SetVolume(uint16_t currentVolume){
    if(currentVolume > MaxVolume) currentVolume = MaxVolume;
    Volume = currentVolume;
}

// Draw a filled bar with outline
void DrawBar(uint16_t x, uint16_t y, uint16_t w, uint16_t h,
             uint16_t current, uint16_t max, uint16_t color){

    ST7735_FillRect(x, y, w, h, ST7735_WHITE);

    uint16_t fill = (current * (w - 2)) / max;

    ST7735_FillRect(x+1, y+1, w-2, h-2, ST7735_BLACK);

    ST7735_FillRect(x+1, y+1, fill, h-2, color);
}

// Draw HP, Volume, XP bars
void StatusBar_Draw(void){

    uint16_t hp_color = ST7735_GREEN;
    float pct = (float)PlayerHP / (float)PlayerMaxHP;

    if(pct < 0.3f) hp_color = ST7735_RED;
    else if(pct < 0.6f) hp_color = ST7735_YELLOW;

    //Green Bar
    DrawBar(HP_BAR_X, HP_BAR_Y,
            HP_BAR_W, HP_BAR_H,
            PlayerHP, PlayerMaxHP,
            hp_color);
            
    //Bottom Bar 
    DrawBar(XP_BAR_X, XP_BAR_Y,
            XP_BAR_W, XP_BAR_H,
            PlayerXP, PlayerMaxXP,
            ST7735_BLUE);

}

void VolumeBar_Draw(void){
    ST7735_DrawChar(2, 106, 'V', ST7735_WHITE, ST7735_BLACK, 1);
    //Volume Bar 
    DrawBar(V_BAR_X, V_BAR_Y,
            V_BAR_W, V_BAR_H,
            Volume, MaxVolume,
            0xFFFF
            );

}
