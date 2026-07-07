/* Generic player definitions */

#include "../out/build/x64-Debug/_deps/raylib-src/src/raylib.h"
#ifndef PLAYER_H
#define PLAYER_H
#include "direction.h"
#include "Vector2int.h"

typedef struct Player {
	Vector2int position;   // player world position
	int health;         // health / hit points
	Texture2D sprite;   // player texture (may be unloaded/empty)
	//Texture2D spriteFrames[]
	//int currentAnimationFrame;
} Player;

// Create a player with default values at given position
Player CreatePlayer(Vector2int pos, Texture2D sprite);

// Update player state (movement, input, etc.)
void UpdatePlayer(Player *player, Vector2int newPos);

void SetPlayerSprite(Player* player, Texture2D sprite);

// Draw player to the current render target
void DrawPlayer(const Player *player, int cellSize);

void DamagePlayer(Player* player, int damage);

Vector2int GetPlayerPosition(const Player* player);

Vector2int GetPlayerNextPosition(const Player* player, Direction dir, int cellSize);


#endif // PLAYER_H
