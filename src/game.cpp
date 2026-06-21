#include "game.h"
#include <random>

Game::Game(){
    grid = Grid();
    blocks = getAllBlocks();
    currentBlock = getRandomBlock();
    nextBlock = getRandomBlock();
    gameOver = false;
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
    currentBlock.draw();
}

void Game::handlingInput(){
    int keyPressed = GetKeyPressed();

    if(gameOver and keyPressed != 0){
        gameOver = false;
        reset();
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
    }
    
}

void Game::rotateBlockLeft()
{
    if(!gameOver){
        currentBlock.rotateLeft();
        if(isBlockOutside() or isValidMove()){
            currentBlock.rotateRight();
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
    grid.clearFullRows();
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
    while(isBlockOutside() == false and isValidMove() == true){
        currentBlock.move(1, 0);
    }

    currentBlock.move(-1, 0);

    lockBlock();
}

void Game::reset(){
    grid.init();
    blocks = getAllBlocks();
    currentBlock = getRandomBlock();
    nextBlock = getRandomBlock();
}