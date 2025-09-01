#ifndef COLLISIONS_H
#define COLLISIONS_H

#include<raylib.h>
#include"Path.h"
#include<math.h>
#include"Sprites.h"
#include"globals.h"

void Pathcollide(Path obj[], sprites* veh);
void Sprcollide(sprites arr[], sprites*veh);
void Sprarrcollide(sprites arr[], Path obj[]);
#endif