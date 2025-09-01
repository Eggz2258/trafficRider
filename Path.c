#include<raylib.h>
#include "Path.h"
#include <math.h>
#include <stdbool.h>
#include"Sprites.h"

#define MAX_PATHS 15  // match your design
int size = 1;
int* psiz = &size;
bool flag1 = 0;



void appendV2(Path* arr, Path* ele) {
    if (*psiz >= MAX_PATHS) {
        *psiz = 0;
        flag1 = 1;  // if you're using this as a wraparound flag
    }
    
        arr[*psiz -1].latest = false;
        ele->latest = true;
    

    arr[*psiz] = *ele;
    (*psiz)++;
    
   

    //printf("psiz: %d\n", *psiz);
}


Path CreatePath(Texture texture,Vector2 pos,Vector2 points[], Vector2 w_points[], int size, bool cond){
    Path p ;
    
    p.Land = texture;
    p.pos = pos;
    p.latest = cond;
    //printf("\nnigghey\n");
    p.box[0] = (Rectangle){pos.x, pos.y, texture.width, texture.height};
    //DrawRectangle(pos.x,pos.y, texture.width+10,texture.height+10,BLUE);
    //printf("woiusbvo");
    
    if(points[0].x != 0 || w_points[0].x != 0){
    for(int i =1 ; i<size; i++){
        
        float width = w_points[0].x - points[0].x;
        float height = w_points[0].y - points[0].y;
        //printf("%.2f,,%.2f\n",points[0].x , w_points[0].y );
        p.box[i]= (Rectangle){pos.x + points[0].x, pos.y +points[0].y,width, height};
        //DrawRectangle(pos.x+ points[i].x,pos.y + points[i].y, width+100,height+100,BLUE);
        //printf("(%.2f,%.2f)\n",p.box[1].x,p.box[1].y);
    }
}
    return p;
}

