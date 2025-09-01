#include<stdio.h>
#include<stdlib.h>
#include"Path.h"
#include<raylib.h>
#include"Sprites.h"


Texture arr[1000];
void gen(Texture tex){
    for(int i= 0; i<1000;i++){
        arr[i] = tex;
    }
}
void drawit(){
    int y = 0;
    for(int i= 0;i<1000;i++){
        y-=200;
        DrawTexture(arr[i],0,y,WHITE);
    }
}


int main(){
    int ScreenHeight = 600;
    int ScreenWidth = 800;
    InitWindow(ScreenWidth, ScreenHeight, "Raylib Window");
    SetTargetFPS(60);
    Image jeepI = LoadImage("./Assets/jeepRED1.png");
    Texture jeepT = LoadTextureFromImage(jeepI); 
    sprites Jeep = CreateSprite(jeepT,(Vector2){0.5*ScreenWidth,0.8*ScreenHeight});
    Camera2D camera = {0};

    camera.target = (Vector2){ Jeep.box.x + 20.0f, Jeep.box.y + 20.0f };
    camera.offset = (Vector2){ 0.5*ScreenWidth, 0.8*ScreenHeight };
    camera.rotation = 0.0f;
    camera.zoom = 1.0f;

    Texture ThreeLaneDiv = LoadTexture("./Assets/ThreeLaneDiv.png");
    Texture ThreeLane = LoadTexture("./Assets/ThreeLane.png");
    int y = 200;
    gen(ThreeLane);
    Jeep.Pos = (Vector2){0,0};
    UpdatePos(&Jeep,(Vector2){0,0});
    while (!WindowShouldClose()) { 
        
        camera.target = (Vector2){ Jeep.box.x + 20, Jeep.box.y + 20 };
        
        BeginDrawing();
        ClearBackground(BLACK);
        BeginMode2D(camera);
        DrawTexture(ThreeLane,0,0,WHITE);
        if (IsKeyDown(KEY_W)){y-=50; UpdatePos(&Jeep,(Vector2){Jeep.Pos.x, y});}
        //DrawTextureV(Jeep.Img,Jeep.Pos,WHITE);
        drawit();
        EndMode2D();
        
        DrawFPS(0,0);
        EndDrawing();
    }
    return 0;
}