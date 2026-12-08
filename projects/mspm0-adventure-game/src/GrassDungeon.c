#include <stdint.h>
#include "../inc/ST7735.h"
#include "GrassDungeon.h"
#include "images/images.h"
#include "Sprite.h"
#include "Player.h"
#include "Battle.h"


// Tile IDs
#define TILE_GRASS_PATH     0
#define TILE_GRASS_ROCK     1
#define TILE_FOREST_BUSH    2
#define TILE_PINK_FLOWERS   3
#define TILE_RED_FLOWERS    4
#define TILE_YELLOW_FLOWERS 5
#define TILE_TALL_GRASS     6

uint8_t GrassDungeon[MAP_W * MAP_H] = {
1,1,1,1,1,1,1,1,
0,0,0,0,0,0,0,4,
0,4,0,0,2,0,6,4,
0,0,0,0,0,0,0,4,
0,6,0,0,0,0,0,0,
0,0,6,0,0,0,3,0,
0,0,0,0,0,0,6,0,
0,0,2,0,0,0,0,0,
0,0,0,0,0,0,0,0,
0,5,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,
};


uint8_t GrassCollision[MAP_W * MAP_H] = {
1,1,1,1,1,1,1,1,
0,0,0,0,0,0,0,1,
0,1,0,0,1,0,1,1,
0,0,0,0,0,0,0,1,
0,0,0,0,0,0,0,0,
0,0,0,0,0,0,1,0,
0,0,0,0,0,0,1,0,
0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,
};

uint8_t GetGrassCollision(int row, int col){
    return GrassCollision[row * MAP_W + col];
}

uint8_t IsBlockedGrass(int16_t px, int16_t py){
    uint8_t tileX = px / 16;
    uint8_t tileY = py / 16;

    if(tileX >= MAP_W || tileY >= MAP_H){
        return 1;
    }

    uint8_t tile = GrassCollision[tileY * MAP_W + tileX];
    return tile;
}

// --------------------------------------
void DrawGrassDungeon(void){
    for(int row = 0; row < MAP_H; row++){
        for(int col = 0; col < MAP_W; col++){
            int index = row * MAP_W + col;
            int tile = GrassDungeon[index];

           const unsigned short *img;

            if(tile == 0)
            img = grass_path;
            else if(tile == 1)
            img = green_boulder;
            else if(tile == 2)
            img = forest_bush;
            else if(tile == 3)
            img = pink_flowers;
            else if(tile == 4)
            img = red_flowers;
            else if(tile == 5) 
            img = yellow_flowers;
            else if(tile == 6) 
            img = tall_grass;
            else
            img = grass_path;

            ST7735_DrawBitmap(col * 16, row * 16 + 16, img, 16, 16);
        }
    }
 
}

void PlaceBulbasaur(void){
    bulbasaur_count = 2;

    InitSprite(&Bulbasaur_Sprite[0], 5 * 16, 4 * 16 + 16, 16, 16, bulbasaur2,  bulbasaur);
    Bulbasaur_Sprite[0].Alive = 1;

    InitSprite(&Bulbasaur_Sprite[1], 2 * 16, 7 * 16 + 16, 16, 16, bulbasaur,  bulbasaur2);
    Bulbasaur_Sprite[1].Alive = 1;

    // for(int i=0;i<bulbasaur_count;i++){
    // DrawSprite(&Bulbasaur_Sprite[i],0);
    // }
}


// Redraw tiles only under Eevee’s old position
void RedrawGrassTilesUnderSprite(int16_t x, int16_t y){
    int baseTileX = x / 16;   // tile-column under Eevee
    int baseTileY = y / 16;   // tile-row under Eevee

    // Loop through the 4×4 tile area covered by Eevee (32x32)
    //Eevee takes up four tiles because 32x32
    for(int rowOffset = 0; rowOffset < 2; rowOffset++){
        for(int colOffset = 0; colOffset < 2; colOffset++){

            int tileRow = baseTileY + rowOffset;
            int tileCol = baseTileX + colOffset;

            // Skips out-of-bounds tiles
            if(tileRow < 0 || tileRow >= MAP_H || tileCol < 0 || tileCol >= MAP_W)
                continue;

            // Convert tile-row to screen Y, adjusting for hp and xp height
            int pixelY = tileRow * 16 + 16;
            if(pixelY < 16) continue;   // avoid drawing over hp and xp bar

            int tile = GrassDungeon[tileRow * MAP_W + tileCol];

            // Choose bitmap
            const unsigned short *img;

            if(tile == 0)
            img = grass_path;
            else if(tile == 1)
            img = green_boulder;
            else if(tile == 2)
            img = forest_bush;
            else if(tile == 3)
            img = pink_flowers;
            else if(tile == 4)
            img = red_flowers;
            else if(tile == 5) 
            img = yellow_flowers;
            else if(tile == 6) 
            img = tall_grass;
            else
            img = grass_path;

            ST7735_DrawBitmap(tileCol * 16, pixelY, img, 16, 16);
        }
    }
}

