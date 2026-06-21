#pragma once

#include "grid.h"
#include "blocks.cpp"

class Game{
public:
    Game();
    Block getRandomBlock();
    std::vector<Block> getAllBlocks();
    Grid grid;
    bool gameOver;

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

    bool isBlockOutside();
    void lockBlock();
    bool isValidMove();
    void reset();
};