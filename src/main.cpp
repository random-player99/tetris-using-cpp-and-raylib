#include "raylib.h"
#include <iostream>
#include "game.h"


using namespace std;

enum GameState{
    STATE_MENU,
    STATE_GAMEPLAY,
    STATE_PAUSE,
    STATE_OPTIONS,
};

GameState currentState = STATE_MENU;

bool drawButton(Rectangle rect, const char* text, int fontSize, Font font, Color baseColor, Color hoverColor, Color textColor){
    Vector2 mousePos = GetMousePosition();
    bool hovered = CheckCollisionPointRec(mousePos, rect);

    DrawRectangleRounded(rect, 0.3f, 4, hovered ? hoverColor : baseColor);
    DrawRectangleRoundedLinesEx(rect, 0.3f, 4, 3, WHITE);

    Vector2 textSize = MeasureTextEx(font, text, fontSize, 2);
    float textX = rect.x + (rect.width - textSize.x)/2;
    float textY = rect.y + (rect.height - textSize.y)/2;

    DrawTextEx(font, text, {textX, textY}, fontSize, 2, textColor);

    return hovered and IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

double lastUpdateTime = 0;

bool EventTriggered(double interval){
    double currentTime = GetTime();
    if(currentTime - lastUpdateTime >= interval){
        lastUpdateTime = currentTime;
        return true;
    }
    return false;
}



int main(){

    Color darkBlue = {44, 44, 127, 255};

    InitWindow(500, 620, "Tetris");
    SetTargetFPS(60);

    Font font = LoadFont("font/monogram.ttf");
    Color hoverColor = { 85, 115, 210, 255 };
    
    Game game = Game();
    
    //define buttons
    float windowWidth = 500;
    float btnWidth = 200;
    float btnHeight = 50;
    float btnX = (windowWidth - btnWidth)/2;

    //menu
    Rectangle playBtn = {btnX, 220, btnWidth, btnHeight};
    Rectangle optionsBtn = {btnX, 295, btnWidth, btnHeight};

    //options
    Rectangle backBtn = {btnX, 400, btnWidth, btnHeight};

    //ingame
    Rectangle menuBtn = {320, 470, 170, 45};
    Rectangle pauseBtn = {320, 565, 170, 45};
    Rectangle resumeBtn = {320, 565, 170, 45};

    while(WindowShouldClose() == false){

        switch(currentState){
            case STATE_MENU:
                break;
            
            case STATE_GAMEPLAY:
                UpdateMusicStream(game.music);

                game.handlingInput();
        
                if(EventTriggered(0.3)){
                    game.moveBlockDown();
                }
                break;

            case STATE_PAUSE:
                break;
            
            case STATE_OPTIONS:
                break;
        }


        //draw
        BeginDrawing();
        ClearBackground(darkBlue);

        switch(currentState){
            case STATE_MENU:{
                Vector2 titleTextSize = MeasureTextEx(font, "TETRIS", 64, 2);
                float titleX = (windowWidth - titleTextSize.x)/2;
                DrawTextEx(font, "TETRIS", {titleX, 100}, 64, 2, WHITE);

                if(drawButton(playBtn, "PLAY", 28, font, lightBlue, hoverColor, WHITE)){
                    game.reset();
                    currentState = STATE_GAMEPLAY;
                }

                if(drawButton(optionsBtn, "OPTIONS", 28, font, lightBlue, hoverColor, WHITE)){
                    currentState = STATE_OPTIONS;
                }
                break;
            }
            case STATE_GAMEPLAY:{
                DrawTextEx(font, "SCORE", {365, 15}, 38, 2, WHITE);
                DrawTextEx(font, "NEXT", {370, 150}, 38, 2, WHITE);
                DrawRectangleRounded({320, 55, 170, 60}, 0.3, 6, lightBlue);
                DrawRectangleRounded({320, 195, 170, 180}, 0.3, 6, lightBlue);

                //score
                char scoreText[10];
                sprintf(scoreText, "%d", game.score);
                Vector2 scoreTextSize = MeasureTextEx(font, scoreText, 38, 2);
                
                DrawTextEx(font, scoreText, {320+(170-scoreTextSize.x)/2, 65}, 38, 2, WHITE);

                //pause
                if(drawButton(pauseBtn, "PAUSE", 24, font, lightBlue, hoverColor, WHITE)){
                    currentState = STATE_PAUSE;
                }

                //game over
                if(game.gameOver){
                    DrawTextEx(font, "GAME OVER", {320, 410}, 38, 2, WHITE);
                    
                    if(drawButton(menuBtn, "MENU", 24, font, lightBlue, hoverColor, WHITE)){
                        currentState = STATE_MENU;
                    }
                }
                game.draw();
                
                break;
            }

            case STATE_PAUSE:{
                DrawTextEx(font, "SCORE", {365, 15}, 38, 2, WHITE);
                DrawTextEx(font, "NEXT", {370, 150}, 38, 2, WHITE);
                DrawRectangleRounded({320, 55, 170, 60}, 0.3, 6, lightBlue);
                DrawRectangleRounded({320, 195, 170, 180}, 0.3, 6, lightBlue);

                //score
                char scoreText[10];
                sprintf(scoreText, "%d", game.score);
                Vector2 scoreTextSize = MeasureTextEx(font, scoreText, 38, 2);
                
                DrawTextEx(font, scoreText, {320+(170-scoreTextSize.x)/2, 65}, 38, 2, WHITE);
                game.draw();
                DrawTextEx(font, "PAUSED", {350, 410}, 38, 2, WHITE);

                if(drawButton(resumeBtn, "RESUME", 24, font, lightBlue, hoverColor, WHITE)){
                    currentState = STATE_GAMEPLAY;
                }

                break;
            }

            case STATE_OPTIONS:
                
                if(drawButton(backBtn, "BACK", 28, font, lightBlue, hoverColor, WHITE)){
                    currentState = STATE_MENU;
                }

                break;
        }

        
        
    
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
