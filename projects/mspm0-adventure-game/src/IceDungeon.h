#ifndef ICEDUNGEON_H
#define ICEDUNGEON_H

#include <stdint.h>

#define MAP_W 10
#define MAP_H 10

extern uint8_t IceDungeon[MAP_W * MAP_H];

void DrawIceDungeon(void);
uint8_t IsBlockedIce(int16_t px, int16_t py);
void RedrawIceTilesUnderSprite(int16_t x, int16_t y);

void PlaceCubchoos(void);
void PlaceBeartic(void);
void DrawIcedPokemon(void);

#endif