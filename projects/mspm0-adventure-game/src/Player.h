#ifndef PLAYER_H
#define PLAYER_H

#include <stdint.h>
#include "Battle.h"   // for DungeonType enum


typedef struct {
    const unsigned short *idle;

    // ONLY testing walk-right animation (2 frames)
    const unsigned short *walk_right[2];

} EeveeSpriteSet;

// All 3 sets
extern EeveeSpriteSet GrassEevee;
extern EeveeSpriteSet IceEevee;
extern EeveeSpriteSet FireEevee;

// Active spriteset
extern EeveeSpriteSet *CurrentEeveeSprites;

// Function to switch sprites when dungeon changes
void PlayerSprites_LoadForDungeon(DungeonType d);

extern int16_t PlayerX, PlayerY;
extern uint8_t PlayerDirection;

void Player_Init(void);
void Player_Update(void);
void Player_StartMove(uint8_t dir);
void Player_StopMove(void);
void DrawPlayer(void);


#endif

