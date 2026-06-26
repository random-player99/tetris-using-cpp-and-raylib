#include "raylib.h"
#include <iostream>
#include "game.h"
#include <algorithm>
#include <fstream>
#include <cstdio>


using namespace std;

vector<int> highscoreList;


enum GameState{
    STATE_MENU,
    STATE_COUNTDOWN,
    STATE_GAMEPLAY,
    STATE_PAUSE,
    STATE_HIGHSCORE,
    STATE_OPTIONS,
};

GameState currentState = STATE_MENU;

void saveHighscore(){
    ofstream file("highscore.txt");
    if(file.is_open()){
        for(size_t i = 0; i < 5 and i < highscoreList.size(); ++i){
            file << highscoreList[i] << '\n';
        }
    }
}

void loadHighscore(){
    highscoreList.clear();
    ifstream file("highscore.txt");

    if(file.is_open()){
        int val;
        while(file >> val){
            highscoreList.push_back(val);
        }
        file.close();
    }

    while(highscoreList.size()<5){
        highscoreList.push_back(0);
    }

    sort(highscoreList.begin(), highscoreList.end(), greater<int>());
}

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
    Rectangle newGameBtn = {btnX, 200, btnWidth, btnHeight};
    Rectangle loadGameBtn = {btnX, 275, btnWidth, btnHeight};
    Rectangle highscoreBtn = {btnX, 350, btnWidth, btnHeight};
    Rectangle optionsBtn = {btnX, 425, btnWidth, btnHeight};

    //options
    Rectangle soundToggleBtn = {btnX, 200, btnWidth, btnHeight};
    Rectangle musictogglebtn = {btnX, 275, btnWidth, btnHeight};
    Rectangle backBtn = {btnX, 400, btnWidth, btnHeight};

    //ingame
    Rectangle menuBtn = {320, 450, 170, 45};
    Rectangle pauseBtn = {320, 565, 170, 45};
    Rectangle resumeBtn = {320, 565, 170, 45};

    bool showLoadError = false;
    float errorTimer = 0;

    bool soundEnabled = true;
    bool musicEnabled = true;

    float countdownTimer = 0;
    int countdownValue = 3;

    loadHighscore();

    while(WindowShouldClose() == false){

        switch(currentState){
            case STATE_MENU:
                break;

            case STATE_COUNTDOWN:
                if(musicEnabled){
                    UpdateMusicStream(game.music);
                }
                

                if(GetTime()-countdownTimer >= 1.0f){
                    --countdownValue;
                    countdownTimer = GetTime();

                    if(countdownValue <= 0){
                        currentState = STATE_GAMEPLAY;
                    }
                }
                break;
            
            case STATE_GAMEPLAY:
                if(musicEnabled){
                    UpdateMusicStream(game.music);
                }

                game.handlingInput(soundEnabled);
        
                if(EventTriggered(0.3)){
                    game.moveBlockDown(soundEnabled);
                }
                break;

            case STATE_PAUSE:
                break;
            
            case STATE_HIGHSCORE:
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

                if(drawButton(newGameBtn, "NEW GAME", 28, font, lightBlue, hoverColor, WHITE)){
                    game.reset();
                    remove("savegame.txt");
                    currentState = STATE_GAMEPLAY;
                }

                if(drawButton(loadGameBtn, "LOAD GAME", 28, font, lightBlue, hoverColor, WHITE)){
                    if(game.loadGame()){
                        currentState = STATE_COUNTDOWN;
                        countdownTimer = GetTime();
                        countdownValue = 3;
                    }
                    else{
                        showLoadError = true;
                        errorTimer = GetTime();
                    }
                }

                if(drawButton(highscoreBtn, "HIGHSCORE", 28, font, lightBlue, hoverColor, WHITE)){
                    currentState = STATE_HIGHSCORE;
                }

                if(drawButton(optionsBtn, "OPTIONS", 28, font, lightBlue, hoverColor, WHITE)){
                    currentState = STATE_OPTIONS;
                }
                

                if(showLoadError){
                    if(GetTime()-errorTimer <=2.0f){
                        Vector2 errorTextSize = MeasureTextEx(font, "NO SAVE FILE FOUND!", 20, 2);
                        float errorTextX = (windowWidth - errorTextSize.x)/2;

                        DrawTextEx(font, "NO SAVE FILE FOUND!", {errorTextX, 525}, 20, 2, RED);
                    }
                    else{
                        showLoadError = false;
                    }
                }
                break;
            }

            case STATE_COUNTDOWN:{
                DrawTextEx(font, "SCORE", {365, 15}, 38, 2, WHITE);
                DrawTextEx(font, "NEXT", {370, 150}, 38, 2, WHITE);
                DrawRectangleRounded({320, 55, 170, 60}, 0.3, 6, lightBlue);
                DrawRectangleRounded({320, 195, 170, 180}, 0.3, 6, lightBlue);

                char scoreText[10];
                sprintf(scoreText, "%d", game.score);
                Vector2 scoreTextSize = MeasureTextEx(font, scoreText, 38, 2);
                DrawTextEx(font, scoreText, {320+(170-scoreTextSize.x)/2, 65}, 38, 2, WHITE);
                
                game.draw();

                char countStr[2];
                sprintf(countStr, "%d", countdownValue);
                
                Vector2 countTextSize = MeasureTextEx(font, countStr, 80, 2);
                float countTextX = 11 + (300-countTextSize.x)/2;
                float countTextY = 11 + (600-countTextSize.y)/2;

                
                DrawRectangle(11, 11, 300, 600, ColorAlpha(darkGrey, 0.8f));
                DrawTextEx(font, countStr, {countTextX, countTextY-10}, 80, 2, WHITE);
                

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
                    game.saveGame();
                    currentState = STATE_PAUSE;
                }

                //game over
                if(game.gameOver){
                    DrawTextEx(font, "GAME OVER", {320, 390}, 38, 2, WHITE);
                    
                    if(drawButton(menuBtn, "MENU", 24, font, lightBlue, hoverColor, WHITE)){
                        highscoreList.push_back(game.score);
                        sort(highscoreList.begin(), highscoreList.end(), greater<int>());

                        if(highscoreList.size() > 5){
                            highscoreList.resize(5);
                        }

                        saveHighscore();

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
                DrawTextEx(font, "PAUSED", {350, 390}, 38, 2, WHITE);

                if(drawButton(menuBtn, "MENU", 24, font, lightBlue, hoverColor, WHITE)){
                    currentState = STATE_MENU;
                }

                if(drawButton(resumeBtn, "RESUME", 24, font, lightBlue, hoverColor, WHITE)){
                    currentState = STATE_GAMEPLAY;
                }

                
                break;
            }

            case STATE_HIGHSCORE:{
                Vector2 titleSize = MeasureTextEx(font, "LEADERBOARD", 64, 2);
                float titleX = (windowWidth - titleSize.x)/2;
                DrawTextEx(font, "LEADERBOARD", {titleX, 100}, 64, 2, WHITE);

                DrawLineEx({titleX, 100+titleSize.y+5}, {titleX + titleSize.x, 100+titleSize.y+5}, 3, WHITE);

                for(int i = 0; i < 5; ++i){
                    int displayScore = (i < (int)highscoreList.size()) ? highscoreList[i] : 0;

                    const char* suffix = (i ==0) ? "st" : (i==1) ? "nd" : (i==2) ? "rd" : "th";
                    const char* rankText = TextFormat("%i%s", i+1, suffix);
                    const char* scoreText = TextFormat("%i", displayScore);

                    
                    DrawTextEx(font, rankText, {130, (float)200+(i*45)}, 35, 2, WHITE);
                    DrawTextEx(font, scoreText, {270, (float)200+(i*45)}, 35, 2, WHITE);

                }

                Rectangle highscoreBackBtn = {btnX, 500, btnWidth, btnHeight};
                if(drawButton(highscoreBackBtn, "BACK", 28, font, lightBlue, hoverColor, WHITE)){
                    currentState = STATE_MENU;
                }
                break;
            }

            case STATE_OPTIONS:{
                Vector2 optionsTextSize = MeasureTextEx(font, "OPTIONS", 64, 2);
                float titleX = (windowWidth-optionsTextSize.x)/2;
                DrawTextEx(font, "OPTIONS", {titleX, 100}, 64, 2, WHITE);

                const char* soundText = soundEnabled ? "SOUND: ON" : "SOUND: OFF";
                if(drawButton(soundToggleBtn, soundText, 28, font, lightBlue, hoverColor, WHITE)){
                    soundEnabled = !soundEnabled;
                }

                const char* musicText = musicEnabled ? "MUSIC: ON" : "MUSIC: OFF";
                if(drawButton(musictogglebtn, musicText, 28, font, lightBlue, hoverColor, WHITE)){
                    musicEnabled = !musicEnabled;

                }
                
                if(drawButton(backBtn, "BACK", 28, font, lightBlue, hoverColor, WHITE)){
                    currentState = STATE_MENU;
                }

                break;
            }
        }

        
        
    
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
