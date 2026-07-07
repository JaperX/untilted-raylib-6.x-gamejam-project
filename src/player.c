#include "player.h"
#include <string.h>

Player CreatePlayer(Vector2 pos)
{
	Player p;
	memset(&p, 0, sizeof(p));
	p.position = pos;
	p.health = 10;
	p.sprite = (Texture2D){ 0 };
	return p;
}

void UpdatePlayer(Player *player, Vector2 newPos)
{
	if (!player) return;
	player->position = newPos;
}

void DrawPlayer(const Player *player, int cellSize)
{
	if (!player) return;
	if (player->sprite.id != 0)
	{
		Vector2 drawPos = { player->position.x + cellSize/4, player->position.y };
		DrawTextureV(player->sprite, drawPos, WHITE);
	}
}
