
#ifndef FIREDUNGEON_H
#define FIREDUNGEON_H


#include <stdint.h>

#include "Sprite.h"
#define MAP_W 10
#define MAP_H 10

extern uint8_t FireDungeon[MAP_W * MAP_H];

void PlaceTepig(void);
void DrawFireDungeon(void);
uint8_t IsBlockedFire(int16_t px, int16_t py);
void RedrawFireTilesUnderSprite(int16_t x, int16_t y);

void DrawFiredPokemon(void);

#endif


