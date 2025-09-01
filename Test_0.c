#include <stdio.h>
#include <raylib.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#include <float.h>
#include<math.h>

#include "Sprites.h"
#include "Path.h"

#include"collisions.h"
#include"Movement.h"
#include"GearStuff.h"

//gcc Test_0.c -o main.exe -L. -lraylib -lopengl32 -lgdi32 -lwinmm

int main() {
    // Initialize a 800x450 window
    int ScreenHeight = 600;
    int ScreenWidth = 800;
    Texture TexturesArray[2];
    InitWindow(ScreenWidth, ScreenHeight, "Raylib Window");
    
    SetTargetFPS(60);
    Image jeepI = LoadImage("./Assets/jeepRED1.png");
    Texture jeepT = LoadTextureFromImage(jeepI); 
    Texture ThreeLaneDiv = LoadTexture("./Assets/ThreeLaneDiv.png");
    Texture ThreeLane = LoadTexture("./Assets/ThreeLane.png");
    TexturesArray[0] = ThreeLane;
    TexturesArray[1] = ThreeLaneDiv;
    Texture GearBox = LoadTexture("./Assets/GearBox.png");
    Texture Gear = LoadTexture("./Assets/Gear.png"); 
    Path ar[20];
    Vector2 pose = {200,0};
    Vector2 x_point[2] = {169,67};
    Vector2 y_point[2] = {232,216};
    Vector2 Nullarr[2] = {0,0};
   // printf("hey");
    Path meow = CreatePath(ThreeLane, pose,Nullarr,Nullarr,2,true);
   //
    Path mew2 = CreatePath(ThreeLaneDiv, pose,x_point,y_point,2,true);
    printf("hpy");
    ar[0] = meow;
    ar[1] = mew2;
    //printf("hey2");
    //sprites Jeep = {jeepT, (Vector2){400,380}, {}};
    sprites Jeep = CreateSprite(jeepT,(Vector2){0.5*ScreenWidth,0.8*ScreenHeight});
    Sprite[0] = Jeep;
    TextureV GB = {GearBox, (Vector2){0.05*ScreenWidth,0.2*ScreenHeight}};
    TextureV G = {Gear, (Vector2){GB.Pos.x+60, GB.Pos.y -50}};
    
    Camera2D camera = {0};
    camera.target = (Vector2){ Jeep.box.x + 20.0f, Jeep.box.y + 20.0f };
    camera.offset = (Vector2){ 0.5*ScreenWidth, 0.8*ScreenHeight };
    camera.rotation = 0.0f;
    camera.zoom = 1.0f;

    Image RedLine = LoadImage("./Assets/redline.png");
    Texture RedlineT = LoadTextureFromImage(RedLine);
    Image SpeedometerI = LoadImage("./Assets/speedometer.png");
    Texture Speedometer = LoadTextureFromImage(SpeedometerI);
    Rectangle sourceRec = { 0,0 , (float)RedlineT.width, (float)RedlineT.height };
    Rectangle destRec = { 0.20*ScreenWidth,0.85*ScreenHeight , RedlineT.width / 2.0f, RedlineT.height / 2.0f };
    Image CamperI = LoadImage("./Assets/Camper.png");
    Texture Camper = LoadTextureFromImage(CamperI);
    

    Image RevI = LoadImage("./Assets/Rev.png");
    Texture Rev = LoadTextureFromImage(RevI);
    //Rectangle sourceRec = { 0,0 , (float)RedlineT.width, (float)RedlineT.height };
    Rectangle destRec2 = { 0.08*ScreenWidth,0.85*ScreenHeight , RedlineT.width / 2.0f, RedlineT.height / 2.0f };

    Image excl = LoadImage("./Assets/Exclaim.png");
    Texture INDIC = LoadTextureFromImage(excl);
    Vector2 origin = { destRec.width / 2, destRec.height / 2 };
    float rotationS = 0.0f;
    float rotationR = 0.0f;
    
    gen(TexturesArray);
    
    while (!WindowShouldClose()) { 
        
        camera.target = (Vector2){ Jeep.box.x + 20, Jeep.box.y + 20 };

        // Camera rotation controls
        if (IsKeyDown(KEY_O)) camera.rotation--;
        else if (IsKeyDown(KEY_P)) camera.rotation++;

        // Limit camera rotation to 80 degrees (-40 to 40)
        if (camera.rotation > 40) camera.rotation = 40;
        else if (camera.rotation < -40) camera.rotation = -40;

        // Camera reset (zoom and rotation)
        if (IsKeyPressed(KEY_R))
        {
            camera.zoom = 1.0f;
            camera.rotation = 0.0f;
        }
        
        BeginDrawing();
       
        ClearBackground(BLACK);
       
        BeginMode2D(camera);
        //move(&Jeep, ar);
        //printf("mov");
        MoveV2(&Jeep);
        Pathcollide(Level, &Jeep);
        Sprcollide(OBS, &Jeep);
        Sprarrcollide(OBS,ar);
        //Generate(&ar, &Jeep);
        //printf("\ngen\n");
        //Generate(ar, &Jeep,TexturesArray,Camper);

        drawit(&Jeep);
       // printf("\nafgen\n");

        DrawTextureV(jeepT,Jeep.Pos,WHITE);
        EndMode2D();

        
        //printf("%.2f", velocity);
        rotationS = -90 +(velocity*4);
        indicator(INDIC, &Jeep);
        DrawTexture(Speedometer,0.13*ScreenWidth,0.76*ScreenHeight,WHITE);
        DrawTexturePro(RedlineT, sourceRec, destRec, origin, rotationS, WHITE);
        
        rotationR = -90 +(AngEn/35);
        //printf("%.2f\n", AngEn);
        DrawTexture(Rev,0.01*ScreenWidth,0.77*ScreenHeight,WHITE);
        DrawTexturePro(RedlineT, sourceRec, destRec2, origin, rotationR, WHITE);

        
        DrawTextureV(GB.Texture,GB.Pos ,WHITE);
        DrawTextureV(G.Texture,G.Pos ,WHITE);
        GearShift(&G);
        Gearbox(&G,&GB);
        
        
        DrawFPS(0,0);
        EndDrawing();
    }
    UnloadTexture(jeepT);
    //free(ar);
    CloseWindow();
    return 0;
}
