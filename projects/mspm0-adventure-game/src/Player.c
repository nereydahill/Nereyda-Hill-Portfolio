#include <stdint.h>
#include "../inc/ST7735.h"
#include <ti/devices/msp/msp.h>
#include "images/images.h"
#include "IceDungeon.h"
#include "Sprite.h"
#include "Battle.h"
#include "GrassDungeon.h"
#include "Player.h"
#include "FireDungeon.h"
#include "Switch.h"
#include "../inc/Clock.h"

// #include "Timer.h"


#define PLAYER_W 16
#define PLAYER_Ht 16

//Imported Bitmaps
extern const unsigned short eevee_idle_grass[];
extern const unsigned short eevee_idle_ice[];
extern const unsigned short eevee_idle_fire[];

extern const unsigned short eevee_walk_grass_right_0[];
extern const unsigned short eevee_walk_ice_right_0[];
extern const unsigned short eevee_walk_fire_right_0[];

extern const unsigned short eevee_walk_grass_right_1[];
extern const unsigned short eevee_walk_ice_right_1[];
extern const unsigned short eevee_walk_fire_right_1[];

// Starting position of Eevee on the LCD
int16_t PlayerX = 40;
int16_t PlayerY = 80;

// Direction: 0=idle, 1=up, 2=down, 3=left, 4=right
uint8_t PlayerDirection = 0;

// Animation counters
uint8_t WalkFrame = 0;
uint8_t WalkTimer = 0;

// Sprite sets so Eevee changes art per dungeon
EeveeSpriteSet GrassEevee = {
    .idle = eevee_idle_grass,
    .walk_right = {
        eevee_walk_grass_right_0,
        eevee_walk_grass_right_1
    }
};

EeveeSpriteSet IceEevee = {
    .idle = eevee_idle_ice,
    .walk_right = {
        eevee_walk_ice_right_0,
        eevee_walk_ice_right_1
    }
};

EeveeSpriteSet FireEevee = {
    .idle = eevee_idle_fire,
    .walk_right = {
        eevee_walk_fire_right_0,
        eevee_walk_fire_right_1
    }
};

//Default 
EeveeSpriteSet *CurrentEeveeSprites = &GrassEevee;

// Switch between sprite sets based on dungeon
void PlayerSprites_LoadForDungeon(DungeonType d){
    if(d == DUNGEON_GRASS) CurrentEeveeSprites = &GrassEevee;
    else if(d == DUNGEON_ICE) CurrentEeveeSprites = &IceEevee;
    else CurrentEeveeSprites = &FireEevee;
}

//Resets to eevee;s inital state when starting the game or a new dungeon 
void Player_Init(void){
    PlayerX = 40;
    PlayerY = 80;
    PlayerDirection = 0;
    WalkFrame = 0;
    WalkTimer = 0;
}

/// Called by input interrupts to set a direction, 
void Player_StartMove(uint8_t dir){
    PlayerDirection = dir;
}

//Stops the player from moving, 
void Player_StopMove(void){
    PlayerDirection = 0;
    WalkFrame = 0;
    WalkTimer = 0;
}


void Player_Update(void){

    // Read all button states at once (held buttons)
    uint32_t sw = Switch_In();
    int16_t newX = PlayerX;
    int16_t newY = PlayerY;

    int up    = (sw >> 1) & 1;
    int down  = (sw >> 2) & 1;
    int left  = (sw >> 3) & 1;
    int right = (sw >> 4) & 1;

    // if idle after stopping, skip movement
    if(up == 0 && PlayerDirection == 1){
        Player_StopMove();
    }
    if(down == 0 && PlayerDirection == 2){
        Player_StopMove();
    }
    if(left == 0 && PlayerDirection == 3){
        Player_StopMove();
    }
    if(right == 0 && PlayerDirection == 4){
        Player_StopMove();
    }

    if(PlayerDirection == 0){
        return;
    }


    if(PlayerDirection == 1){
        newY -= 1;
    }
    else if(PlayerDirection == 2){
        newY += 1;
    }
    else if(PlayerDirection == 3){
        newX -= 1;
    }
    else if(PlayerDirection == 4){
        newX += 1;
    }

    if(newX < 0){
        newX = 0;
    }
    if(newY < 0){
        newY = 0;
    }
    if(newX > 128 - PLAYER_W){
        newX = 128 - PLAYER_W;
    }
    if(newY > 160 - PLAYER_Ht){
        newY = 160 - PLAYER_Ht;
    }
    
     if(CurrentDungeon == DUNGEON_GRASS){
        if(IsBlockedGrass(newX,newY) == 0){
            RedrawGrassTilesUnderSprite(PlayerX, PlayerY);
            PlayerX = newX;
            PlayerY = newY;
            Sound_Footstep();
            Clock_Delay1ms(100);
            Sound_Stop();
        }
    }
    else if(CurrentDungeon == DUNGEON_ICE){
        if(IsBlockedIce(newX,newY) == 0){
            RedrawIceTilesUnderSprite(PlayerX, PlayerY);
            PlayerX = newX;
            PlayerY = newY;
            Sound_Footstep();
            Clock_Delay1ms(100);
            Sound_Stop();
        }
    }
   
     else if(CurrentDungeon == DUNGEON_FIRE){
        if(IsBlockedFire(newX,newY) == 0){
            RedrawFireTilesUnderSprite(PlayerX, PlayerY);
            PlayerX = newX;
            PlayerY = newY;
            Sound_Footstep();
            Clock_Delay1ms(100);
            Sound_Stop();

        }
    }

}

   void DrawPlayer(void){
    const uint16_t *img = CurrentEeveeSprites->idle;
    ST7735_DrawBitmap(PlayerX, PlayerY, img, PLAYER_W, PLAYER_Ht);
}
 
