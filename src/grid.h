#ifndef GRID_H
#define GRID_H

#define GRID_COLUMNS 8
#define GRID_ROWS 7
#define CELL_SIZE 90 //pixels per cell

#include "cell.h"

typedef struct Grid {
    Cell cells[GRID_COLUMNS * GRID_ROWS]; //an array of the cells
    int rows;
    int columns;
    int cellSize;
    int count;

} Grid;


Grid CreateGrid(void);

bool CellAtPositionExists(Grid* grid, Vector2int position);
Cell* GetCellAtPosition(Grid* grid, Vector2int position);

bool AdjacentCellExists(Cell* cell, Direction direction);
Cell* GetAdjacentCell(Grid* grid, Cell* cell, Direction direction);

void DrawGameGrid(Grid* grid);

void DrawGridCellCoordinates(Grid* grid);

void ActivateCell(Grid* grid, Cell* cell);
void ActivateAllAdjacentCells(Grid* grid, Cell* startingCell);
bool CellHasAdjacentHexedCell(Grid* grid, Cell* cell, Direction direction);
Cell* GetAdjacentHexedCell(Grid* grid, Cell* cell, Direction direction);

//sets all the cells in the grid to unoccupied
//removes all hexes
void ResetGrid(Grid* grid);

void SetCellHeart(Grid* grid, int chosenCell);

void RemoveHeartFromCell(Grid* grid, Vector2int selectedPos);

#endif //GRID_H
