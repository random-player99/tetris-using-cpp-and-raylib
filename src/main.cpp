#include "raylib.h"
#include <iostream>
#include "game.h"


using namespace std;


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
    
    Game game = Game();
    
    
    

    while(WindowShouldClose() == false){

        UpdateMusicStream(game.music);

        //update
        game.handlingInput();
        
        if(EventTriggered(0.3)){
            game.moveBlockDown();
        }
        

        //draw
        BeginDrawing();
        ClearBackground(darkBlue);

        DrawTextEx(font, "SCORE", {365, 15}, 38, 2, WHITE);
        DrawTextEx(font, "NEXT", {370, 150}, 38, 2, WHITE);
        if(game.gameOver){
            DrawTextEx(font, "GAME OVER", {320, 410}, 38, 2, WHITE);
        }

        DrawRectangleRounded({320, 55, 170, 60}, 0.3, 6, lightBlue);

        char scoreText[10];
        sprintf(scoreText, "%d", game.score);
        Vector2 scoreTextSize = MeasureTextEx(font, scoreText, 38, 2);
        
        DrawTextEx(font, scoreText, {320+(170-scoreTextSize.x)/2, 65}, 38, 2, WHITE);

        DrawRectangleRounded({320, 195, 170, 180}, 0.3, 6, lightBlue);
        
        game.draw();
        
    
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
