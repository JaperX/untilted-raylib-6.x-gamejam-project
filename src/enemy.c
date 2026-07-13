#include "enemy.h"
#include "Vector2int.h"
#include <string.h>
#include <stdlib.h> // for rand()
#include "cell.h"

static bool IsValidEnemySize(Vector2int size) {
	return size.x > 0 && size.y > 0;
}

static bool CanEnemyOccupy(const Enemy* enemy, Vector2int coordinate, Grid* grid, bool allowCurrentFootprint) {
	if (!enemy || !grid) return false;

	for (int y = 0; y < enemy->height; y++) {
		for (int x = 0; x < enemy->width; x++) {
			Vector2int cellCoordinate = { coordinate.x + x, coordinate.y + y };
			Cell* cell = GetCellAtPosition(grid, cellCoordinate);

			if (!cell) return false;
			if (IsCellOccupied(cell) &&
				(!allowCurrentFootprint || !EnemyOccupiesCoordinate(enemy, cellCoordinate))) return false;
		}
	}

	return true;
}

static void SetEnemyCellsOccupied(const Enemy* enemy, Grid* grid, bool occupied) {
	if (!enemy || !grid) return;

	for (int y = 0; y < enemy->height; y++) {
		for (int x = 0; x < enemy->width; x++) {
			Vector2int cellCoordinate = {
				enemy->coordinate.x + x,
				enemy->coordinate.y + y
			};
			Cell* cell = GetCellAtPosition(grid, cellCoordinate);
			if (cell) SetCellOccupied(cell, occupied);
		}
	}
}

Enemy CreateEnemy(Vector2int startingCoordinate, Vector2int size, Texture2D sprite, Grid* grid, int startingHealth) {
	Enemy enemy;
	memset(&enemy, 0, sizeof(enemy));

	if (!grid || !IsValidEnemySize(size)) return enemy;

	enemy.width = size.x;
	enemy.height = size.y;
	enemy.coordinate = startingCoordinate;
	enemy.health = startingHealth;
	enemy.sprite = sprite;
	enemy.dead = false;

	if (!CanEnemyOccupy(&enemy, startingCoordinate, grid, false)) {
		memset(&enemy, 0, sizeof(enemy));
		return enemy;
	}

	SetEnemyCellsOccupied(&enemy, grid, true);

	return enemy;
}

void MoveEnemyTo(Enemy* enemy, Vector2int newCoordinate, Grid* grid) {
	if (!enemy || !grid) return;

	if (!CanEnemyOccupy(enemy, newCoordinate, grid, true)) {
		//printf("Cannot move enemy footprint to (%d, %d)\n", newCoordinate.x, newCoordinate.y);
		return;
	}

	SetEnemyCellsOccupied(enemy, grid, false);
	enemy->coordinate = newCoordinate;
	SetEnemyCellsOccupied(enemy, grid, true);
}

void DrawEnemy(const Enemy* enemy, int cellSize) {
	if (!enemy) return;
	if (enemy->sprite.id == 0) return;
	if (enemy->dead == true) return;
	
	int cellPixelX = enemy->coordinate.x * cellSize;
	int cellPixelY = enemy->coordinate.y * cellSize;

	Rectangle source = { 0.0f, 0.0f, (float)enemy->sprite.width, (float)enemy->sprite.height };
	Rectangle destination = {
		(float)cellPixelX,
		(float)cellPixelY,
		(float)(enemy->width * cellSize),
		(float)(enemy->height * cellSize)
	};

	DrawTexturePro(enemy->sprite, source, destination, (Vector2) { 0.0f, 0.0f }, 0.0f, WHITE);
}

void DamageEnemy(Enemy* enemy, int damage) {
	if (!enemy) return;
	if (enemy->dead) return;
	enemy->health -= damage;
	//printf("enemy takes %i damage, enemy is now %i health\n", damage, enemy->health);

	if (enemy->health <= 0) {
		enemy->dead = true;
		enemy->health = 0;
		//printf("enemy is dead \n ");
	}
}

Vector2int GetEnemyNextPosition(const Enemy* enemy, Direction dir) {
	if (!enemy) return (Vector2int) { 0, 0 };
	Vector2int currentPos = enemy->coordinate;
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

Direction GetDirectionToPlayer(const Enemy* enemy, const Player* player) {
	if (!enemy || !player) return DIR_NONE;
	Vector2int enemyPos = enemy->coordinate;
	Vector2int playerPos = player->coordinate;

	int dx = playerPos.x - enemyPos.x;
	int dy = playerPos.y - enemyPos.y;

	// If both axes differ, randomly prioritize horizontal or vertical movement.
	if (dx != 0 && dy != 0) {
		if (rand() % 2 == 0) {
			// prefer horizontal
			return (dx > 0) ? DIR_RIGHT : DIR_LEFT;
		} else {
			// prefer vertical
			return (dy > 0) ? DIR_DOWN : DIR_UP;
		}
	}

	// If only one axis differs, move along that axis.
	if (dx != 0) return (dx > 0) ? DIR_RIGHT : DIR_LEFT;
	if (dy != 0) return (dy > 0) ? DIR_DOWN : DIR_UP;

	return DIR_NONE; // Enemy is at the same coordinate as the player
}

Direction GetFastestDirectionToPlayer(const Enemy* enemy, const Player* player) {
	if (!enemy || !player) return DIR_NONE;

	int dx = player->coordinate.x - enemy->coordinate.x;
	int dy = player->coordinate.y - enemy->coordinate.y;

	if (abs(dx) >= abs(dy) && dx != 0) return (dx > 0) ? DIR_RIGHT : DIR_LEFT;
	if (dy != 0) return (dy > 0) ? DIR_DOWN : DIR_UP;

	return DIR_NONE;
}

bool EnemyOccupiesCoordinate(const Enemy* enemy, Vector2int coordinate)
{
	if (!enemy || enemy->width <= 0 || enemy->height <= 0) return false;

	return 
		coordinate.x >= enemy->coordinate.x &&
		coordinate.x < enemy->coordinate.x + enemy->width &&
		coordinate.y >= enemy->coordinate.y &&
		coordinate.y < enemy->coordinate.y + enemy->height;
}

//unoccupied currently occupied cells
void RemoveEnemy(Enemy* enemy, Grid* grid) {
	if (!enemy) return;

	for (int i = 0; i < grid->count; i++) {
		Cell* cell = &grid->cells[i];
		if (EnemyOccupiesCoordinate(enemy, cell->coordinate)) {
			SetCellOccupied(cell, false);
		}
	}
}