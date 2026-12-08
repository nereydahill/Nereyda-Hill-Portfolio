#include <stdint.h>
#include "../inc/ST7735.h"
#include "IceDungeon.h"
#include "images/images.h"
#include "Sprite.h"
#include "Battle.h"
#include "Player.h"

sprite_t Beartic_Sprite;
sprite_t Cubchoo_Sprite[10];

uint8_t  cubchoo_count;

// Tile IDs
#define TILE_ICE_PATH       0
#define TILE_ICE_TREE       1
#define TILE_ICE_ROCK       2
#define TILE_ICE_BOULDER    3
#define TILE_SLIP_ICE       4
#define TILE_WALL_INNER     5
#define TILE_WALL_CORNER    6
#define TILE_WALL_BASE      7
#define TILE_WALL_SIDE      8
#define TILE_WALL_TOP       9

// ==============================
// TILE MAP
// ==============================
uint8_t IceDungeon[MAP_W * MAP_H] = {
 7,7,7,7,7,7,7,7,        // solid frozen walls
 7,0,0,1,0,0,2,7,        // (4,1)=0 → Beartic OK
 7,0,2,0,3,0,1,7,
 7,0,2,0,0,0,0,7,
 7,0,0,0,4,0,0,7,        // (5,4)=0 → Cubchoo0 OK
 7,1,0,3,0,2,0,7,
 7,0,0,2,0,0,4,7,
 7,0,0,0,0,0,0,7,        // (2,7)=0 → Cubchoo1 OK
 7,0,4,0,2,0,0,7,
 7,0,0,1,0,3,0,7,
 7,0,0,0,0,0,0,7,
 7,7,7,7,7,7,7,7,
 
};

// ==============================
// COLLISION MAP
// ==============================
uint8_t IceCollision[MAP_W * MAP_H] = {
 1,1,1,2,1,1,1,1,
 1,0,0,1,0,0,2,1,     // (4,1)=0 → Beartic OK
 1,0,2,0,3,0,1,1,
 1,0,2,0,0,0,0,1,
 1,0,0,0,4,0,0,1,     // (5,4)=0 → Cubchoo0 OK
 2,1,0,3,0,2,0,1,
 1,0,0,2,0,0,4,1,
 1,0,0,0,0,0,0,1,     // (2,7)=0 → Cubchoo1 OK
 1,0,4,0,2,0,0,1,
 1,0,0,1,0,3,0,1,
 1,0,0,0,0,0,0,1,
 1,1,1,1,1,1,1,1,
};
// ==============================
// TILE COLLISION
// ==============================
uint8_t GetCollision(int row, int col){
    return IceCollision[row * MAP_W + col];
}

uint8_t IsBlockedIce(int16_t px, int16_t py){
    uint8_t tileX = px / 16;
    uint8_t tileY = py / 16;

    if(tileX >= MAP_W || tileY >= MAP_H){
        return 1;
    }

    uint8_t tile = IceDungeon[tileY * MAP_W + tileX];
    return (tile != 0);
}

// --------------------------------------
void DrawIceDungeon(void){
    for(int row = 0; row < MAP_H; row++){
        for(int col = 0; col < MAP_W; col++){
            int index = row * MAP_W + col;
            int tile = IceDungeon[index];

           const unsigned short *img;

            if(tile == 0)
            img = ice_path;
            else if(tile == 1)
            img = ice_tree;
            else if(tile == 2)
            img = ice_rock;
            else if(tile == 3)
            img = ice_boulder;
            else if(tile == 4)
            img = slipice_path;
            else img = ice_path;

            ST7735_DrawBitmap(col * 16, row * 16 + 16, img, 16, 16);
        }
    }
 
}

void PlaceCubchoos(void){
    cubchoo_count = 2;

    InitSprite(&Cubchoo_Sprite[0], 5 * 16, 4 * 16 + 16, 16, 16, cubchoo, cubchoo2);
    Cubchoo_Sprite[0].Alive = 1;

    InitSprite(&Cubchoo_Sprite[1], 2 * 16,  7 * 16 + 16, 16, 16, cubchoo, cubchoo2);
    Cubchoo_Sprite[1].Alive = 1;
}

void PlaceBeartic(void){
    InitSprite(&Beartic_Sprite, 4 * 16, 1 * 16 + 16, 16, 16, beartic, beartic2);
    Beartic_Sprite.Alive = 1;
}


//Redraw tiles only under Eevee’s old position
void RedrawIceTilesUnderSprite(int16_t x, int16_t y){
      int baseTileX = x / 16;   // tile-column under Eevee
    int baseTileY = y / 16;   // tile-row under Eevee

    // Loop through the 4×4 tile area covered by Eevee (32x32)
    //Eevee takes up four tiles because 32x32
    for(int rowOffset = 0; rowOffset < 4; rowOffset++){
        for(int colOffset = 0; colOffset < 4; colOffset++){

            int tileRow = baseTileY + rowOffset;
            int tileCol = baseTileX + colOffset;

            // Skips out-of-bounds tiles
            if(tileRow < 0 || tileRow >= MAP_H || tileCol < 0 || tileCol >= MAP_W)
                continue;
            // Convert tile-row to screen Y, adjusting for hp and xp height
            int pixelY = tileRow * 16 + 16;

            int tile = IceDungeon[tileRow * MAP_W + tileCol];

            // Choose bitmap
            const unsigned short *img;

            if(tile == 0)
            img = ice_path;
            else if(tile == 1)
            img = ice_tree;
            else if(tile == 2)
            img = ice_rock;
            else if(tile == 3)
            img = ice_boulder;
            else if(tile == 4)
            img = slipice_path;
            else 
            img = ice_path;


            ST7735_DrawBitmap(tileCol * 16, pixelY, img, 16, 16);
        }
    }
}