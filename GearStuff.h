#ifndef GEARSTUFF_H
#define GEARSTUFF_H

#include<raylib.h>
#include"globals.h"
typedef struct{
    Texture Texture;
    Vector2 Pos;
}TextureV;

void GearShift(TextureV* Gear);
void Gearbox(TextureV* Gear, TextureV* GearBox);


#endif