#include "collisions.h"


void Pathcollide(Path obj[], sprites* veh){

    float pos = veh->Pos.y;
    int playerIndex = abs((int)ceil(pos/323));
    int start = playerIndex - 5;
    int end = playerIndex + 5;

    if(start<0) start = 0;
    if(start>999) start = 999;
    for(int i = start; i<end; i++){
        for(int j = 1; j<5;j++){
        //printf("%.2f\n", obj[i].box[j].x);
        //DrawRectangle(obj[i].box[j].x, obj[i].box[j].y, 20,20,PINK);
        //DrawRectangleRec(obj[i].box[j],PINK);
            if(CheckCollisionRecs(obj[i].box[j], veh->box)){
                velocity =0;
                AngEn = 0;
            }
        }
    }
}

void Sprcollide(sprites arr[], sprites*veh){
    for(int i = 0; i<15; i++){
        //printf("%.2f\n", obj[i].box[j].x);
        //DrawRectangle(obj[i].box[j].x, obj[i].box[j].y, 20,20,PINK);
        //DrawRectangleRec(obj[i].box[j],PINK);
            if(CheckCollisionRecs(arr[i].box, veh->box)){
                velocity = 0;
                AngEn = 0;
            }
        }
    }

void Sprarrcollide(sprites arr[], Path obj[]){
    for(int i = 0; i<15; i++){
        for(int j = 1; j<5;j++){
        //printf("%.2f\n", obj[i].box[j].x);
        //DrawRectangle(obj[i].box[j].x, obj[i].box[j].y, 20,20,PINK);
        //DrawRectangleRec(obj[i].box[j],PINK);
            if(CheckCollisionRecs(obj[i].box[j], arr[i].box)){
                UpdatePos(&arr[i],(Vector2){obj[i].box[j].x+100 ||obj[i].box[j].x -100,obj[i].box[j].y+100 ||obj[i].box[j].y -100  });
            }
        }
    }
}

