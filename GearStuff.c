#include"GearStuff.h"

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
