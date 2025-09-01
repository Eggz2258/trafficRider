#include <stdio.h>
#include <raylib.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#include <float.h>
#include<math.h>


//gcc Test_0.c -o main.exe -L. -lraylib -lopengl32 -lgdi32 -lwinmm
int size = 1;
int* psiz = &size;
//Texture ThreeLane = LoadTexture("./Assets/ThreeLane.png");
typedef struct{
    Texture Img;
    Vector2 Pos;
    Rectangle box;
}sprites;

typedef struct{
    Texture Land;
    Vector2 pos;
    bool latest;
}Path;

sprites Sprite[10];

float acceleration;
bool isrev = false;

float velocity;
int GearNum= 0;
bool flag1 = 0;

int MouseScroll(int id){
    static int MouseWheel[3] = {0};
    int cap = 10;
    MouseWheel[id] += (int)GetMouseWheelMove();

    if (MouseWheel[id] > cap) MouseWheel[id] = cap;
    if (MouseWheel[id] < 0) MouseWheel[id] = 0;

    //printf("%d\n", clutch);
    return MouseWheel[id];
}
void append(Path* arr,Path ele){
    *psiz = *(psiz) +1;
    if(*psiz == 11){flag1 = 1;*psiz = 1;}

    if(*psiz != 11){(arr)[*(psiz)-1] = ele; }
      
    printf("seize+1:%d \n", *(psiz));
    

}

void UpdatePos(sprites* s, Vector2 pos){
    s->Pos.x = pos.x;
    s->Pos.y = pos.y;
    s->box.x = pos.x;
    s->box.y = pos.y;
}
const int Wmax = 2500;
const int ta = 10000;
const float Tres =3;
float AngEn = 0.08, AngWh = 0, Tor = 0,Ge = 0,Twh = 0;

int clutch = 0;
int AccM = 0;
int BrakM = 0;

void MoveV2(sprites* veh,Path obj[] ){
    printf("\n\n");
    //float val;
    //val += IsKeyDown(KEY_D)-IsKeyDown(KEY_A);
    UpdatePos(veh,(Vector2){veh->Pos.x +=IsKeyDown(KEY_D)-IsKeyDown(KEY_A) ,veh->Pos.y});
    int Move= IsKeyDown(KEY_S)-IsKeyDown(KEY_W);
    float GearRatio[7] ={0, 3.5, 2, 1 ,0.8,0.6, -3.5}; 
    
    if(IsKeyDown(KEY_W)){AccM = MouseScroll(2)+1;}
    else if(IsKeyDown(KEY_S)){BrakM = MouseScroll(1)+1;}
    else{clutch = MouseScroll(0);}
    
    printf("En:%.2f , ",AngEn);printf("Wh:%.2f\n\n",AngWh);
    if(AngWh>800  &&Move && AngEn<6000){if(abs(AngEn-AngWh)< 500){AngEn+=AccM;}else{AngEn=AngWh;}}
    if(AngEn>6000){AngEn = AngWh;}
    if(AngWh<800 && AngEn<6000 && clutch >=5 && GearNum!=0){velocity+=(10-(float)clutch)/400;printf("yes");}
    //if(clutch)
    Tor = 10*(1-(((AngEn-Wmax)*(AngEn-Wmax))/10000000));
    //printf("%.2f\n", Tor);
    Twh = Tor * GearRatio[GearNum];
    //printf("%.2f\n", Twh);
    AngWh = (((velocity * GearRatio[GearNum])*100)*0.96)+7.67;
    acceleration = ((Move < 0||(clutch!= 10&&AngWh<800)) * Twh - (Tres+BrakM))/1 ;
    //if(!Move){acceleration = -Tres;}
    //if((AngEn>8 &&clutch>=5 )|| velocity<0){printf("True");AngEn-=100;velocity -= 0.03;}
    if(AngEn<800){AngEn = 800;}
    velocity += (acceleration/500);
    if(GearNum !=6 && velocity<0){velocity = 0;}
    


    AngEn -= 1.5;
    
    if(flag1){
            for(int j=12; j<=16 ; j++){
            obj[j].pos.y +=velocity;
            DrawTextureV(obj[j].Land,obj[j].pos,WHITE);
            }
        }
    for(int i= 0; i<*psiz ; i++){
        obj[i].pos.y +=velocity;
        DrawTextureV(obj[i].Land,obj[i].pos,WHITE);
        }
    printf("%d\n", clutch);
    //printf("%d\n",GearNum );
   printf("ACC:%.4f\n", acceleration);
    printf("VELO:%.2f\n", velocity);
}


Vector2 poses = {200,0};




typedef struct{
    Texture Texture;
    Vector2 Pos;
}TextureV;
bool Flag2 = false;
void GearShift(TextureV* Gear){
    static int Gx = 0;
    static int Gy = 0;
    int a,b;
    //DrawRectangle(Gx+6,Gy+6, 40, 50,PINK);
    Rectangle Knob = {Gear->Pos.x+6,Gear->Pos.y+6, 40, 50};
    if(CheckCollisionPointRec((Vector2){GetMouseX(), GetMouseY()},Knob)&& IsMouseButtonDown(MOUSE_BUTTON_LEFT)&& !Flag2){
        if(IsMouseButtonPressed(MOUSE_LEFT_BUTTON)){a = GetMouseX();b= GetMouseY();Gx =a- Gear->Pos.x; Gy =b-Gear->Pos.y;}
        Gear->Pos.x = GetMouseX()-(Gx);
        Gear->Pos.y = GetMouseY()-(Gy);
    }
}
sprites CreateSprite(Texture2D texture, Vector2 pos){
    sprites s;
    s.Img = texture;
    s.Pos = pos;
    s.box = (Rectangle){pos.x, pos.y, texture.width, texture.height };
    return s;
}

void Gearbox(TextureV* Gear, TextureV* GearBox){
    static bool inside = false;
    int GBx= GearBox->Pos.x;
    int GBy = GearBox->Pos.y;
    int Gx = Gear->Pos.x;
    int Gy = Gear->Pos.y;
    

    Rectangle Gneutral = {GBx+32, GBy+42, 63, 14};
    Rectangle Gone ={GBx+33, GBy+21, 11,19};
    Rectangle Gtwo ={GBx+33, GBy+57, 11,24};
    Rectangle Gthree ={GBx+57, GBy+16, 14,24};
    Rectangle Gfour ={GBx+57, GBy+55, 14,27};
    Rectangle Gfive ={GBx+82, GBy+20, 12,20};
    Rectangle Grev ={GBx+82, GBy+56, 14,25};


    Rectangle one = {GBx+46,GBy+16, 9, 21};
    Rectangle two = {GBx+46,GBy+57,7, 23};
    Rectangle three = {GBx+73,GBy+57,7, 23};
    Rectangle four = {GBx+46,GBy+16, 9, 21};
    Rectangle five = {GBx+13,GBy+15,17, 63};
    Rectangle six = {GBx+96,GBy+15,18, 63};
    Rectangle seven = {GBx+25,GBy+13, 70, 6};
    Rectangle eight = {GBx+25,GBy+83,70, 6};

    
    DrawRectangle(Gx+22,Gy+99,8, 8,BLUE);
    Rectangle GearRect = {Gx+22,Gy+99,8, 8};
    if(!inside){
    if(CheckCollisionRecs(Gone,GearRect)){if(clutch ==10){GearNum = 1;}else {Gear->Pos.y +=5;}inside =true;}
    if(CheckCollisionRecs(Gone, GearRect)){Gear->Pos.x += 5; Gear->Pos.y +=5;}
    if(CheckCollisionRecs(Gtwo,GearRect)){if(clutch ==10)GearNum = 2;else {Gear->Pos.y -=3;}inside =true;}
    if(CheckCollisionRecs(Gthree,GearRect)){if(clutch ==10)GearNum = 3;else {Gear->Pos.y +=3;}inside =true;}
    if(CheckCollisionRecs(Gfour,GearRect)){if(clutch ==10)GearNum = 4;else {Gear->Pos.y -=3;}inside =true;}
    if(CheckCollisionRecs(Gfive,GearRect)){if(clutch ==10)GearNum = 5;else {Gear->Pos.y +=3;}inside =true;}
    if(CheckCollisionRecs(Grev,GearRect)){if(clutch ==10)GearNum = 6;else {Gear->Pos.y -=3;}inside =true;}}
    if(CheckCollisionRecs(Gneutral, GearRect)){GearNum=0;inside = false;}

    if(CheckCollisionRecs(one,GearRect)||CheckCollisionRecs(two,GearRect)||CheckCollisionRecs(three,GearRect)||CheckCollisionRecs(four,GearRect)||CheckCollisionRecs(five,GearRect)||CheckCollisionRecs(six,GearRect)||CheckCollisionRecs(seven,GearRect)||CheckCollisionRecs(eight,GearRect)){

        Flag2 = true;
        if(CheckCollisionRecs(six, GearRect)){Gear->Pos.x -= 5; Gear->Pos.y -=5;}
        if(CheckCollisionRecs(eight, GearRect)){Gear->Pos.y -=5;}
        else{
        Gear->Pos.x += 3;
        Gear->Pos.y +=3;}
    }
    else{Flag2 = false;}


}
int Generate(Path obj[],sprites* veh,Texture** Tarr){
    Path* lastLand = NULL;
    for(int i = 0; i<*psiz;i++){
        if(obj[i].latest ==1){
            lastLand = &(obj)[i];
            break;
        }
    }    
    Rectangle objrec = {lastLand->pos.x,lastLand->pos.y, lastLand->Land.width, lastLand->Land.height-(lastLand->Land.height*0.9)};
    //Rectangle vehrec = {veh->Pos.x,veh->Pos.y, veh->Img.width, veh->Img.height};

    Vector2 newPos = {0,0};
    if(CheckCollisionRecs(objrec, veh->box) && lastLand->latest){
        float orgy= lastLand->pos.y;
        lastLand->latest = false;
        printf("Hry");
        orgy -=(lastLand->Land.height);
        for(int i= 1; i<=5;i++){
            orgy-=30;
            newPos = (Vector2){lastLand->pos.x, orgy};
            int randaom = rand()%2;
            printf("%d", randaom);
            Texture RandTex = *Tarr[randaom];
            bool newLatest = (i == 2);
            Path next = {RandTex, newPos,newLatest};
            append(obj,next);
            

            }
        printf("Yes");        
            //poses.y +=lastLand->Land.height;

    }
    return 1;

}



int main() {
    // Initialize a 800x450 window
    Texture* TexturesArray[2];
    InitWindow(800, 450, "Raylib Window");
    SetTargetFPS(60);
    Image jeepI = LoadImage("./Assets/jeepRED1.png");
    Texture jeepT = LoadTextureFromImage(jeepI); 
    Texture ThreeLaneDiv = LoadTexture("./Assets/ThreeLaneDiv.png");
    Texture ThreeLane = LoadTexture("./Assets/ThreeLane.png");
    TexturesArray[0] = &ThreeLane;
    TexturesArray[1] = &ThreeLaneDiv;
    Texture GearBox = LoadTexture("./Assets/GearBox.png");
    Texture Gear = LoadTexture("./Assets/Gear.png"); 
    Path ar[20];
    Vector2 pose = {200,0};
    Path meow = {ThreeLane, pose,true};
    ar[0] = meow;
    //sprites Jeep = {jeepT, (Vector2){400,380}, {}};
    sprites Jeep = CreateSprite(jeepT,(Vector2){400,380});
    Sprite[0] = Jeep;
    TextureV GB = {GearBox, (Vector2){100,100}};
    TextureV G = {Gear, (Vector2){160,50}};
    

    while (!WindowShouldClose()) { 
        
        BeginDrawing();
        ClearBackground(BLACK);
        //move(&Jeep, ar);
        MoveV2(&Jeep, ar);
        //Generate(&ar, &Jeep);
        Generate(ar, &Jeep,TexturesArray);
       

        DrawTextureV(jeepT,Jeep.Pos,WHITE);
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
