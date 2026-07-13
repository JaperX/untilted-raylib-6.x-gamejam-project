//This defines the functions for the cell struct
#include "raylib.h"
#include "cell.h"
#include "Vector2int.h"
#include <stdlib.h>
#include <stdio.h>
#include "grid.h"

Cell CreateCell(Vector2int coordinate, int cellSize){
	Cell cell = { 0 };
	cell.size = cellSize; // Set the size of the cell
	cell.coordinate = coordinate; //the coordinate representaiton of the cell
	cell.hexType = HEX_EMPTY; // Default hex type
	cell.isOccupied = false;
	cell.hexSprite = (Texture2D){ 0 }; // Initialize hex texture to an empty texture
	cell.isActive = false;
	cell.hasHeartPickup = false;
	return cell;
}

void UpdateCellHexType(Cell* cell, HexType hexType, Texture2D sprite) {
	//change the type
	cell->hexType = hexType;
	
	//set the sprite
	if (hexType == HEX_EMPTY) cell->hexSprite = (Texture2D){ 0 };
	cell->hexSprite = sprite;
}

void RemoveHexFromCell(Cell* cell) {
	cell->hexType = HEX_EMPTY;
	cell->hexSprite = (Texture2D){ 0 };
}

void SetCellActive(Cell* cell, bool active) {
	cell->isActive = active;
}

Vector2int GetCellPosition(const Cell* cell) {
	if (cell == NULL) {
		exit(1); // Exit the program if cell is NULL
	}
	return cell->coordinate;
}


bool IsCellOccupied(Cell* cell) {
	return cell->isOccupied;
}

void SetCellOccupied(Cell* cell, bool occupied) {
	if (!cell) return;
	cell->isOccupied = occupied;
}

bool CellHasHex(const Cell* cell) {
    if (cell == NULL) return false;
    return cell->hexType != HEX_EMPTY;
}

void DrawCell(Cell* cell, int cellSize) {
	if (!cell) return;
	if (!CellHasHex(cell)) return;

	if (cell->hexType == HEX_EMPTY) return;

	// If the cell has a hex, but no sprite, log an error and exit
	if (cell->hexSprite.id == 0) {
		printf("ERROR: cell has a HEX, but no sprite\n");
		return;
	}

	Vector2 drawPos = {
		cell->coordinate.x * cellSize + (cellSize - cell->hexSprite.width) / 2.0f,
		cell->coordinate.y * cellSize + (cellSize - cell->hexSprite.height) / 2.0f
	};

	//if its active highlight it
	if (cell->isActive) {
		//highlight the background
		DrawRectangleLines(
			cell->coordinate.x * cell->size,
			cell->coordinate.y * cell->size,
			cell->size,
			cell->size,
			WHITE
		);

		//draw the hex texture
		DrawTextureV(cell->hexSprite, drawPos, PINK);
	}

	else {
		DrawTextureV(cell->hexSprite, drawPos, RED);
	}


}



//TODO
//void SetHexInCell(Cell* cell, HexType hexType);
