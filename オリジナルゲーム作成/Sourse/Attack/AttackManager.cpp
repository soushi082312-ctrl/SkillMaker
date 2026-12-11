#include "DxLib.h"
#include "AttackManager.h"
#include "../Collision/Collision.h"
#include "../Enemy/Slime/Slime.h"
#include "../Enemy/GrassRat/GrassRat.h"
#include "../Camera/Camera.h"

#define ATTACK_MAX (1)

AttackData g_AttackData[ATTACK_MAX] = {0};

void InitAttack()
{

}

void LoadAttack()
{
}

void StartAttack()
{
}

void StepAttack()
{
}
	
void UpdateAttack()
{
}

void DrawAttack()
{
}

void FinAttack()
{
}

void RequestAttack(int timer, VECTOR pos, int width, int height)
{
	AttackData* attack = g_AttackData;
	for (int i = 0; i < ATTACK_MAX; i++, attack++)
	{
		if (!attack->active)
		{
			attack->active = true;
			attack->pos = pos;
			attack->width = width;
			attack->height = height;
			attack->timer = timer;
			attack->boxCollision.pos.x = 0;
			attack->boxCollision.pos.y = 0	;
			attack->boxCollision.width = width;
			attack->boxCollision.height = height;
			break;
		}
	}
}

void CheckAttackSlimeCollision()
{
	SlimeData slime = GetSlime();
	int slimeX = (int)(slime.pos.x / MAP_CHIP_WIDTH);
	int slimeY = (int)((slime.pos.y + SLIME_HEIGHT) / MAP_CHIP_HEIGHT);

	AttackData* attack = g_AttackData;
	for (int i = 0; i < ATTACK_MAX; i++, attack++)
	{
		if (attack->active)
		{
			SlimeHitAttack(attack);
		}
	}

	
}

void CheckAttackGrassRatCollision()
{
	GrassRatData grassrat = GetGrassRat();
	int grassratX = (int)(grassrat.pos.x / MAP_CHIP_WIDTH);
	int grassratY = (int)((grassrat.pos.y + GRASSRAT_HEIGHT) / MAP_CHIP_HEIGHT);

	AttackData* attack = g_AttackData;
	for (int i = 0; i < ATTACK_MAX; i++, attack++)
	{
		if (attack->active)
		{
			GrassRatHitAttack(attack);
		}
	}
}