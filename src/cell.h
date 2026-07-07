//this defines the struct for the grid
#include "../out/build/x64-Debug/_deps/raylib-src/src/raylib.h"
#include "Vector2int.h"
#ifndef CELL_H
#define CELL_H

typedef enum HexType
{
	HEX_EMPTY,
	HEX_SPREAD,
	HEX_HARM
} HexType;

typedef struct Cell
{
	Vector2int position; // Position of the cell
	HexType hexType;
	int size; // Size of the cell
} Cell;

Cell CreateCell(Vector2 position, int size);
void UpdateCell(Cell* cell, HexType hexType);

Cell GetCellAtPosition(Cell grid[], int maxCells, Vector2int position);


#endif // CELL_H