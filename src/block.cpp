#include "block.h"

Block::Block(){

    cellSize = 30;
    rotationState = 0;
    colors = getCellColors();

    rowOffset = 0;
    colOffset = 0;

    
}

void Block::draw(int offsetX, int offsetY){
    std::vector<Position> tiles = getCellPosition();
    for(Position item : tiles){
        DrawRectangle(item.col*cellSize+offsetX, item.row*cellSize+offsetY, cellSize-1, cellSize-1, colors[id]);
    }
}

void Block::drawGhostPiece(int offsetX, int offsetY){
    std::vector<Position> tiles = getCellPosition();
    for(Position item : tiles){
        DrawRectangle(item.col*cellSize+offsetX, item.row*cellSize+offsetY, cellSize-1, cellSize-1, ColorAlpha(colors[id], 0.3f));
    }
}

void Block::move(int rows, int cols){
    rowOffset += rows;
    colOffset += cols;
}



std::vector<Position> Block::getCellPosition(){
    std::vector<Position> tiles = cells[rotationState];
    std::vector<Position> movedTiles;
    for(Position item : tiles){
        Position newPos = Position(item.row+rowOffset, item.col+colOffset);
        movedTiles.push_back(newPos);
    }
    return movedTiles;
}


void Block::rotateRight()
{
    if(cells.empty()) return;
    rotationState = (rotationState + 1) % cells.size();
}

void Block::rotateLeft()
{
    if(cells.empty()) return;
    rotationState = (rotationState + cells.size() - 1) % cells.size();
}


