#pragma once
#include "position.h"
#include <vector>
#include <map>
#include "colors.h"


class Block{
public:
    Block();
    int id;
    std::map<int, std::vector<Position>> cells;

    std::vector<Position> getCellPosition();

    void draw(int offsetX, int offsetY);
    void move(int rows, int cols);
    void rotateRight();
    void rotateLeft();
    

private:
    int cellSize;
    int rotationState;
    std::vector<Color> colors;
    int rowOffset, colOffset;
};