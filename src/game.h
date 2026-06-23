#pragma once

#include "grid.h"
#include "blocks.cpp"

class Game{
public:
    Game();
    ~Game();

    Music music;
    
    Grid grid;
    bool gameOver;
    int score;
    

    void draw();
    void handlingInput();

    void moveBlockRight();
    void moveBlockLeft();
    void moveBlockDown();
    void rotateBlockRight();
    void rotateBlockLeft();
    void hardDrop();
    void reset();

private:
    std::vector<Block> blocks;
    Block currentBlock;
    Block nextBlock;

    double lastSoftDropTime;

    Block getRandomBlock();
    std::vector<Block> getAllBlocks();

    bool isBlockOutside();
    void lockBlock();
    bool isValidMove();
    

    Sound rotateSound;
    Sound clearRowSound;
};