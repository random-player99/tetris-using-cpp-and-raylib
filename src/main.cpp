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

    
    Game game = Game();
    
    
    

    while(WindowShouldClose() == false){

        //update
        game.handlingInput();
        
        if(EventTriggered(0.3)){
            game.moveBlockDown();
        }
        

        //draw
        BeginDrawing();
        ClearBackground(darkBlue);

        game.draw();
        
    
        EndDrawing();
    }

    CloseWindow();
    return 0;
}