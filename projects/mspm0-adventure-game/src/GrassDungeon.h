
#ifndef GRASSDUNGEON_H
#define GRASSDUNGEON_H


#include <stdint.h>

#include "Sprite.h"
#define MAP_W 10
#define MAP_H 10

extern uint8_t GrassDungeon[MAP_W * MAP_H];


void PlaceBulbasaur(void);
void DrawGrassDungeon(void);
uint8_t IsBlockedGrass(int16_t px, int16_t py);
void RedrawGrassTilesUnderSprite(int16_t x, int16_t y);

void PlaceBu(void);
void DrawGrassdPokemon(void);

#endif


