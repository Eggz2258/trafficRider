#ifndef SPRITES_H
#define SPRITES_H
#include<raylib.h>
#include"globals.h"




typedef  struct sprites{
    Texture Img;
    Vector2 Pos;
    Rectangle box;
    //float Velocity;
}sprites;
extern sprites Sprite[10];
sprites CreateSprite(Texture2D texture, Vector2 pos);
void UpdatePos(sprites* s, Vector2 pos);
#endif