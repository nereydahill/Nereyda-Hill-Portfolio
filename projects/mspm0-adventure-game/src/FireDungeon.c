#include <stdint.h>
#include "../inc/ST7735.h"
#include "FireDungeon.h"
#include "images/images.h"
#include "Sprite.h"
#include "Player.h"
#include "Battle.h"


sprite_t Tepig_Sprite[10];
uint8_t Tepig_count;

// Tile IDs
#define TILE_ROCK_PATH     0
#define TILE_FIRE_ROCK     1
#define TILE_LAVA_PATH    2

// TILE MAP
uint8_t FireDungeon[MAP_W * MAP_H] = {
 1,1,1,1,1,1,1,1,
 1,0,0,0,2,0,0,1,
 1,0,0,0,0,0,1,1,   // (3,2) = 0 → Tepig OK
 1,0,1,0,0,0,0,1,
 1,0,0,0,0,0,0,1,   // (5,4) = 0 → Tepig OK
 1,2,0,0,0,2,0,1,
 1,0,0,1,0,0,0,1,
 1,0,0,0,0,0,0,1,
 1,0,0,0,1,0,0,1,
 1,0,0,1,0,0,0,1,
 1,0,0,0,0,0,0,1,
 1,1,1,1,1,1,1,1,
 
};


// COLLISION MAP
uint8_t FireCollision[MAP_W * MAP_H] = {
 1,1,1,1,1,1,1,1,
 1,0,0,0,1,0,0,1,
 1,0,0,0,0,0,1,1,
 1,0,1,0,0,0,0,1,
 1,0,0,0,0,0,0,1,
 1,1,0,0,0,1,0,1,
 1,0,0,1,0,0,0,1,
 1,0,0,0,0,0,0,1,
 1,0,0,0,1,0,0,1,
 1,0,0,1,0,0,0,1,
 1,0,0,0,0,0,0,1,
 1,1,1,1,1,1,1,1,
};


// TILE COLLISION
uint8_t GetFireCollision(int row, int col){
    return FireCollision[row * MAP_W + col];
}


uint8_t IsBlockedFire(int16_t px, int16_t py){
    uint8_t tileX = px / 16;
    uint8_t tileY = py / 16;


    if(tileX >= MAP_W || tileY >= MAP_H){
        return 1;
    }

    uint8_t tile = FireDungeon[tileY * MAP_W + tileX];
    return (tile != 0);
}


void DrawFireDungeon(void){
    for(int row = 0; row < MAP_H; row++){
        for(int col = 0; col < MAP_W; col++){
            int index = row * MAP_W + col;
            int tile = FireDungeon[index];


           const unsigned short *img;


            if(tile == 0)
            img = rock_path;
            else if(tile == 1)
            img = fire_rock;
            else if(tile == 2)
            img = lava_path;
            else
            img = rock_path;


            ST7735_DrawBitmap(col * 16, row * 16 + 16, img, 16, 16);
        }
    }


}

void PlaceTepig(void){
    tepig_count = 2;

    InitSprite(&Tepig_Sprite[0], 5 * 16, 4 * 16 + 16, 16, 16, tepig, tepig2);
    Tepig_Sprite[0].Alive = 1;

    InitSprite(&Tepig_Sprite[1], 3 * 16, 2 * 16 + 16, 16, 16, tepig, tepig2);
    Tepig_Sprite[1].Alive = 1;

}


//redeaws tiles under evee
void RedrawFireTilesUnderSprite(int16_t x, int16_t y){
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
            if(pixelY < 16) continue;   // avoid drawing over hp and xp bar


            // Get map tile ID
            int tile = FireDungeon[tileRow * MAP_W + tileCol];


            // Choose bitmap
            const unsigned short *img;
              if(tile == 0){
                img = rock_path;
                }
              else if(tile == 1){
                img = fire_rock;}
              else if(tile == 2){
                img = lava_path;}
              else{
                img = rock_path;}
            // Redraw the tile at its pixel location
            ST7735_DrawBitmap(tileCol * 16, pixelY, img, 16, 16);
        }
    }
}







