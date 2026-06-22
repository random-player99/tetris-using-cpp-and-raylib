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
    void reset();

    Sound rotateSound;
    Sound clearRowSound;
};