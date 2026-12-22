#include "DxLib.h"
#include "AttackManager.h"
#include "../Collision/Collision.h"
#include "../Enemy/Slime/Slime.h"
#include "../Enemy/GrassRat/GrassRat.h"
#include "../Camera/Camera.h"
#include "../TestMap/Block.h"

#define ATTACK_MAX (100)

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
	AttackData* attack = g_AttackData;
	for (int i = 0; i < ATTACK_MAX; i++, attack++)
	{
		if (attack->active)
		{			
			attack->timer = attack->timer - 1;
			
			if (attack->timer <= 0)
			{
				attack->active = false;
			}
		}
	}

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
	SlimeData* slime = GetSlime();
	for (int i = 0; i < SLIME_MAX; i++, slime++)
	{
		int slimeX = (int)(slime->pos.x / MAP_CHIP_WIDTH);
		int slimeY = (int)((slime->pos.y + SLIME_HEIGHT) / MAP_CHIP_HEIGHT);

		AttackData* attack = g_AttackData;
		for (int i = 0; i < ATTACK_MAX; i++, attack++)
		{
			if (attack->active)
			{
				SlimeHitAttack(attack);
			}
		}

	}
}

void CheckAttackGrassRatCollision()
{
	GrassRatData* grassrat = GetGrassRat();
	int grassratX = (int)(grassrat->pos.x / MAP_CHIP_WIDTH);
	int grassratY = (int)((grassrat->pos.y + GRASSRAT_HEIGHT) / MAP_CHIP_HEIGHT);

	AttackData* attack = g_AttackData;
	for (int i = 0; i < ATTACK_MAX; i++, attack++)
	{
		if (attack->active)
		{
			GrassRatHitAttack(attack);
		}
	}
}

void CheckAttackWoodenBlockCollision()
{
	AttackData* attack = g_AttackData;
	for (int i = 0; i < ATTACK_MAX; i++, attack++)
	{
		if (attack->active)
		{
			BlockData* block = GetBlocks();
			for (int i = 0; i < BLOCK_MAX; i++, block++)
			{
				if (block->active && block->type == WOODEN_BLOCK)
				{
					if (CheckSquareSquare(attack->pos.x, attack->pos.y, attack->width, attack->height, block->pos.x, block->pos.y, MAP_CHIP_WIDTH, MAP_CHIP_HEIGHT))
					{
						block->active = false;
					}
				}
			}
		}
	}
}