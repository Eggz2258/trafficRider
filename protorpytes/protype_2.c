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
    Rectangle box[5];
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

#define MAX_PATHS 15  // match your design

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

void UpdatePos(sprites* s, Vector2 pos){
    s->Pos.x = pos.x;
    s->Pos.y = pos.y;
    s->box.x = pos.x;
    s->box.y = pos.y;
   // printf("henlo");
    //DrawRectangle(pos.x, pos.y+20, 20,20,PINK);
}

const int Wmax = 2500;
const int ta = 10000;
const float Tres =3;
float AngEn = 0.08, AngWh = 0, Tor = 0,Ge = 0,Twh = 0;

int clutch = 0;
int AccM = 0;
int BrakM = 0;
void Pathcollide(Path obj[], sprites* veh){

    for(int i = 0; i<15; i++){
        for(int j = 1; j<5;j++){
        //printf("%.2f\n", obj[i].box[j].x);
        //DrawRectangle(obj[i].box[j].x, obj[i].box[j].y, 20,20,PINK);
        //DrawRectangleRec(obj[i].box[j],PINK);
        if(CheckCollisionRecs(obj[i].box[j], veh->box)){printf("ouch!");}
        }
    }
}

void MoveV2(sprites* veh ){
    //printf("\n\n");
    //float val;
    //val += IsKeyDown(KEY_D)-IsKeyDown(KEY_A);
    UpdatePos(veh,(Vector2){veh->Pos.x +=IsKeyDown(KEY_D)-IsKeyDown(KEY_A) ,veh->Pos.y});
    int Move= IsKeyDown(KEY_S)-IsKeyDown(KEY_W);
    float GearRatio[7] ={0, 3.5, 2, 1 ,0.8,0.6, -3.5}; 
    
    if(IsKeyDown(KEY_W)){AccM = MouseScroll(2)+1;}
    else if(IsKeyDown(KEY_S)){BrakM = MouseScroll(1)+1;}
    else{clutch = MouseScroll(0);}
    
    //printf("En:%.2f , ",AngEn);printf("Wh:%.2f\n\n",AngWh);
    if(AngWh>800  &&Move && AngEn<6000){if(abs(AngEn-AngWh)< 500){AngEn+=AccM;}else{AngEn=AngWh;}}
    if(AngEn>6000){AngEn = AngWh;}
    if(AngWh<800 && AngEn<6000 && clutch >=5 && GearNum!=0){velocity+=(10-(float)clutch)/400;}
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
    
   veh->Pos.y -= velocity;
   
    //printf("%d\n", clutch);
    //printf("%d\n",GearNum );
   //printf("ACC:%.4f\n", acceleration);
    //printf("VELO:%.2f\n", velocity);
}

void WheelConnect(sprites* veh, Vector2 whpos){
    veh->Pos.x = whpos.x + 10;
    veh->Pos.y = whpos.y;
    //DrawRectangle(whpos.x + 10,whpos.y, 20,20,PINK);
}
void turn(sprites* veh){

    

}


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
            lastLand = &obj[i];
            
            //printf("hehehea");
            //DrawRectangle((lastLand)->box[0].x, (lastLand)->box[0].y,(lastLand)->Land.width,(lastLand)->Land.height +50,RED);
            break;
        }
    }

  
    if(flag1){
        for(int j=9; j<=15 ; j++){
            DrawTextureV(obj[j].Land,obj[j].pos,WHITE);
            }
        }
    for(int i= 0; i<*psiz ; i++){
        //printf("in generaet%d\n\n", *psiz);
        DrawTextureV(obj[i].Land,obj[i].pos,WHITE);
        }

    Vector2 newPos = {0,0};
    
    if(CheckCollisionRecs(lastLand->box[0], veh->box)&& lastLand->latest){
        
        lastLand->latest = false;
        float orgy = lastLand->pos.y ;
        for(int i= 1; i<=5;i++){
            Vector2 x_point[2] = {0,0};
            Vector2 y_point[2] = {0,0};
            orgy-=lastLand->Land.height;
            //printf("%.2f", orgy);
            newPos = (Vector2){200, orgy };
            int randaom = rand()%2;
            //printf("%d\n", randaom);
            Texture RandTex = *Tarr[randaom];
            bool newLatest = false;
            if(randaom == 1){
            x_point[0] = (Vector2){169,67};
            y_point[0] = (Vector2){232,216};}
            Path next = CreatePath(RandTex, newPos,x_point,y_point,2,newLatest);
            appendV2(obj,&next);
            

            }
            
        //printf("Yes");        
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
    Vector2 x_point[2] = {169,67};
    Vector2 y_point[2] = {232,216};
    printf("%.2f",x_point[0].x);
    //printf("hey");
    Path meow = CreatePath(ThreeLane, pose,x_point,y_point,2,true);
    ar[0] = meow;
    //printf("hey");
    //sprites Jeep = {jeepT, (Vector2){400,380}, {}};
    sprites Jeep = CreateSprite(jeepT,(Vector2){400,380});
    Sprite[0] = Jeep;
    TextureV GB = {GearBox, (Vector2){100,100}};
    TextureV G = {Gear, (Vector2){160,50}};
    Camera2D camera = {0};
    camera.target = (Vector2){ Jeep.box.x + 20.0f, Jeep.box.y + 20.0f };
    camera.offset = (Vector2){ 800/2.0f, 450/2.0f };
    camera.rotation = 0.0f;
    camera.zoom = 1.0f;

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
        Pathcollide(ar, &Jeep);
        //Generate(&ar, &Jeep);
        //printf("\ngen\n");
        Generate(ar, &Jeep,TexturesArray);
       // printf("\nafgen\n");

        DrawTextureV(jeepT,Jeep.Pos,WHITE);
        EndMode2D();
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
