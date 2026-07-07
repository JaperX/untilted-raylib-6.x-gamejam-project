#include "player.h"
#include <string.h>
#include <math.h>

Player CreatePlayer(Vector2int pos, Texture2D sprite)
{
	Player p;
	memset(&p, 0, sizeof(p));
	p.position = pos;
	p.health = 10;
	p.sprite = sprite;
	return p;
}

void UpdatePlayer(Player *player, Vector2int newPos)
{
	if (!player) return;
	player->position = newPos;
}

void SetPlayerSprite(Player* player, Texture2D sprite)
{
	if (!player) return;
	player->sprite = sprite;
}

void DrawPlayer(const Player *player, int cellSize)
{
	if (!player) return;
	if (player->sprite.id != 0)
	{
		//TODO make the sprite center in the center of the cell
		Vector2 drawPos = { player->position.x + cellSize/4, player->position.y };
		DrawTextureV(player->sprite, drawPos, WHITE);
	}
}

void DamagePlayer(Player *player, int amount) {
	if (!player) return;
	player->health -= amount;
}

Vector2int GetPlayerPosition(const Player* player) {
	if (!player) return (Vector2int) { 0, 0 };
	return player->position;
}

Vector2int GetPlayerNextPosition(const Player* player, Direction dir, int cellSize) {
	if (!player) return (Vector2int) { 0, 0 };
	Vector2int nextPos = player->position;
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
