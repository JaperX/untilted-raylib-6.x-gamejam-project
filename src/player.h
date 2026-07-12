/* Generic player definitions */

#ifndef PLAYER_H
#define PLAYER_H
#include "raylib.h"
#include "direction.h"
#include "Vector2int.h"
#include "cell.h"
#include "grid.h"

typedef struct Player {
	Vector2int coordinate;   // player world coordinate
	int health;         // health / hit points
	Texture2D sprite;   // player texture (may be unloaded/empty)
	//Texture2D spriteFrames[]
	//int currentAnimationFrame;
} Player;

// Create a player with default values at given coordinate
Player CreatePlayer(Vector2int startingPos, Texture2D sprite, Grid grid, int startingHealth);

// Update player state (movement, input, etc.)
void MovePlayerTo(Player* player, Grid* grid, Vector2int newPos);

void SetPlayerSprite(Player* player, Texture2D sprite);

// Draw player to the current render target
void DrawPlayer(const Player *player, int cellSize);

void DamagePlayer(Player* player, int damage);

Vector2int GetPlayerPosition(const Player* player);

Vector2int GetPlayerNextPosition(const Player* player, Direction dir);

void HealPlayer(Player* player, int amount, int maxHealth);


#endif // PLAYER_H
