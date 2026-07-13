#include "grid.h"
#include "direction.h"
#include <stdio.h>
#include <stdlib.h>

Grid CreateGrid(void) {
    Grid grid = { 0 };
    grid.rows = GRID_ROWS;
    grid.columns = GRID_COLUMNS;
    grid.cellSize = CELL_SIZE;
    grid.count = GRID_ROWS * GRID_COLUMNS;

    int index = 0;
    for (int row = 0; row < GRID_ROWS; row++) {
        for (int col = 0; col < GRID_COLUMNS; col++) {
            grid.cells[index] = CreateCell((Vector2int) {col, row}, CELL_SIZE);
            index++;
        }
    }

    return grid;
}

bool CellAtPositionExists(Grid* grid, Vector2int position){
    if (!grid) return false;
    int row = position.y;
    int col = position.x;
    if (row < 0 || row >= grid->rows) return false;
    if (col < 0 || col >= grid->columns) return false;
    return true;
}

Cell* GetCellAtPosition(Grid* grid, Vector2int position)
{
    if (!CellAtPositionExists(grid, position)) return NULL;
    int index = position.y * grid->columns + position.x;
    return &grid->cells[index];
}



bool AdjacentCellExists(Cell* cell, Direction direction) {
    if (!cell) return false;

    Vector2int cellPos = cell->coordinate;

    switch (direction) {
    case(DIR_UP):
        return cellPos.y > 0;
    case(DIR_DOWN):
        return cellPos.y < GRID_ROWS - 1;
    case(DIR_LEFT):
        return cellPos.x > 0;
    case(DIR_RIGHT):
        return cellPos.x < GRID_COLUMNS - 1;
    case(DIR_NONE):
        return true;
    }

    return true;
}


Cell* GetAdjacentCell(Grid* grid, Cell* cell, Direction direction) {
    if (!AdjacentCellExists(cell, direction)) return NULL;

    Vector2int cellPos = cell->coordinate;
    switch (direction) {
    case(DIR_UP):    return GetCellAtPosition(grid, (Vector2int) { cellPos.x, cellPos.y - 1 });
    case(DIR_DOWN):  return GetCellAtPosition(grid, (Vector2int) { cellPos.x, cellPos.y + 1 });
    case(DIR_LEFT):  return GetCellAtPosition(grid, (Vector2int) { cellPos.x - 1, cellPos.y });
    case(DIR_RIGHT): return GetCellAtPosition(grid, (Vector2int) { cellPos.x + 1, cellPos.y });
    default:         return cell;
    }
}

void DrawGameGrid(Grid* grid) 
{
    for (int i = 0; i < grid->count; i++) {
        Cell* currentCell = &grid->cells[i];
        if (!(CellHasHex(currentCell))) continue;
        DrawCell(currentCell, CELL_SIZE);
    }
}

//TODO - if i can be bothered
void DrawGridCellCoordinates(Grid* grid) {
    return;
}

//given the grid, and a specific cell, activate that cell and all calls neighbouring it
void ActivateCell(Grid* grid, Cell* cell) {
    if (!grid || !cell) return;
    if (!CellHasHex(cell)) return;

    cell->isActive = true;
}

bool CellHasAdjacentHexedCell(Grid* grid, Cell* cell, Direction direction) {
    if (!grid || !cell) return false;

    Vector2int cellCoord = cell->coordinate;
    switch (direction) {
    case DIR_UP: 
        return CellHasHex(GetCellAtPosition(grid, (Vector2int) { cellCoord.x, cellCoord.y - 1 }));
    case DIR_DOWN:
        return CellHasHex(GetCellAtPosition(grid, (Vector2int) { cellCoord.x, cellCoord.y + 1 }));
    case DIR_LEFT:
        return CellHasHex(GetCellAtPosition(grid, (Vector2int) { cellCoord.x - 1, cellCoord.y }));
    case DIR_RIGHT:
        return CellHasHex(GetCellAtPosition(grid, (Vector2int) { cellCoord.x + 1, cellCoord.y }));
    }

    return false;
}

Cell* GetAdjacentHexedCell(Grid* grid, Cell* cell, Direction direction) {
    if (!CellHasAdjacentHexedCell(grid, cell, direction)) {
        printf("ERROR: called GetAdjacentHexes on a cell that doesnt have adjacent hexes for some reason");
        exit(1);
    }

    Vector2int cellCoord = cell->coordinate;
    switch (direction) {
    case DIR_UP:
        return GetCellAtPosition(grid, (Vector2int) { cellCoord.x, cellCoord.y -1 });
    case DIR_DOWN:
        return GetCellAtPosition(grid, (Vector2int) { cellCoord.x, cellCoord.y + 1});
    case DIR_LEFT:
        return GetCellAtPosition(grid, (Vector2int) { cellCoord.x - 1, cellCoord.y });
    case DIR_RIGHT:
        return GetCellAtPosition(grid, (Vector2int) { cellCoord.x + 1, cellCoord.y });
    }

    printf("ERROR: called GetAdjacentHexes on a cell that doesnt have adjacent hexes for some reason");
    exit(1);
    return NULL;
}

static void ActivateAllAdjacentCellsRecursive(Grid* grid, Cell* cell, bool visited[]) {
    if (!grid || !cell) return;
    if (!CellAtPositionExists(grid, cell->coordinate)) return;
    if (!CellHasHex(cell)) return;

    int index = cell->coordinate.y * grid->columns + cell->coordinate.x;
    if (visited[index]) return;
    visited[index] = true;

    ActivateCell(grid, cell);

    Direction directions[] = { DIR_UP, DIR_DOWN, DIR_LEFT, DIR_RIGHT };
    Vector2int cellCoord = cell->coordinate;

    for (int i = 0; i < 4; i++) {
        Vector2int adjacentCoord = cellCoord;

        switch (directions[i]) {
        case DIR_UP:
            adjacentCoord.y -= 1;
            break;
        case DIR_DOWN:
            adjacentCoord.y += 1;
            break;
        case DIR_LEFT:
            adjacentCoord.x -= 1;
            break;
        case DIR_RIGHT:
            adjacentCoord.x += 1;
            break;
        default:
            break;
        }

        Cell* adjacentCell = GetCellAtPosition(grid, adjacentCoord);
        ActivateAllAdjacentCellsRecursive(grid, adjacentCell, visited);
    }
}

//given a starting cell, will go through all connecting cells and activate them
void ActivateAllAdjacentCells(Grid* grid, Cell* startingCell) {
    if (!grid || !startingCell) return;
    if (!CellHasHex(startingCell)) return;

    bool visited[GRID_COLUMNS * GRID_ROWS] = { false };
    ActivateAllAdjacentCellsRecursive(grid, startingCell, visited);
}


void ResetGrid(Grid* grid) {
    for (int i = 0; i < grid->count; i++) {
        Cell* cell = &grid->cells[i];
        cell->isOccupied = false;
        RemoveHexFromCell(cell);
    }
}

void SetCellHeart(Grid* grid, int selectedCell) {
    Cell* cell = &grid->cells[selectedCell];
    cell->hasHeartPickup = true;
}

void RemoveHeartFromCell(Grid* grid, Vector2int selectedPos) {
    Cell* selectedCell = GetCellAtPosition(grid, selectedPos);
    selectedCell->hasHeartPickup = false;
}
