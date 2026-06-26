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
    void drawGhostPiece();
    void handlingInput(bool soundEnabled);

    void moveBlockRight();
    void moveBlockLeft();
    void moveBlockDown(bool soundEnabled);
    void rotateBlockRight(bool soundEnabled);
    void rotateBlockLeft(bool soundEnabled);
    void hardDrop(bool soundEnabled);
    void reset();

    void saveGame();
    bool loadGame();

private:
    std::vector<Block> blocks;
    Block currentBlock;
    Block nextBlock;

    double lastSoftDropTime;

    Block getRandomBlock();
    std::vector<Block> getAllBlocks();

    bool isBlockOutside();
    void lockBlock(bool soundEnabled);
    bool isValidMove();
    

    Sound rotateSound;
    Sound clearRowSound;
};