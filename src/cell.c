//This defines the functions for the cell struct
#include "../out/build/x64-Debug/_deps/raylib-src/src/raylib.h"
#include "cell.h"

Cell CreateCell(Vector2 position, int cellSize){
	Cell cell = { 0 };
	cell.size = cellSize; // Set the size of the cell
	cell.position = position; //represnts the top left corner of the cell
	cell.hexType = HEX_EMPTY; // Default hex type
	return cell;
}

void UpdateCell(Cell* cell, HexType hexType) {
	cell->hexType = hexType;
}
