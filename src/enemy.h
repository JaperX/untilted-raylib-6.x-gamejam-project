#include "../out/build/x64-Debug/_deps/raylib-src/src/raylib.h"
#include "direction.h"
#include "player.h"
#include "Vector2int.h"
#ifndef ENEMY_H
#define ENEMY_H

typedef struct Enemy {
	Vector2int position;
	int health;
	Texture2D sprite;
	//Texture2D spriteFrames[];
	//int currentAnimationFrame;
} Enemy;

Enemy CreateEnemy(Vector2int pos, Texture2D sprite);

void MoveEnemyTo(Enemy* enemy, Vector2int newPos);

void DrawEnemy(const Enemy* enemy, int cellSize);

void DamageEnemy(Enemy* enemy, int damage);

Direction GetDirectionToPlayer(const Enemy* enemy, const Player* player);

Vector2int GetEnemyNextPosition(const Enemy* enemy, Direction dir, int cellSize);

#endif //ENEMY_H