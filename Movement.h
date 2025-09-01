#ifndef MOVEMENT_H
#define MOVEMENT_H

#include<raylib.h>
#include<math.h>
#include"globals.h"
#include"Sprites.h"
#include<stdlib.h>
#include"Path.h"

extern sprites OBS[20];
extern Path Level[1000];
void MoveV2(sprites* veh );
int Generate(Path obj[],sprites* veh,Texture** Tarr,Texture tex);
void indicator(Texture tex, sprites* veh);
void drawit(sprites* veh);
void gen(Texture tex[]);


#endif