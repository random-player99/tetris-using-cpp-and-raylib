#include "grid.h"
#include <iostream>
#include "colors.h"

using namespace std;

Grid::Grid(){

    rows = 20;
    cols = 10;
    cellSize = 30;
    colors = getCellColors();
    init();
}

void Grid::init(){
    for(int row = 0; row<rows; ++row){
        for(int col = 0; col <cols; ++col){
            grid[row][col] = 0;
        }
    }
}


void Grid::draw(){
    for(int row = 0; row<rows; ++row){
        for(int col = 0; col <cols; ++col){
            int cellValue = grid[row][col];
            DrawRectangle(col*cellSize+11, row*cellSize+11, cellSize-1, cellSize-1, colors[cellValue]); 
        }
    }
}

bool Grid::isCellOutside(int row, int col)
{
    if(row >= 0 and row < rows and col >= 0 and col < cols){
        return false;
    }

    else{
        return true;
    }
}

bool Grid::isCellEmpty(int row, int col)
{
    if(grid[row][col] == 0){
        return true;
    }

    return false;
}

bool Grid::isRowFull(int row)
{
    for(int col = 0; col < cols; ++col){
        if(grid[row][col] == 0){
            return false;
        }
    }
    return true;
}

void Grid::clearRow(int row)
{
    for(int col = 0; col < cols; ++col){
        grid[row][col] = 0;
    }
}

void Grid::moveRowDown(int row, int numRows)
{
    for(int col = 0; col < cols; ++col){
        grid[row+numRows][col] = grid[row][col];
        grid[row][col] = 0;
    }
}

int Grid::clearFullRows(){
    int completed = 0;
    for(int row = rows-1; row >= 0; --row){
        if(isRowFull(row)){
            clearRow(row);
            ++completed;
        }
        else if(completed > 0){
            moveRowDown(row, completed);
        }
    }
    return completed;
}

