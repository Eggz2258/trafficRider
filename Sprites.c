
#include"Sprites.h"




sprites CreateSprite(Texture2D texture, Vector2 pos){
    sprites s;
    s.Img = texture;
    s.Pos = pos;
    s.box = (Rectangle){pos.x, pos.y, texture.width, texture.height };
    
    return s;
}

void UpdatePos(sprites* s, Vector2 pos){
    s->Pos.x = pos.x;
    s->Pos.y = pos.y;
    s->box.x = pos.x-10;
    s->box.y = pos.y- 10;
   // printf("henlo");
    //DrawRectangle(pos.x, pos.y+20, 20,20,PINK);
}


