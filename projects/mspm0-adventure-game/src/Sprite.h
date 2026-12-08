#ifndef SPRITE_H
#define SPRITE_H
#include <stdint.h>

typedef struct {
    uint8_t Xpos;
    uint8_t Ypos;
    uint8_t Width;
    uint8_t Height;
    uint8_t Alive;
    const unsigned short *Image;
    const unsigned short *Image2;
} sprite_t;

extern sprite_t Player;
extern sprite_t Beartic_Sprite;
extern sprite_t Cubchoo_Sprite[10];
extern sprite_t Bulbasaur_Sprite[10];
extern sprite_t Tepig_Sprite[10];

extern uint8_t  cubchoo_count;
extern uint8_t  tepig_count;
extern uint8_t  bulbasaur_count;


void InitSprite(sprite_t *s, int x, int y, int w, int h, const unsigned short *img, const unsigned short *img2);
void DrawSprite(sprite_t *s, int frame);
void MoveSprite(sprite_t *s, int dx, int dy);

#endif

