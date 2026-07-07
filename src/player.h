/* Generic player definitions */

#include "../out/build/x64-Debug/_deps/raylib-src/src/raylib.h"
#ifndef PLAYER_H
#define PLAYER_H

typedef struct Player {
	Vector2 position;   // player world position
	int health;         // health / hit points
	Texture2D sprite;   // player texture (may be unloaded/empty)
} Player;

// Create a player with default values at given position
Player CreatePlayer(Vector2 pos, Texture2D sprite);

// Update player state (movement, input, etc.)
void UpdatePlayer(Player *player, Vector2 newPos);

// Draw player to the current render target
void DrawPlayer(const Player *player, int cellSize);

void DamagePlayer(Player* player, int damage);

#endif // PLAYER_H
