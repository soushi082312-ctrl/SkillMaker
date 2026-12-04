#include "DxLib.h"
#include "AttackManager.h"

#define ATTACK_MAX (1)

AttackDtata g_AttackData[ATTACK_MAX] = {0};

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
	AttackDtata* attack = g_AttackData;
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