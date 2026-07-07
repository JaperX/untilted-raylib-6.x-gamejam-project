//This defines the functions for the cell struct
#include "../out/build/x64-Debug/_deps/raylib-src/src/raylib.h"
#include "cell.h"
#include "Vector2int.h"

Cell CreateCell(Vector2int position, int cellSize){
	Cell cell = { 0 };
	cell.size = cellSize; // Set the size of the cell
	cell.position = position; //represnts the top left corner of the cell
	cell.hexType = HEX_EMPTY; // Default hex type
	return cell;
}

void UpdateCell(Cell* cell, HexType hexType) {
	cell->hexType = hexType;
}

Cell GetCellAtPosition(Cell grid[], int gridSize, Vector2int position) {
	for (int i = 0; i < gridSize; i++) {
		Cell currentCell = grid[i];
		Vector2int cellPos = currentCell.position;
		if (cellPos.x == position.x && cellPos.y == position.y) {
			return currentCell;
		}
	}

	//unreachable - the cells should all exist
	Cell emptyCell = { 0 };
	printf("ERROR: No cell found at position (%d, %d)\n", position.x, position.y);
	exit(1); // Exit the program if no cell is found at the given position
	return emptyCell; // Return NULL if no cell is found at the given position
}