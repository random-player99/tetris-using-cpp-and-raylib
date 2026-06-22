#include "game.h"
#include <random>

Game::Game(){
    grid = Grid();
    blocks = getAllBlocks();
    currentBlock = getRandomBlock();
    nextBlock = getRandomBlock();
    gameOver = false;
    score = 0;
    lastSoftDropTime = 0;

    InitAudioDevice();
    music = LoadMusicStream("sounds/music.mp3");
    PlayMusicStream(music);
    rotateSound = LoadSound("sounds/rotate.mp3");
    clearRowSound = LoadSound("sounds/clear.mp3");
}

Game::~Game(){
    UnloadMusicStream(music);
    UnloadSound(rotateSound);
    UnloadSound(clearRowSound);
    CloseAudioDevice();
}

Block Game::getRandomBlock(){

    if(blocks.empty()){
        blocks = getAllBlocks();
    }

    int randomIndex = rand() % blocks.size();
    Block block = blocks[randomIndex];
    blocks.erase(blocks.begin() + randomIndex);
    return block;
}

std::vector<Block> Game::getAllBlocks(){
    return {IBlock(), JBlock(), LBlock(), OBlock(), SBlock(), TBlock(), ZBlock()};
}

void Game::draw(){
    grid.draw();
    currentBlock.draw(11, 11);
    switch(nextBlock.id){
        case 3:
            nextBlock.draw(255, 210);
            break;
        case 4:
            nextBlock.draw(255, 255);
            break;
        default:
            nextBlock.draw(265, 250);
    }
}

void Game::handlingInput(){
    int keyPressed = GetKeyPressed();

    if(gameOver and keyPressed != 0){
        gameOver = false;
        reset();
    }

    if(!gameOver and IsKeyDown(KEY_DOWN)){
        double currentTime = GetTime();
        if(currentTime - lastSoftDropTime >= 0.20){
            moveBlockDown();
            lastSoftDropTime = currentTime;
        }
        
    }
    switch(keyPressed){
        case KEY_RIGHT:
            moveBlockRight();
            break;
        case KEY_LEFT:
            moveBlockLeft();
            break;
        
        case KEY_UP:
            rotateBlockRight();
            break;

        case KEY_Z:
            rotateBlockLeft();
            break;

        case KEY_SPACE:
            hardDrop();
            break;
    }
}

void Game::moveBlockRight()
{
    if(!gameOver){
        currentBlock.move(0, 1);
        if(isBlockOutside() or isValidMove() == false){
            currentBlock.move(0, -1);
        }
    }
}

void Game::moveBlockLeft()
{
    if(!gameOver){
        currentBlock.move(0, -1);
        if(isBlockOutside() or isValidMove() == false){
            currentBlock.move(0, 1);
        }
    }
    
}

void Game::moveBlockDown()
{
    if(!gameOver){
        currentBlock.move(1, 0);
        if(isBlockOutside() or isValidMove() == false){
            currentBlock.move(-1, 0);
            lockBlock();
        }

        else{
            if(IsKeyDown(KEY_DOWN)){
                score+=1;
            }
        }
    }
    
}


bool Game::isBlockOutside()
{
    std::vector<Position> tiles = currentBlock.getCellPosition();
    for(Position item : tiles){
        if(grid.isCellOutside(item.row, item.col)){
            return true;
        }
    }
    return false;
}

void Game::rotateBlockRight()
{
    if(!gameOver){
        currentBlock.rotateRight();
        if(isBlockOutside() or isValidMove() == false){
            currentBlock.rotateLeft();
        }
        else{
            PlaySound(rotateSound);
        }
    }
    
}

void Game::rotateBlockLeft()
{
    if(!gameOver){
        currentBlock.rotateLeft();
        if(isBlockOutside() or isValidMove() == false){
            currentBlock.rotateRight();
        }
        else{
            PlaySound(rotateSound);
        }
    }
    
}

void Game::lockBlock(){
    std::vector<Position> tiles = currentBlock.getCellPosition();
    for(Position item : tiles){
        grid.grid[item.row][item.col] = currentBlock.id;
    }

    currentBlock = nextBlock;
    if(isValidMove() == false){
        gameOver = true;
    }
    nextBlock = getRandomBlock();
    int rowsCleared = grid.clearFullRows();
    if(rowsCleared>0){

        switch(rowsCleared){
            case 1: score += 100;
                break;
            case 2: score += 300;
                break;
            case 3: score += 500;
                break;
            case 4: score += 800;
                break;
            default: break;
        }
        PlaySound(clearRowSound);
    }
}

bool Game::isValidMove(){
    std::vector<Position> tiles = currentBlock.getCellPosition();
    for(Position item : tiles){
        if(grid.isCellEmpty(item.row, item.col) == false){
            return false;
        }

    }
    return true;
}

void Game::hardDrop(){
    int dropDistance = 0;
    while(isBlockOutside() == false and isValidMove() == true){
        currentBlock.move(1, 0);
        ++dropDistance;
    }

    currentBlock.move(-1, 0);

    score += (dropDistance -1)*2;

    lockBlock();
}

void Game::reset(){
    grid.init();
    blocks = getAllBlocks();
    currentBlock = getRandomBlock();
    nextBlock = getRandomBlock();
    score = 0;
    lastSoftDropTime = 0;
}