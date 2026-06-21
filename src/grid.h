#pragma once
#include <vector>
#include <raylib.h>

using namespace std;

class Grid{
public:
    Grid();
    int grid[20][10];

    void init();
    void draw();

    bool isCellOutside(int row, int col);
    bool isCellEmpty(int row, int col);
    int clearFullRows();
    
private:
    
    int rows, cols;
    int cellSize;
    vector<Color> colors;

    bool isRowFull(int row);
    void clearRow(int row);
    void moveRowDown(int row, int numRows);
};
