//this defines the struct for the grid
#include "raylib.h"
#include "Vector2int.h"
#ifndef CELL_H
#define CELL_H
#include "direction.h"

typedef enum HexType
{
	HEX_EMPTY,
	HEX_SPREAD,
	HEX_HARM
} HexType;

typedef struct Cell
{
	Vector2int coordinate; // coord of the cell
	HexType hexType;
	int size; // Size of the cell
	bool isOccupied; // Flag to indicate if there is a player/enemy on the cell
	Texture2D hexSprite; // Sprite for the hex (if any)
	bool isActive;
	bool hasHeartPickup;
	Texture2D heartSprite;

} Cell;

Cell CreateCell(Vector2int position, int size);

void UpdateCellHexType(Cell* cell, HexType hexType, Texture2D sprite);

bool IsCellOccupied(Cell* cell);
void SetCellOccupied(Cell* cell, bool occupied);

bool CellHasHex(const Cell* cell);

void DrawCell(Cell* cell, int cellSize);

void RemoveHexFromCell(Cell* cell);

#endif // CELL_H
