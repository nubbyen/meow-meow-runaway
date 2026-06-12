#include <raylib.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

//images loading
Image kittenImage;
Texture2D kittenTexture;
Image backgroundImage;
Texture2D backgroundTexture;
Music music;
Image toyImage;
Texture2D toyTexture;

//valubles
float timer = 0.0f;
float delay = 45.0f;
int toysCollected = 0;
bool timerHasEnded = false;
bool toyCaught = true;

int main(){
    InitWindow(800, 600, "meow meow runaway");
    SetTargetFPS(60);    
    srand(time(NULL));

    kittenImage = LoadImage("res/kitten.png");
    ImageResize(&kittenImage, 100, 100);
    kittenTexture = LoadTextureFromImage(kittenImage);

    toyImage = LoadImage("res/toy.png");
    ImageResize(&toyImage, 70, 70);
    toyTexture = LoadTextureFromImage(toyImage);
    UnloadImage(toyImage);

    backgroundImage = LoadImage("res/background.png");
    ImageResize(&backgroundImage, 800, 600);
    backgroundTexture = LoadTextureFromImage(backgroundImage);
    UnloadImage(backgroundImage);
    
    InitAudioDevice();
    music = LoadMusicStream("res/music.mp3");
    music.looping = true;

    Vector2 kittenPos = {350, 250};
    Vector2 toyPos = {0, 0};
    int kittenSpeed = 5;

    PlayMusicStream(music);
    while(!WindowShouldClose()){
        if(toyCaught){
            toyPos.x=rand()%730;
            toyPos.y=rand()%530;
            if(CheckCollisionRecs((Rectangle){kittenPos.x, kittenPos.y, 100 ,100}, (Rectangle){toyPos.x, toyPos.y, 70, 70})){
                continue;
            }
            toyCaught=false;
        }
        if(!timerHasEnded){
        //input
        if(IsKeyDown(KEY_W)){
            kittenPos.y -= kittenSpeed;
        }
        if(IsKeyDown(KEY_A)){
            kittenPos.x -= kittenSpeed;
        }
        if(IsKeyDown(KEY_S)){
            kittenPos.y += kittenSpeed;
        } 
        if(IsKeyDown(KEY_D)){
            kittenPos.x += kittenSpeed;
        }

        //collisons
        if(kittenPos.x<0){
            kittenPos.x=0;
        }
        if(kittenPos.x>700){
            kittenPos.x=700;
        }
        if(kittenPos.y<0){
            kittenPos.y=0;
        }
        if(kittenPos.y>500){
            kittenPos.y=500;
        }

        if(CheckCollisionRecs((Rectangle){kittenPos.x, kittenPos.y, 100 ,100}, (Rectangle){toyPos.x, toyPos.y, 70, 70})){
            toyCaught = true;
            toysCollected++;
        }

        //timer update
        if(timer>delay){
            timerHasEnded = true;
            StopMusicStream(music);
            ImageResize(&kittenImage, 300, 300);
            kittenTexture = LoadTextureFromImage(kittenImage);
            continue;
        }else{
            timer+=GetFrameTime();
            UpdateMusicStream(music);
        }

        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawTexture(backgroundTexture, 0, 0, WHITE);
        DrawTexture(toyTexture, toyPos.x, toyPos.y, WHITE);
        DrawTexture(kittenTexture, kittenPos.x, kittenPos.y, WHITE);
        DrawText("collect toys too feel better", 230, 25, 25, BLACK);
        DrawText(TextFormat("toys collected: %d", toysCollected), 200, 50, 20, BLACK);
        DrawText(TextFormat("time left: %.1f", delay-timer), 460, 50, 20, BLACK);
        EndDrawing();
        }else{
            BeginDrawing();
            ClearBackground(RAYWHITE);
            DrawText("times up", 340, 40, 30, BLACK);
            DrawText(TextFormat("toys collected: %d", toysCollected), 300, 90, 25, BLACK);
            DrawTexture(kittenTexture, 250, 150, WHITE);
            EndDrawing();
        }
    }

    UnloadImage(kittenImage);
    UnloadTexture(kittenTexture);
    UnloadTexture(backgroundTexture);
    UnloadMusicStream(music);
    CloseWindow();
    return 0;
}