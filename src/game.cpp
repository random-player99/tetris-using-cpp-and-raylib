#include "game.h"
#include <random>
#include <fstream>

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
    return {LBlock(), JBlock(), IBlock(), OBlock(), SBlock(), TBlock(), ZBlock()};
}

void Game::draw(){
    grid.draw();

    drawGhostPiece();
    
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

void Game::drawGhostPiece(){
    if(gameOver){
        return;
    }

    Block ghostPiece = currentBlock;

    while(true){
        ghostPiece.move(1, 0);

        bool outside = false;
        bool obstructed = false;

        std::vector<Position> tiles = ghostPiece.getCellPosition();
        for(Position item : tiles){
            if(grid.isCellOutside(item.row, item.col)){
                outside = true;
                break;
            }

            if(!grid.isCellEmpty(item.row, item.col)){
                obstructed = true;
                break;
            }
        }

        if(outside or obstructed){
            ghostPiece.move(-1, 0);
            break;
        }
    }
    ghostPiece.drawGhostPiece(11, 11);
}

void Game::handlingInput(bool soundEnabled){
    int keyPressed = GetKeyPressed();


    if(!gameOver and IsKeyDown(KEY_DOWN)){
        double currentTime = GetTime();
        if(currentTime - lastSoftDropTime >= 0.20){
            moveBlockDown(soundEnabled);
            lastSoftDropTime = currentTime;
        }
        
    }
    if(gameOver == false){

        
        switch(keyPressed){
            case KEY_RIGHT:
                moveBlockRight();
                break;
            case KEY_LEFT:
                moveBlockLeft();
                break;
            
            case KEY_UP:
                rotateBlockRight(soundEnabled);
                break;

            case KEY_Z:
                rotateBlockLeft(soundEnabled);
                break;

            case KEY_SPACE:
                hardDrop(soundEnabled);
                break;
        }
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

void Game::moveBlockDown(bool soundEnabled)
{
    if(!gameOver){
        currentBlock.move(1, 0);
        if(isBlockOutside() or isValidMove() == false){
            currentBlock.move(-1, 0);
            lockBlock(soundEnabled);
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

void Game::rotateBlockRight(bool soundEnabled)
{
    if(!gameOver){
        currentBlock.rotateRight();
        if(isBlockOutside() or isValidMove() == false){
            currentBlock.rotateLeft();
        }
        else{
            if(soundEnabled){
                PlaySound(rotateSound);
            }
        }
    }
    
}

void Game::rotateBlockLeft(bool soundEnabled)
{
    if(!gameOver){
        currentBlock.rotateLeft();
        if(isBlockOutside() or isValidMove() == false){
            currentBlock.rotateRight();
        }
        else{
            if(soundEnabled){
                PlaySound(rotateSound);
            }
        }
    }
    
}

void Game::lockBlock(bool soundEnabled){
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
        if(soundEnabled){
            PlaySound(clearRowSound);
        }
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

void Game::hardDrop(bool soundEnabled){
    int dropDistance = 0;
    while(isBlockOutside() == false and isValidMove() == true){
        currentBlock.move(1, 0);
        ++dropDistance;
    }

    currentBlock.move(-1, 0);

    score += (dropDistance -1)*2;

    lockBlock(soundEnabled);
}

void Game::reset(){
    grid.init();
    blocks = getAllBlocks();
    currentBlock = getRandomBlock();
    nextBlock = getRandomBlock();
    score = 0;
    lastSoftDropTime = 0;
}

void Game::saveGame(){
    std::ofstream file("savegame.txt");
    if(file.is_open()){
        file << score << " " << gameOver << "\n";

        for(int row = 0; row < 20; ++row){
            for(int col = 0; col < 10; ++col){
                file << grid.grid[row][col] << " ";
            }
            file << '\n';
        }

        file << currentBlock.id << " " 
        << currentBlock.getRowOffset() << " "
        << currentBlock.getColOffset() << " "
        << currentBlock.getRotationState() << " "
        << nextBlock.id << '\n';
    }

    file.close();
}

bool Game::loadGame(){
    std::ifstream file("savegame.txt");
    if(!file.is_open()){
        return false;
    }

    file >> score >> gameOver;

    for(int row = 0; row < 20; ++row){
        for(int col = 0; col < 10; ++col){
            file >> grid.grid[row][col];
        }
    }

    int currentBlockId, currentRowOffset, currentColOffset, currentRotationState,nextBlockId;
    file >> currentBlockId >>currentRowOffset >> currentColOffset >> currentRotationState >> nextBlockId;

    std::vector<Block> allblocks = getAllBlocks();

    currentBlock = allblocks[(currentBlockId-1)%allblocks.size()];
    currentBlock.setOffsets(currentRowOffset, currentColOffset);
    currentBlock.setRotationState(currentRotationState);

    nextBlock = allblocks[(nextBlockId-1)%allblocks.size()];

    file.close();
    return true;
}