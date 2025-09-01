/*
int Generate(Path** obj,Vehicle* veh){
    Path* lastLand = &((*obj)[*psiz - 1]);

    Rectangle objrec = {lastLand->pos.x,lastLand->pos.y, lastLand->Land.width, lastLand->Land.height-(lastLand->Land.height*0.9)};
    Rectangle vehrec = {veh->Pos.x,veh->Pos.y, veh->Vehicle.width, veh->Vehicle.height};

    
    if(CheckCollisionRecs(objrec, vehrec) && lastLand->latest){
        lastLand->pos.y -= lastLand->Land.height;
        Path next = {lastLand->Land, lastLand->pos,true};
        append(obj,next);
        lastLand->latest = false;
        printf("Yes");        
        //poses.y +=lastLand->Land.height;

    }
    return 1;

}
*/



/*
void append(Path** arr,Path ele){
    *psiz = *(psiz) +1;
    if(*psiz == 11){flag1 = 1;*psiz = 1;}

    if(*psiz != 11){Path* temp = realloc(*arr,(*psiz)*sizeof(Path));*arr = temp;  }
      
    printf("seize+1:%d \n", *(psiz));
    (*arr)[*(psiz)-1] = ele;

}
*/




/*DrawRectangle(GBx+46,GBy+16, 9, 21,RED);
    DrawRectangle(GBx+46,GBy+57,7, 23,BLUE);
    DrawRectangle(GBx+73,GBy+57,7, 23,GREEN);
    DrawRectangle(GBx+72,GBy+16,9, 21,YELLOW);
    DrawRectangle(GBx+13,GBy+15,17, 63,WHITE);
    DrawRectangle(GBx+96,GBy+15,18, 63,BLACK);
    DrawRectangle(GBx+25,GBy+13, 70, 6,BROWN);
    DrawRectangle(GBx+25,GBy+83,70, 6,ORANGE);*/


    /*DrawRectangle(GBx+33, GBy+21, 11,19,RED);
    DrawRectangle(GBx+33, GBy+57, 11,24,BLUE);
    DrawRectangle(GBx+57, GBy+16, 14,24,GREEN);
    DrawRectangle(GBx+57, GBy+55, 14,27,ORANGE);
    DrawRectangle(GBx+82, GBy+20, 12,20,BLACK);
    DrawRectangle(GBx+82, GBy+56, 14,25,PINK);
    DrawRectangle(GBx+32, GBy+42, 63, 14, YELLOW);
    
    
    
    void Move_conds(int* Move){
    static bool ismoving = false;
    if(velocity !=0){ismoving = true;isrev = false;}
    if(velocity == 0){ismoving = false;}
    int GearOverRev[7] = {0,-15,-30,-40,-75,-100};
    int GearUnderRev[7] = {0,0,-20,-30,-40,-50};
    int cap = GearOverRev[GearNum];
    int undrev = GearUnderRev[GearNum];
    int a = Clutch();
    static bool FullClutch = false;
    if(clutch ==5){FullClutch = true;}

    
    
    velocity += acceleration;
    if(clutch!= 5){
    if(velocity<cap &&GearNum !=0){acceleration+= 0.01;isrev = false;}
    else{
        if(velocity>undrev && GearNum!=0 &&ismoving ){acceleration = -0.18;printf("UnderRev");}
        else{acceleration = *Move*0.17;}
        }
    }
     if(GearNum == 6){isrev = true;}
    if(GearNum == 0) {acceleration =0;}
    if(!*Move|| clutch == 5){acceleration = 0.13;}
    
    
    if(!isrev&& velocity>0){velocity = 0;ismoving = false;}
}


void equiliser(float* AngEn, float* AngWh,float arr[]){
if(*AngEn> *AngWh){
   
    *AngWh+=0.5;
}
if(*AngEn-2==*AngWh||*AngEn==*AngWh-2){*AngEn = *AngWh;}

if(*AngEn-1> *AngWh && GearNum!= 0){
    //printf("Underrev%.2f,::::::%.2f",*AngEn,*AngWh);

    *AngEn+=arr[GearNum]/100;
    //*AngWh-=0.5;
    }
if(*AngEn>60||*AngWh>60){*AngEn = *AngWh =60;}

}


void move(Vehicle* veh,Path obj[] ){
    veh->Pos.x += IsKeyDown(KEY_D)-IsKeyDown(KEY_A);
    int Move= IsKeyDown(KEY_S)-IsKeyDown(KEY_W);
    Move_conds(&Move);
    if(flag1){
            for(int j=12; j<=16 ; j++){
            obj[j].pos.y -=velocity;
            DrawTextureV(obj[j].Land,obj[j].pos,WHITE);
            }
        }
    for(int i= 0; i<*psiz ; i++){
        obj[i].pos.y -=velocity;
        DrawTextureV(obj[i].Land,obj[i].pos,WHITE);
        }
    //printf("%d\n",GearNum );
    printf("ACC:%.2f\n", acceleration);
    printf("VELO:%.2f\n", velocity);
}




typedef struct{
    Path* arr;
    int size;
}List;

void append(List* list, Path num){
    list->size++;
    list->arr = realloc(list->arr,list->size*sizeof(int));
    list->arr[(list->size)-1] = num;
}



 if(flag1){
            for(int j=12; j<=16 ; j++){
                static int val;
                val +=velocity;
                UpdatePath(&obj[j],(Vector2){0,val});
            
             DrawTextureV(obj[j].Land,obj[j].pos,WHITE);
            }
        }
    for(int i= 0; i<*psiz ; i++){
        static int val;
                val +=velocity;
                UpdatePath(&obj[i],(Vector2){0,val});
            DrawTextureV(obj[i].Land,obj[i].pos,WHITE);
        }


        void appendV2(Path* arr, Path ele) {
    if (*psiz >= MAX_PATHS) {
        *psiz = 0;
        flag1 = 1;  // if you're using this as a wraparound flag
    }
        arr[*psiz -1].latest = false;
        ele.latest = true;
    

    arr[*psiz] = ele;
    (*psiz)++;
    
   

    printf("psiz: %d\n", *psiz);
}

void append(Path* arr,Path ele){
    *psiz = *(psiz) +1;
    if(*psiz == 11){flag1 = 1;*psiz = 1;}

    if(*psiz != 11){(arr)[*(psiz)-1] = ele; }
      
    printf("seize+1:%d \n", *(psiz));
    

}
*/





