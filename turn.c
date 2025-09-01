#include <raylib.h>
#include <math.h>
#include<stdio.h>
#include"Sprites.h"



int main() {
    InitWindow(800, 450, "Circle Texture Movement");
    SetTargetFPS(60);

    // Load your texture
    Image jeepI = LoadImage("./Assets/jeepRED1.png");
    Texture jeepT = LoadTextureFromImage(jeepI);
    sprites Jeep =  CreateSprite(jeepT,(Vector2){400,225});
    //Texture2D tex = LoadTexture("./Assets/jeepRED1.png");

    // Circle parameters
    float a = 100;   // Center shift
    float r = 50;    // Base radius
    float t = 0.0f;  // Start angle

    while (!WindowShouldClose()) {
        // Calculate circle
        float radius = r + a;
        float centerX = a;
        float centerY = -a;

        float x = Jeep.Pos.x+20 + radius * cos(t); // Move to middle of screen
        float y = Jeep.Pos.y +50 + radius * sin(t);
        if(IsKeyDown(KEY_A)){
        t -= 0.02f;
        if (t >= 2 * PI) t -= 2 * PI;}

        if(IsKeyDown(KEY_D)){
            printf("%.2f,%.2f\n",Jeep.Pos.x, Jeep.Pos.y );
            x = Jeep.Pos.x+20 + (radius+10) * cos(t); // Move to middle of screen
            y = Jeep.Pos.y +50 + radius * sin(t);
            t += 0.02f;
            printf("%f\n",x);

            if (t >= 2 * PI) t -= 2 * PI;}
        
        BeginDrawing();
        ClearBackground(BLACK);
    
        DrawTexture(jeepT,x,y,WHITE);
        EndDrawing();
    }

    UnloadTexture(jeepT);
    CloseWindow();
}
