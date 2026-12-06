#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include "raylib.h"
#include "raymath.h"
#include "rcamera.h"

#if defined(__EMSCRIPTEN__)
#include <emscripten/emscripten.h>
#endif

#define BLOCKTYPE 0
#define HUCRETYPE 1
#define BASETYPE 2

#define BASE_AMOUNT 3

#define REMOVEBLOCK_AMOUNT 20
#define FINISH_SCORE 40

typedef struct Entity Entity;

typedef struct Platform {
    bool isEmpty;
    int layer;
    Vector3 pos;
    Vector3 size;
    Entity *top;
} Platform;

typedef struct Block {
    Color color;
    Entity *inBaseNext;
    Entity *inBlocksNext;
    Entity *inBlocksPrevious;
    Entity *place;
    bool isAvailable;
} Block;

typedef struct Entity {
    int type;
    Vector3 pos;
    Vector3 size;
    Platform platform;
    Block block;
} Entity;

Ray ray = { 0 };                    // Picking line ray
    Entity *selectedItem;
    RayCollision currentRay = { 0 };
const int screenWidth = 1920;
    const int screenHeight = 1080;

Entity *topBlock;
int blockSize = 0;
Entity Baseler[BASE_AMOUNT];
Entity Hucreler[14];
int gameFinished = 0;
int gameScore = 0;
int gameLevel = 0;

void fillTheBase(Entity *base);
void carryAllBaseToPlatform(Entity *place1, Entity *place2);
void comparePlaces(Entity *base1, Entity *base2);
void carryToPlaceFromPlace(Entity *base1, Entity *base2);
void createEntities();
void createPlatform(int a,float x, float y, float z);
void createBase(float x, float y, float z);
void createBlock(Color color, Entity *base);
void carryToPlace(Entity *blok, Entity *base);
void removeTopFromPlace(Entity *base);
void checkNeighbours(Entity *mainPlat);
int getSizeOfTopColor(Entity *base);
bool isSameColor(Color x, Color y);
void clearEntities();


void fillTheBase(Entity *base){
    int obj1_amount;
    int obj2_amount;
    int obj3_amount;
    int obj1_color;
    int obj2_color;
    int obj3_color;
    if (gameLevel == 1){
        obj1_amount= (rand() % 6);
        obj2_amount= 5-obj1_amount;
        obj3_amount= 0;
        obj1_color= (rand() % 5)+1;
        obj2_color= (rand() % 5)+1;
        obj3_color= (rand() % 5)+1;
    }else if (gameLevel == 2){
        obj1_amount= (rand() % 6);
        obj2_amount= (rand() % (6-obj1_amount));
        obj3_amount= 5-obj2_amount-obj1_amount;
        obj1_color= (rand() % 6)+1;
        obj2_color= (rand() % 6)+1;
        obj3_color= (rand() % 6)+1;
    }
    Color obj1;
    Color obj2;
    Color obj3;

    if (obj1_color == 1) obj1=RED;
    else if (obj1_color == 2) obj1=GREEN;
    else if (obj1_color == 3) obj1=BLUE;
    else if (obj1_color == 4) obj1=PURPLE;
    else if (obj1_color == 5) obj1=YELLOW;
    else if (obj1_color == 6) obj1=DARKGRAY;

    if (obj2_color == 1) obj2=RED;
    else if (obj2_color == 2) obj2=GREEN;
    else if (obj2_color == 3) obj2=BLUE;
    else if (obj2_color == 4) obj2=PURPLE;
    else if (obj2_color == 5) obj2=YELLOW;
    else if (obj2_color == 6) obj2=DARKGRAY;

    if (obj3_color == 1) obj3=RED;
    else if (obj3_color == 2) obj3=GREEN;
    else if (obj3_color == 3) obj3=BLUE;
    else if (obj3_color == 4) obj3=PURPLE;
    else if (obj3_color == 5) obj3=YELLOW;
    else if (obj3_color == 6) obj3=DARKGRAY;

    int i;
    for (i=0; i<obj1_amount; i++){
        createBlock(obj1,base);
    }
    for (i=0; i<(obj2_amount); i++){
        createBlock(obj2,base);
    }
    for (i=0; i<(obj3_amount); i++){
        createBlock(obj3,base);
    }
}


bool isSameColor(Color x, Color y){
    if ( x.a== y.a && x.b==y.b && x.g==y.g && x.r==y.r ){
        return true;
    }else{return false;}
}

int getSizeOfTopColor(Entity *base){
    int amount = 0;
    Entity *temp = base->platform.top;
    Color currentColor = base->platform.top->block.color;
    while( temp !=NULL && isSameColor( temp->block.color,currentColor ) ){
        amount++;
        temp= temp->block.inBaseNext;
    }
    return amount;
}

void checkNeighbours(Entity *mainPlat){
    if (mainPlat == &Hucreler[0]){
        comparePlaces(&Hucreler[0],&Hucreler[2]);
        comparePlaces(&Hucreler[0],&Hucreler[4]);
    }
    if (mainPlat == &Hucreler[1]){
        comparePlaces(&Hucreler[1],&Hucreler[2]);
        comparePlaces(&Hucreler[1],&Hucreler[3]);
        comparePlaces(&Hucreler[1],&Hucreler[5]);
    }
    if (mainPlat == &Hucreler[2]){
        comparePlaces(&Hucreler[2],&Hucreler[0]);
        comparePlaces(&Hucreler[2],&Hucreler[1]);
        comparePlaces(&Hucreler[2],&Hucreler[4]);
        comparePlaces(&Hucreler[2],&Hucreler[5]);
        comparePlaces(&Hucreler[2],&Hucreler[6]);
    }
    if (mainPlat == &Hucreler[3]){
        comparePlaces(&Hucreler[3],&Hucreler[1]);
        comparePlaces(&Hucreler[3],&Hucreler[5]);
        comparePlaces(&Hucreler[3],&Hucreler[7]);
    }
    if (mainPlat == &Hucreler[4]){
        comparePlaces(&Hucreler[4],&Hucreler[0]);
        comparePlaces(&Hucreler[4],&Hucreler[2]);
        comparePlaces(&Hucreler[4],&Hucreler[6]);
        comparePlaces(&Hucreler[4],&Hucreler[8]);
    }
    if (mainPlat == &Hucreler[5]){
        comparePlaces(&Hucreler[5],&Hucreler[1]);
        comparePlaces(&Hucreler[5],&Hucreler[2]);
        comparePlaces(&Hucreler[5],&Hucreler[3]);
        comparePlaces(&Hucreler[5],&Hucreler[6]);
        comparePlaces(&Hucreler[5],&Hucreler[7]);
        comparePlaces(&Hucreler[5],&Hucreler[9]);
    }
    if (mainPlat == &Hucreler[6]){
        comparePlaces(&Hucreler[6],&Hucreler[2]);
        comparePlaces(&Hucreler[6],&Hucreler[4]);
        comparePlaces(&Hucreler[6],&Hucreler[5]);
        comparePlaces(&Hucreler[6],&Hucreler[8]);
        comparePlaces(&Hucreler[6],&Hucreler[9]);
        comparePlaces(&Hucreler[6],&Hucreler[10]);
    }
    if (mainPlat == &Hucreler[7]){
        comparePlaces(&Hucreler[7],&Hucreler[3]);
        comparePlaces(&Hucreler[7],&Hucreler[5]);
        comparePlaces(&Hucreler[7],&Hucreler[9]);
        comparePlaces(&Hucreler[7],&Hucreler[11]);
    }
    if (mainPlat == &Hucreler[8]){
        comparePlaces(&Hucreler[8],&Hucreler[4]);
        comparePlaces(&Hucreler[8],&Hucreler[6]);
        comparePlaces(&Hucreler[8],&Hucreler[10]);
        comparePlaces(&Hucreler[8],&Hucreler[12]);
    }
    if (mainPlat == &Hucreler[9]){
        comparePlaces(&Hucreler[9],&Hucreler[5]);
        comparePlaces(&Hucreler[9],&Hucreler[6]);
        comparePlaces(&Hucreler[9],&Hucreler[7]);
        comparePlaces(&Hucreler[9],&Hucreler[10]);
        comparePlaces(&Hucreler[9],&Hucreler[11]);
        comparePlaces(&Hucreler[9],&Hucreler[13]);
    }
    if (mainPlat == &Hucreler[10]){
        comparePlaces(&Hucreler[10],&Hucreler[6]);
        comparePlaces(&Hucreler[10],&Hucreler[8]);
        comparePlaces(&Hucreler[10],&Hucreler[9]);
        comparePlaces(&Hucreler[10],&Hucreler[12]);
        comparePlaces(&Hucreler[10],&Hucreler[13]);
    }
    if (mainPlat == &Hucreler[11]){
        comparePlaces(&Hucreler[11],&Hucreler[7]);
        comparePlaces(&Hucreler[11],&Hucreler[9]);
        comparePlaces(&Hucreler[11],&Hucreler[13]);
    }
    if (mainPlat == &Hucreler[12]){
        comparePlaces(&Hucreler[12],&Hucreler[8]);
        comparePlaces(&Hucreler[12],&Hucreler[10]);
    }
    if (mainPlat == &Hucreler[13]){
        comparePlaces(&Hucreler[13],&Hucreler[9]);
        comparePlaces(&Hucreler[13],&Hucreler[10]);
        comparePlaces(&Hucreler[13],&Hucreler[11]);
    }
}

void removeTopFromPlace(Entity *base){
    if (base->platform.top != NULL){
        Entity *temp = base->platform.top;
        if ( base->platform.layer == 1){
            base->platform.layer = 0;
            base->platform.isEmpty = true;
            base->platform.top = NULL;
        }else if ( base->platform.layer > 1 ){
            base->platform.layer--;
            base->platform.top= temp->block.inBaseNext;
        }
    }
}

void carryToPlace(Entity *blok, Entity *base){
    if (blok->block.place != base){
        blok->block.place= base;
        blok->pos= base->pos;
        blok->pos.y= 0.15f + (base->platform.layer * 0.15f);
        blok->block.inBaseNext= NULL;
        if (base->platform.isEmpty){
            base->platform.isEmpty= false;
            base->platform.layer= 1;
            base->platform.top= blok;
        }else{
            base->platform.layer++;
            blok->block.inBaseNext= base->platform.top;
            base->platform.top = blok;
        }
    }
}

void createBlock(Color color,Entity *base){
    Entity *temp = (Entity *)malloc(sizeof(Entity));
    while (temp == NULL){
        temp = (Entity *)malloc(sizeof(Entity));
    }
    if (!blockSize){
        topBlock = temp;
    }else{
        temp->block.inBlocksNext= topBlock;
        topBlock->block.inBlocksPrevious= temp;
        topBlock= temp;
    }
    carryToPlace(temp,base);
    temp->size = (Vector3){1.0f, 1.0f, 0.15f};
    temp->type = BLOCKTYPE;
    temp->block.color= color;
    blockSize++;
}

void createPlatform(int a,float x, float y, float z){
    Hucreler[a].pos = (Vector3){x, y, z};
    Hucreler[a].size = (Vector3){1.0f, 1.0f, 0.15f};
    Hucreler[a].type = HUCRETYPE;
    Hucreler[a].platform.isEmpty = true;
    Hucreler[a].platform.layer = 0;
    Hucreler[a].platform.top = NULL;
}

void createEntities(){

    float nx= 3.0f;
    for (int n=0; n<BASE_AMOUNT;n++){
        nx+=2.0f;
        Baseler[n].pos = (Vector3){nx, 0.0f, 3.0f};
        Baseler[n].size = (Vector3){1.0f, 1.0f, 0.15f};
        Baseler[n].platform.isEmpty = true;
        Baseler[n].type = BASETYPE;
        Baseler[n].platform.layer = 0;
        Baseler[n].platform.top = NULL;
    }

    createPlatform(0,6.9f,0.0f,9.0f);
    createPlatform(1,6.9f,0.0f,12.0f);
    createPlatform(2,7.8f,0.0f,10.5f);
    createPlatform(3,7.8f,0.0f,13.5f);
    createPlatform(4,8.7f,0.0f,9.0f);
    createPlatform(5,8.7f,0.0f,12.0f);
    createPlatform(6,9.6f,0.0f,10.5f);
    createPlatform(7,9.6f,0.0f,13.5f);
    createPlatform(8,10.5f,0.0f,9.0f);
    createPlatform(9,10.5f,0.0f,12.0f);
    createPlatform(10,11.4f,0.0f,10.5f);
    createPlatform(11,11.4f,0.0f,13.5f);
    createPlatform(12,12.3f,0.0f,9.0f);
    createPlatform(13,12.3f,0.0f,12.0f);

    fillTheBase(&Baseler[0]);
    fillTheBase(&Baseler[1]);
}


/*void clearEntities(){
    Entity *deneme = (Entity *)malloc(BASE_AMOUNT * sizeof(Entity));
    Baseler = deneme;

    for (int m= 0; m<BASE_AMOUNT;m++){
        Baseler[m].platform.isEmpty = true;
        Baseler[m].platform.layer = 0;
        Baseler[m].platform.top = NULL;
    }
    for (int n= 0; n<14;n++){
        Hucreler[n].platform.isEmpty = true;
        Hucreler[n].platform.layer = 0;
        Hucreler[n].platform.top = NULL;
    }

    Entity *temp;
    while (topBlock != NULL){
        temp = topBlock;
        topBlock = topBlock->block.inBlocksNext;
        free(temp);
        blockSize--;
    }
    Entity *temp;
    while (topBlock != NULL){
        temp= topBlock;
        if (topBlock->block.inBlocksNext== NULL){
            topBlock= NULL;
            blockSize = 0;
        }else {
            topBlock = topBlock->block.inBlocksNext;
            blockSize--;
        }
        free(temp);
    }
} */



void carryToPlaceFromPlace(Entity *base1, Entity *base2){
    if (base1->platform.top != NULL && base2->platform.top != NULL){
        if ( isSameColor(base1->platform.top->block.color , base2->platform.top->block.color) ){
            Entity *temp= base2->platform.top;

            removeTopFromPlace(base2);
            carryToPlace(temp,base1);
            carryToPlaceFromPlace(base1,base2);
            checkNeighbours(base1);
            checkNeighbours(base2);
        }
    }
}

void comparePlaces(Entity *base1, Entity *base2){
    if (base1->platform.top != NULL && base2->platform.top != NULL){
        if ( isSameColor(base1->platform.top->block.color , base2->platform.top->block.color) ){

            int base1_amount = getSizeOfTopColor(base1);
            int base2_amount = getSizeOfTopColor(base2);

            if ( (base1_amount==base1->platform.layer && base2_amount== base2->platform.layer) || (base1_amount!=base1->platform.layer && base2_amount!= base2->platform.layer)){
                if (base1_amount >= base2_amount){
                    carryToPlaceFromPlace(base1,base2);
                }else {
                    carryToPlaceFromPlace(base2,base1);
                    }
            }else if (base1_amount==base1->platform.layer){
                carryToPlaceFromPlace(base1,base2);
            }else if (base2_amount== base2->platform.layer){
                carryToPlaceFromPlace(base2,base1);
            }
        }
    }

}

void carryAllBaseToPlatform(Entity *place1, Entity *place2){

    if ( (place1->type==BASETYPE && place2->type==HUCRETYPE) && (place1->platform.isEmpty == false && place2->platform.isEmpty == true)){
        place1->platform.isEmpty = true;
        place2->platform.isEmpty = false;
        place2->platform.layer = place1->platform.layer;
        place1->platform.layer = 0;

        Entity *temp= place1->platform.top;
        while(temp != NULL){
            temp->block.place= place2;
            temp->pos.x= place2->pos.x;
            temp->pos.z= place2->pos.z;
            temp = temp->block.inBaseNext;
        }
        place2->platform.top = place1->platform.top;
        place1->platform.top = NULL;

    }

}

bool showStartScreen = true;
bool showFailScreen = false;

void DrawStartScreen() {
    // 2D başlangıç ekranını çizin
    DrawText("HEXASORT GAME", (screenWidth - MeasureText("HEXASORT GAME", 200)) / 2, (int)(screenHeight * 0.2f), 200, LIME);
    DrawRectangle((screenWidth - MeasureText("KOLAY", 20)-300) / 2, screenHeight/2-20, 140, 50, GREEN);
    DrawText("KOLAY", (screenWidth - MeasureText("KOLAY", 20)-300) / 2+30, screenHeight/2, 20, WHITE);
    DrawRectangle((screenWidth - MeasureText("ZOR", 20)+300) / 2, screenHeight/2-20, 140, 50, ORANGE);
    DrawText("ZOR", (screenWidth - MeasureText("ZOR", 20)+300) / 2+50, screenHeight/2, 20, WHITE);
}

void DrawFailScreen() {
    // 2D başlangıç ekranını çizin
    DrawText("YOU LOSE", (screenWidth - MeasureText("YOU LOSE", 200)) / 2, (int)(screenHeight * 0.2f), 200, RED);
    DrawText("Tum hucreler doldugu icin kaybettiniz!", (screenWidth - MeasureText("Tum hucreler doldugu icin kaybettiniz!", 20)) / 2, screenHeight/2-80, 20, LIME);
    DrawText("Lobiye dönmek için tikla", (screenWidth - MeasureText("Lobiye dönmek için tikla", 20)) / 2, screenHeight/2-60, 20, LIME);
    DrawRectangle((screenWidth - MeasureText("LOBIYE DON", 20)) / 2, screenHeight/2-20, 140, 50, ORANGE);
    DrawText("LOBIYE DON", (screenWidth - MeasureText("LOBIYE DON", 20)) / 2+5, screenHeight/2, 20, WHITE);
}

void StartGame(Camera camera) {
    // 3D sahneyi başlatmak için gerekli kodu buraya ekleyin
    BeginMode3D(camera);

                    for (int i=0; i<14; i++){
                    if (selectedItem !=NULL && selectedItem->pos.x==Hucreler[i].pos.x && selectedItem->pos.y==Hucreler[i].pos.y && selectedItem->pos.z==Hucreler[i].pos.z)
                    {
                        DrawCylinder(Hucreler[i].pos, Hucreler[i].size.x, Hucreler[i].size.y, Hucreler[i].size.z,6, YELLOW);
                        DrawCylinderWires(Hucreler[i].pos, Hucreler[i].size.x, Hucreler[i].size.y, Hucreler[i].size.z,6, BLACK);

                    }
                    else
                    {
                        DrawCylinder(Hucreler[i].pos, Hucreler[i].size.x, Hucreler[i].size.y, Hucreler[i].size.z,6, LIGHTGRAY);
                        DrawCylinderWires(Hucreler[i].pos, Hucreler[i].size.x, Hucreler[i].size.y, Hucreler[i].size.z,6, BLACK);
                    }
                 }
                for (int n=0;n<BASE_AMOUNT;n++){
                    if (selectedItem !=NULL && selectedItem->pos.x==Baseler[n].pos.x && selectedItem->pos.y==Baseler[n].pos.y && selectedItem->pos.z==Baseler[n].pos.z)
                    {
                        DrawCylinder(Baseler[n].pos , Baseler[n].size.x, Baseler[n].size.y, Baseler[n].size.z,6, WHITE);
                        DrawCylinderWires(Baseler[n].pos , Baseler[n].size.x, Baseler[n].size.y+0.1f, Baseler[n].size.z+0.1f+(Baseler[n].size.z*Baseler[n].platform.layer),6, RED);
                    }
                    else
                    {
                        DrawCylinder(Baseler[n].pos , Baseler[n].size.x, Baseler[n].size.y, Baseler[n].size.z,6, WHITE);
                        DrawCylinderWires(Baseler[n].pos , Baseler[n].size.x, Baseler[n].size.y, Baseler[n].size.z,6, BLACK);
                    }
                }

                Entity *temp = topBlock;
                while (temp != NULL){
                    if (selectedItem !=NULL && selectedItem->pos.x==temp->pos.x && selectedItem->pos.y==temp->pos.y && selectedItem->pos.z==temp->pos.z)
                    {
                        DrawCylinder(temp->pos , temp->size.x, temp->size.y, temp->size.z,6, temp->block.color);
                        DrawCylinderWires(temp->pos , temp->size.x, temp->size.y, temp->size.z,6, RED);
                    }
                    else
                    {
                        DrawCylinder(temp->pos , temp->size.x, temp->size.y, temp->size.z,6, temp->block.color);
                        DrawCylinderWires(temp->pos , temp->size.x, temp->size.y, temp->size.z,6, BLACK);
                    }
                    temp = temp->block.inBlocksNext;
                }

    EndMode3D();
}

static Camera camera = { 0 };

static void UpdateDrawFrame(void) {
        // Başlat butonuna tıklanırsa
        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            Vector2 mousePoint = GetMousePosition();
            if (showStartScreen &&  CheckCollisionPointRec(mousePoint, (Rectangle){(screenWidth - MeasureText("KOLAY", 20)-300) / 2, screenHeight/2-20, 140, 50,})) {
                showStartScreen = false; // Başlangıç ekranını kapat
                gameLevel = 1;
                createEntities();
            }else if (showStartScreen &&  CheckCollisionPointRec(mousePoint, (Rectangle){(screenWidth - MeasureText("ZOR", 20)+300) / 2, screenHeight/2-20, 140, 50,})) {
                showStartScreen = false;
                gameLevel = 2;
                createEntities();
            }else if (showFailScreen&&  CheckCollisionPointRec(mousePoint, (Rectangle){(screenWidth - MeasureText("LOBIYE DON", 20)) / 2, screenHeight/2-20, 140, 50,})) {
                showStartScreen = true;
                showFailScreen = false;
            }
        }

        // Kamerayı güncelle
        if (!showStartScreen) {
        // Update
        //----------------------------------------------------------------------------------
                                 if (IsCursorHidden()) UpdateCamera(&camera, CAMERA_FIRST_PERSON);

                                // Toggle camera controls
                                if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT))
                                {
                                    if (IsCursorHidden()) EnableCursor();
                                    else DisableCursor();
                                }
        bool continueOuterLoop = true;
        while (continueOuterLoop){

        if (IsKeyPressed(KEY_F)){createEntities();}
        if (IsKeyPressed(KEY_M)){showFailScreen=true; showStartScreen=false;}
     //   if (IsKeyPressed(KEY_P)){clearEntities();}
        if (IsKeyPressed(KEY_Y)){fillTheBase(&Baseler[0]);
    fillTheBase(&Baseler[1]);}

        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
            ray = GetMouseRay(GetMousePosition(), camera);

            Entity *temp = topBlock;
            while (temp != NULL){
                currentRay = GetRayCollisionBox(ray,
                            (BoundingBox){(Vector3){ temp->pos.x - temp->size.x /2, temp->pos.y - temp->size.y/2, temp->pos.z - temp->size.z/2 },
                                          (Vector3){ temp->pos.x + temp->size.x/2, temp->pos.y + temp->size.y/2, temp->pos.z + temp->size.z/2 }});
                if (currentRay.hit==true){
                    if(selectedItem != NULL && selectedItem == temp->block.place){
                        currentRay.hit=false;
                        selectedItem= NULL;
                    }
                    else{
                        selectedItem = temp->block.place;
                    }
                    continueOuterLoop = false;
                    break;
                }
            temp = temp->block.inBlocksNext;
            }if (!continueOuterLoop) break;


            for (int i=0; i<14;i++){
                currentRay = GetRayCollisionBox(ray,
                            (BoundingBox){(Vector3){ Hucreler[i].pos.x - Hucreler[i].size.x /2, Hucreler[i].pos.y - Hucreler[i].size.y/2, Hucreler[i].pos.z - Hucreler[i].size.z/2 },
                                          (Vector3){ Hucreler[i].pos.x + Hucreler[i].size.x/2, Hucreler[i].pos.y + Hucreler[i].size.y/2, Hucreler[i].pos.z + Hucreler[i].size.z/2 }});
                if (currentRay.hit==true){
                    if (selectedItem == NULL){
                        selectedItem = &Hucreler[i];
                    }
                    else if (selectedItem == &Hucreler[i]) {
                        selectedItem = NULL;
                    }
                    else {
                        if(selectedItem->type==HUCRETYPE) selectedItem = &Hucreler[i];
                        else{   //-----------------------------------------------------------------------------
                            carryAllBaseToPlatform(selectedItem,&Hucreler[i]);   //                   Basenin bos bir platforma tasinma durumu
                            selectedItem = NULL;
                            checkNeighbours(&Hucreler[i]);



                            bool isEmpty= false;
                            for (int p=0; p<14;p++){
                                if (Hucreler[p].platform.top != NULL){
                                    if ( getSizeOfTopColor(&Hucreler[p]) >=REMOVEBLOCK_AMOUNT){
                                        gameScore += getSizeOfTopColor(&Hucreler[p]);
                                        Color currentColor = Hucreler[p].platform.top->block.color;
                                        Entity *temp = Hucreler[p].platform.top;
                                        Entity *freex = Hucreler[p].platform.top;
                                        while (temp != NULL){
                                            if (isSameColor(temp->block.color,currentColor)){
                                                if (topBlock == temp){
                                                    if (temp->block.inBlocksNext != NULL) temp->block.inBlocksNext->block.inBlocksPrevious= NULL;
                                                    topBlock= temp->block.inBlocksNext;
                                                }else{
                                                    temp->block.inBlocksPrevious->block.inBlocksNext= temp->block.inBlocksNext;
                                                    if (temp->block.inBlocksNext != NULL) temp->block.inBlocksNext->block.inBlocksPrevious= temp->block.inBlocksPrevious;
                                                }
                                                removeTopFromPlace(&Hucreler[p]);
                                                blockSize--;
                                                freex = temp;
                                                temp = temp->block.inBaseNext;
                                                free(freex);
                                            }else break;
                                        }
                                    }
                                }

                                if (Hucreler[p].platform.isEmpty) {
                                    isEmpty = true;
                                }
                            }
                            if (gameScore>=FINISH_SCORE){
                                gameFinished = 1;
                            }
                            if (!isEmpty){
                                gameFinished= -1;
                                showFailScreen = true;
                                /*Entity *temp= topBlock;
                                while (temp !=NULL){
                                    temp->block.color = RED;
                                    temp = temp->block.inBlocksNext;
                                }*/
                            }

                            isEmpty= true;
                            for (int p=0; p<BASE_AMOUNT;p++){
                                if (!Baseler[p].platform.isEmpty) {
                                    isEmpty = false;
                                    break;
                                }
                            }
                            if (isEmpty) {
                                fillTheBase(&Baseler[0]);
                                fillTheBase(&Baseler[1]);
                                fillTheBase(&Baseler[2]);
                            }


                        } //-----------------------------------------------------------------------------------
                    }
                    continueOuterLoop = false;
                    break;
                }
            }if (!continueOuterLoop) break;

        }continueOuterLoop=false;}
    }

        BeginDrawing();
        ClearBackground(BLACK);

        if (showStartScreen) {
            DrawStartScreen();
        }else if(showFailScreen){
            DrawFailScreen();
        }else {
            StartGame(camera);
            DrawText("Muzaffer MUT", 240, 10, 20, DARKGRAY);

            bool textcheck= false;
            Entity *temp = topBlock;
            while (temp != NULL){
                if (selectedItem !=NULL && selectedItem->pos.x==temp->pos.x && selectedItem->pos.y==temp->pos.y && selectedItem->pos.z==temp->pos.z) {textcheck=true; break;};
            temp = temp->block.inBlocksNext;
            }
            if ( textcheck && (gameFinished == 0) )DrawText("BOX SELECTED", (screenWidth - MeasureText("BOX SELECTED", 30)) / 2, (int)(screenHeight * 0.1f), 30, GREEN);
            else if (gameFinished== -1){
                DrawText("GAME OVER", (screenWidth - MeasureText("GAME OVER", 200)) / 2, (int)(screenHeight * 0.2f), 200, RED);
            }
            else if (gameFinished== 1){
                DrawText("YOU WIN", (screenWidth - MeasureText("YOU WIN", 200)) / 2, (int)(screenHeight * 0.2f), 200, GREEN);
            }
            else{
                for (int f=0; f<14;f++){
                    if (selectedItem !=NULL && selectedItem->pos.x==Hucreler[f].pos.x && selectedItem->pos.y==Hucreler[f].pos.y && selectedItem->pos.z==Hucreler[f].pos.z) {textcheck=true; break;};
                }
                if (textcheck)DrawText("HUCRE SELECTED", (screenWidth - MeasureText("BOX SELECTED", 30)) / 2, (int)(screenHeight * 0.1f), 30, GREEN);
                else DrawText("NO BOX", (screenWidth - MeasureText("BOX SELECTED", 30)) / 2, (int)(screenHeight * 0.1f), 30, GREEN);
            }

            DrawText(TextFormat("Game Score: %d",gameScore), screenWidth-MeasureText(TextFormat("Game Score: %d",gameScore), 31), 390, 30, GRAY);

            DrawText(TextFormat("SEVIYE : %s",(gameLevel==1) ? "KOLAY" : "ZOR" ), 10, 370, 50, GRAY);

            DrawFPS(10, 10);
        }

        EndDrawing();
}

int main() {
    srand(time(NULL));
    // Raylib penceresini oluşturun
    InitWindow(screenWidth, screenHeight, "Hexasort 3D");
#if !defined(__EMSCRIPTEN__)
    ToggleFullscreen();
#endif

    // Kamera tanımla
    camera.position = (Vector3){ 9.0f, 15.0f, 18.0f }; // Camera position
    camera.target = (Vector3){ 9.0f, -5.0f, 4.0f };      // Camera looking at point
    camera.up = (Vector3){ 0.0f, 1.0f, 0.0f };          // Camera up vector (rotation towards target)
    camera.fovy = 50.0f;                                // Camera field-of-view Y
    camera.projection = CAMERA_PERSPECTIVE;
                // Perspektif projeksiyon

#if defined(__EMSCRIPTEN__)
    emscripten_set_main_loop(UpdateDrawFrame, 0, 1);
#else
    SetTargetFPS(144); // Kare hızı sınırlama

    // Ana oyun döngüsü
    while (!WindowShouldClose()) {
        UpdateDrawFrame();
    }
#endif

    // Raylib penceresini kapat
    CloseWindow();


    return 0;
}
