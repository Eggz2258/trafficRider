#if !defined(PATH_H)
#define PATH_H
#include<raylib.h>
#include <stdbool.h>
#include"Sprites.h"
#include"globals.h"
typedef struct sprites sprites;

typedef struct Path{
    Texture Land;
    Vector2 pos;
    Rectangle box[5];
    bool latest;
}Path;


void appendV2(Path* arr, Path* ele);
Path CreatePath(Texture texture,Vector2 pos,Vector2 points[], Vector2 w_points[], int size, bool cond);
//int Generate(Path obj[],sprites* veh,Texture** Tarr);
void Pathcollide(Path obj[], sprites* veh);


#endif // PATH_H
