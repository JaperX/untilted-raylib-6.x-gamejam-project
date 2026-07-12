#include "raylib.h"
#include "direction.h"
#include "player.h"
#include "Vector2int.h"
#ifndef ENEMY_H
#define ENEMY_H

typedef struct Enemy {
	Vector2int coordinate;
	int width; //how many grid cells it takes up
	int height; 
	int health;
	Texture2D sprite;
	bool dead;
	//Texture2D spriteFrames[];
	//int currentAnimationFrame;
} Enemy;

Enemy CreateEnemy(Vector2int startingCoord, Vector2int size, Texture2D sprite, Grid* grid, int startingHealth);

void MoveEnemyTo(Enemy* enemy, Vector2int newCoord, Grid* grid);

void DrawEnemy(const Enemy* enemy, int cellSize);

void DamageEnemy(Enemy* enemy, int damage);

Direction GetDirectionToPlayer(const Enemy* enemy, const Player* player);

Direction GetFastestDirectionToPlayer(const Enemy* enemy, const Player* player);

Vector2int GetEnemyNextPosition(const Enemy* enemy, Direction dir);

bool EnemyOccupiesCoordinate(const Enemy* enemy, Vector2int coordinate);

void RemoveEnemy(Enemy* enemy, Grid* grid);

#endif //ENEMY_H
