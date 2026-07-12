#include "player.h"
#include <string.h>
#include <math.h>
#include "cell.h"
#include "grid.h"

Player CreatePlayer(Vector2int startingPos, Texture2D sprite, Grid grid, int startingHealth)
{
	Player p;
	memset(&p, 0, sizeof(p));
	p.coordinate = startingPos;
	p.health = startingHealth;
	p.sprite = sprite;

	Cell* startingCell = GetCellAtPosition(&grid, startingPos); 
	SetCellOccupied(startingCell, true);

	return p;
}

void MovePlayerTo(Player* player, Grid* grid, Vector2int newPos)
{
	if (!player) return;

	//when dead dont move
	if (player->health < 0) return; //this is a bad way to do it 
	

	//if the new cell doesnt exist dont move
	if (CellAtPositionExists(grid, newPos) == false) {
		//printf("Cannot move player to non-existent cell at (%d, %d)\n", newPos.x, newPos.y);
		return;
	}


	Cell* currentCell = GetCellAtPosition(grid, player->coordinate); 
	Cell* newCell = GetCellAtPosition(grid, newPos);

	//if the new cell is occupied dont move
	if (IsCellOccupied(newCell)) {
		//printf("Cannot move player to occupied cell at (%d, %d)\n", newPos.x, newPos.y);
		return;
	}

	player->coordinate = newPos;

	SetCellOccupied(currentCell, false);
	SetCellOccupied(newCell, true);

}

void SetPlayerSprite(Player* player, Texture2D sprite)
{
	if (!player) return;
	player->sprite = sprite;
}

void DrawPlayer(const Player* player, int cellSize)
{
	if (!player) return;
	if (player->sprite.id == 0) return;
	if (player->health <= 0) return;

	int cellPixelX = player->coordinate.x * cellSize;
	int cellPixelY = player->coordinate.y * cellSize;

	Vector2 drawPos = {
		cellPixelX + (cellSize - player->sprite.width) / 2.0f,
		cellPixelY + (cellSize - player->sprite.height) / 2.0f
	};

	DrawTextureV(player->sprite, drawPos, WHITE);
}

void DamagePlayer(Player *player, int amount) {
	if (!player) return;
	player->health -= amount;
	//TODO play some sfx

	if (player->health < 0) {
		player->health = 0;
		//printf("Player has died!\n");
	}
}

Vector2int GetPlayerPosition(const Player* player) {
	if (!player) return (Vector2int) { 0, 0 };
	return player->coordinate;
}

Vector2int GetPlayerNextPosition(const Player* player, Direction dir) {
	if (!player) return (Vector2int) { 0, 0 };
	Vector2int currentPos = player->coordinate;
	switch (dir) {
	case DIR_UP:
		return (Vector2int) { currentPos.x, currentPos.y - 1 };
	case DIR_DOWN:
		return (Vector2int) { currentPos.x, currentPos.y + 1 };
	case DIR_LEFT:
		return (Vector2int) { currentPos.x - 1, currentPos.y };;
	case DIR_RIGHT:
		return (Vector2int) { currentPos.x + 1, currentPos.y };
	default:
		// No movement
		return currentPos;
	}

}

void HealPlayer(Player* player, int amount, int playerMaxHealth) {
	player->health += amount;
	if (player->health >= playerMaxHealth) {
		player->health = playerMaxHealth;
	}
}

