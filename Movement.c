#include"Movement.h"
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

int AccM = 0;
int BrakM = 0;
float Tor = 0,Twh = 0;
const int Wmax = 2500;
const float Tres =3;

sprites maw[5];
int soz = 0;
int * siz = &soz;


sprites OBS[20];

void GenObs(Path* path,Texture tex){
    srand(time(NULL));
    int arr[3]= {88,180,263};
    

    int r = 0 + rand() %(2-0 + 1);
    sprites Obs = CreateSprite(tex,(Vector2){path->pos.x +arr[r], path->pos.y +100});
    OBS[*psiz] = Obs;
}

void indicator(Texture tex, sprites* veh){
    for(int i = 0; i<*psiz;i++){
        float dist = -1*(OBS[i].Pos.y - veh->Pos.y);
        printf("dist:%.2f\n", dist);
        if(dist<200 &&dist >0);{
            //printf("%.2f\n", dist);
        DrawTextureEx(tex,(Vector2){OBS[i].Pos.x + 25, 0 },0,0, WHITE);}
    }
}

int MouseScroll(int id){
    static int MouseWheel[3] = {0};
    int cap = 10;
    MouseWheel[id] += (int)GetMouseWheelMove();

    if (MouseWheel[id] > cap) MouseWheel[id] = cap;
    if (MouseWheel[id] < 0) MouseWheel[id] = 0;

    //printf("%d\n", clutch);
    return MouseWheel[id];
}

void MoveV2(sprites* veh ){
    //printf("\n\n");
    //float val;
    //val += IsKeyDown(KEY_D)-IsKeyDown(KEY_A);
    UpdatePos(veh,(Vector2){veh->Pos.x +=IsKeyDown(KEY_D)-IsKeyDown(KEY_A) ,veh->Pos.y});
    int Move= IsKeyDown(KEY_S)-IsKeyDown(KEY_W);
    float GearRatio[7] ={0, 2.5, 2, 1 ,0.9,0.8, -3.5}; 
    
    if(IsKeyDown(KEY_W)){AccM = MouseScroll(2)+1;BrakM = 0;}
    else if(IsKeyDown(KEY_S)){BrakM = MouseScroll(1)+1;}
    else{clutch = MouseScroll(0);BrakM = 0;}
    
    //printf("En:%.2f , ",AngEn);printf("Wh:%.2f\n\n",AngWh);
    if(AngWh>800  &&Move && AngEn<6000){if(abs(AngEn-AngWh)< 200){AngEn+=AccM;}else{AngEn=AngWh;}}
    if(AngEn>6000){AngEn = AngWh;}
    if(AngWh<800 && AngEn<6000 && clutch >=5 && GearNum!=0){velocity+=(10-(float)clutch)/400;}
    //if(clutch)
    Tor = 10*(1-(((AngEn-Wmax)*(AngEn-Wmax))/10000000));
    //printf("%.2f\n", Tor);
    Twh = Tor * GearRatio[GearNum];
    //printf("%.2f\n", Twh);
    AngWh = (((velocity * GearRatio[GearNum])*100)*0.96)+7.67;
    acceleration = ((Move < 0||(clutch!= 10&&AngWh<800)) * Twh - (Tres+BrakM*8))/1 ;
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


Path Level[1000];
void gen(Texture tex[]){
    srand(time(NULL));
    float orgy = 0 ;
    Vector2 newPos = {0,0};
    for(int i= 0; i<1000;i++){
        Vector2 x_point[2] = {0,0};
        Vector2 y_point[2] = {0,0};
        //printf("%.2f", orgy);
        newPos = (Vector2){200, orgy };
        orgy-=tex[0].height;
        int randaom = rand()%2;
        Texture RandTex = tex[randaom];
        if(randaom == 1){
            x_point[0] = (Vector2){169,67};
            y_point[0] = (Vector2){232,216};}
        Path RandPath = CreatePath(RandTex,newPos,x_point,y_point,2,true);
        Level[i] = RandPath;
    }
}
void drawit(sprites* veh){
    float pos = veh->Pos.y;
    int playerIndex = abs((int)ceil(pos/323));
    int start = playerIndex - 5;
    int end = playerIndex + 5;

    if(start<0) start = 0;
    if(start>999) start = 999;
    printf("%d,%d\n",start, end);
    for(int i= start;i<end;i++){
        DrawTexture(Level[i].Land,Level[i].pos.x ,Level[i].pos.y,WHITE);
    }
}


int Generate(Path obj[],sprites* veh,Texture** Tarr, Texture tex){
    Path* lastLand;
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
    if(flag1){
            for(int j=9; j<=15 ; j++){
                DrawTexture(OBS[j].Img, OBS[j].Pos.x,OBS[j].Pos.y,WHITE);
                float x = OBS[j].Pos.x;
            float y = OBS[j].Pos.y;
            y -= 1;
            UpdatePos(&OBS[j], (Vector2){x,y});
                }
            }
    for(int i= 0; i<*psiz ; i++){
            
            
            
        DrawTexture(OBS[i].Img, OBS[i].Pos.x,OBS[i].Pos.y,WHITE);
        float x = OBS[i].Pos.x;
        float y = OBS[i].Pos.y;
        y -= 1;
        UpdatePos(&OBS[i], (Vector2){x,y});}
    Vector2 newPos = {0,0};
    
    if(CheckCollisionRecs(lastLand->box[0], veh->box)&& lastLand->latest){
        
        lastLand->latest = false;
        float orgy = lastLand->pos.y ;
        srand(time(NULL));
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
            int a[3] = {1,0,0};
            int r = 0+ rand()% (2-0+1);
            printf("%d\n", a[r]);
            if(a[r] == 1){
                GenObs(&next, tex);
            }          
            appendV2(obj,&next);
            

            }
            
        //printf("Yes");        
            //poses.y +=lastLand->Land.height;

    }
    
    return 1;

}

