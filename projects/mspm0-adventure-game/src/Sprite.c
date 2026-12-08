#include "Sprite.h"
#include "../inc/ST7735.h"

// LOBAL SPRITE OBJECTS 
sprite_t Player;
sprite_t Cubchoo_sprite[10];
sprite_t Bulbasaur_Sprite[10];
sprite_t Tepig_Sprite[10];
sprite_t Beartic_sprite;

uint8_t  cubchoo_count;
uint8_t  tepig_count;
uint8_t  bulbasaur_count;



//FUNCTION IMPLEMENTATIONS
void InitSprite(sprite_t *s, int x, int y, int w, int h, const unsigned short *img, const unsigned short *img2){
    s->Xpos = x; //x position 
    s->Ypos = y; 
    s->Width = w;
    s->Height = h;
    s->Alive = 1;
    s->Image = img;
    s->Image2 = img2;
}

void DrawSprite(sprite_t *s, int frame){
    if(!s->Alive) return;
    const unsigned short *img;
  
   if(frame == 0){
       img = s->Image;
   } else {
       img = s->Image2;
   }


    ST7735_DrawBitmap(
        s->Xpos,
        s->Ypos,
        img, 
        s->Width,
        s->Height
    );  
}          

void MoveSprite(sprite_t *s, int dx, int dy){
    s->Xpos += dx;
    s->Ypos += dy;
}
