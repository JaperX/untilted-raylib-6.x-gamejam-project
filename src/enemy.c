#include "enemy.h"
#include "Vector2int.h"
#include <string.h>

Enemy CreateEnemy(Vector2int pos, Texture2D sprite) {
	Enemy e;
	memset(&e, 0, sizeof(e));
	e.position = pos;
	e.health = 5;
	e.sprite = sprite;
	return e;
}

void MoveEnemyTo(Enemy* enemy, Vector2int newPos) {
	if (!enemy) return;
	enemy->position = newPos;
}

void DrawEnemy(const Enemy* enemy, int cellSize) {
	if (!enemy) return;
	if (enemy->sprite.id != 0) {
		//TODO make the sprite center in the center of the cell
		Vector2 drawPos = { enemy->position.x + cellSize / 4, enemy->position.y };
		DrawTextureV(enemy->sprite, drawPos, WHITE);
	}
}

void DamageEnemy(Enemy* enemy, int damage) {
	if (!enemy) return;
	enemy->health -= damage;
}


Vector2int GetEnemyNextPosition(const Enemy* enemy, Direction dir, int cellSize) {
	if (!enemy) return (Vector2int) { 0, 0 };
	Vector2int nextPos = enemy->position;
	switch (dir) {
	case DIR_UP:
		nextPos.y -= cellSize;
		break;
	case DIR_DOWN:
		nextPos.y += cellSize;
		break;
	case DIR_LEFT:
		nextPos.x -= cellSize;
		break;
	case DIR_RIGHT:
		nextPos.x += cellSize;
		break;
	default:
		// No movement
		break;
	}
	return nextPos;
}

Direction GetDirectionToPlayer(const Enemy* enemy, const Player* player) {
	if (!enemy || !player) return DIR_NONE;
	Vector2int enemyPos = enemy->position;
	Vector2int playerPos = player->position;
	if (enemyPos.x < playerPos.x) {
		return DIR_RIGHT;
	}
	else if (enemyPos.x > playerPos.x) {
		return DIR_LEFT;
	}
	else if (enemyPos.y < playerPos.y) {
		return DIR_DOWN;
	}
	else if (enemyPos.y > playerPos.y) {
		return DIR_UP;
	}
	return DIR_NONE; // Enemy is at the same position as the player
}
