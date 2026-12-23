#include "DxLib.h"
#include "GrassRat.h"
#include "../../Collision/Collision.h"
#include "../../Camera/Camera.h"

struct GrassRatAnimationParam
{
	int interval;
	int frameNum;
	int width;
	int height;
};

const GrassRatAnimationParam GRASSRAT_ANIM_PARAM[GRASSRAT_ANIM_MAX] =
{
	8, 6, 27, 30,
};

#define GRASSRAT_DEFAULT_POS_X (700.0f)
#define GRASSRAT_DEFAULT_POS_Y (840.0f)
#define GRASSRAT_MOVE_SPEED (1.0f)

#define GRASSRAT_GRAVITY (0.4f)

#define GRASSRAT_MAP_COLLISION_OFFSET (0.05f)
#define GRASSRAT_BOX_COLLISION_OFFSET_X (24)
#define GRASSRAT_BOX_COLLISION_OFFSET_Y (20)
#define GRASSRAT_BOX_COLLISION_WIDTH (20)
#define GRASSRAT_BOX_COLLISION_HEIGHT (4)

#define GRASSRAT_HP (20)

#define GRASSRAT_ATTACK_DAMAGE (10)

GrassRatData g_GrassRatData[GRASSRAT_MAX] = {0};
GrassRatData g_PrevGrassRatData = { 0 };

void StartGrassRatAnimation(GrassRatAnimationType anim, GrassRatData* grassrat);
void UpdateGrassRatAnimation(GrassRatData* grassrat);
void CalcBoxCollision(GrassRatData grassrat, float& x, float& y, float& w, float& h);

void InitGrassRat()
{
	GrassRatData* grassrat = g_GrassRatData;
	for (int i = 0; i < GRASSRAT_MAX; i++, grassrat++)
	{
		grassrat->pos.x = 0.0f;
		grassrat->pos.y = 0.0f;
		grassrat->move.x = 0.0f;
		grassrat->move.y = 0.0f;
		grassrat->active = false;
		grassrat->handle = 0;
		grassrat->hp = 0;
		grassrat->hpTimer = 0;
		grassrat->grassratAnim = GRASSRAT_ANIM_NONE;

		for (int i = 0; i < GRASSRAT_ANIM_MAX; i++)
		{
			InitAnimation(&grassrat->animation[i]);
		}

		memset(&grassrat->boxCollision, 0, sizeof(grassrat->boxCollision));
	}
}

void LoadGrassRat()
{
	GrassRatData* grassrat = g_GrassRatData;
	for (int i = 0; i < GRASSRAT_MAX; i++, grassrat++)
	{
		grassrat->animation[GRASSRAT_ANIM_RUN].handle = LoadGraph("Data/Enemy/GrassRat/GrassRat.png");
	}
}

void StartGrassRat()
{
}

void StepGrassRat()
{
	GrassRatData* grassrat = g_GrassRatData;
	for (int i = 0; i < GRASSRAT_MAX; i++, grassrat++)
	{
		if (!grassrat->active)
		{
			continue;
		}

		if (grassrat->isTurn)
		{
			grassrat->move.x = GRASSRAT_MOVE_SPEED;
		}
		else
		{
			grassrat->move.x = -GRASSRAT_MOVE_SPEED;
		}


		grassrat->move.y += GRASSRAT_GRAVITY;

		if (grassrat->hpTimer == 0)
		{
			StartGrassRatAnimation(GRASSRAT_ANIM_RUN, grassrat);
		}
	}
}

void UpdateGrassRat()
{
	GrassRatData* grassrat = g_GrassRatData;
	for (int i = 0; i < GRASSRAT_MAX; i++, grassrat++)
	{
		if (!grassrat->active)
		{
			continue;
		}

		if (grassrat->move.y < 0.0f || grassrat->move.y > GRASSRAT_GRAVITY)
		{
			grassrat->isAir = true;
		}

		grassrat->pos.x += grassrat->move.x;
		grassrat->pos.y += grassrat->move.y;



		if (grassrat->hpTimer > 0)
		{
			grassrat->hpTimer--;

			if (grassrat->hpTimer == 0)
			{
				grassrat->active = false;
			}
		}

		UpdateGrassRatAnimation(grassrat);
	}
}

void DrawGrassRat()
{
	GrassRatData* grassrat = g_GrassRatData;
	for (int i = 0; i < GRASSRAT_MAX; i++, grassrat++)
	{
		if (!grassrat->active) continue;

		CameraData camera = GetCamera();

		GrassRatAnimationType animType = grassrat->grassratAnim;
		AnimationData* animData = &grassrat->animation[animType];
		DrawAnimation(animData, grassrat->pos.x - camera.pos.x, grassrat->pos.y - camera.pos.y, !grassrat->isTurn);
	}
}

void FinGrassRat()
{
	GrassRatData* grassrat = g_GrassRatData;
	for (int i = 0; i < GRASSRAT_MAX; i++, grassrat++)
	{
		for (int i = 0; i < GRASSRAT_ANIM_MAX; i++)
		{
			DeleteGraph(grassrat->animation[i].handle);
		}
	}
}

GrassRatData* GetGrassRat()
{
	return g_GrassRatData;
}

void CreateGrassRat(VECTOR pos)
{
	GrassRatData* grassrat = g_GrassRatData;
	for (int i = 0; i < GRASSRAT_MAX; i++, grassrat++)
	{
		if (!grassrat->active)
		{
			grassrat->active = true;
			grassrat->pos.x = pos.x;
			grassrat->pos.y = pos.y;
			grassrat->boxCollision.pos.x = GRASSRAT_BOX_COLLISION_OFFSET_X;
			grassrat->boxCollision.pos.y = GRASSRAT_BOX_COLLISION_OFFSET_Y;
			grassrat->boxCollision.width = GRASSRAT_BOX_COLLISION_WIDTH;
			grassrat->boxCollision.height = GRASSRAT_BOX_COLLISION_HEIGHT;

			grassrat->hp = GRASSRAT_HP;
			grassrat->attack = GRASSRAT_ATTACK_DAMAGE;
		}
	}
}

void GrassRatHitNormalBlockX(MapChipData mapChipData, GrassRatData* grassrat)
{

	GrassRatData wk = *grassrat;
	BlockData* block = mapChipData.data;
	const float POS_OFFSET = GRASSRAT_MAP_COLLISION_OFFSET;
	const float SIZE_OFFSET = GRASSRAT_MAP_COLLISION_OFFSET * 2;


	wk.pos.x = grassrat->pos.x;
	wk.pos.y = grassrat->prevPos.y;

	float x, y, w, h;
	CalcBoxCollision(wk, x, y, w, h);

	if (CheckSquareSquare(x + POS_OFFSET, y + POS_OFFSET, w - SIZE_OFFSET, h - SIZE_OFFSET, block->pos.x, block->pos.y, MAP_CHIP_WIDTH, MAP_CHIP_HEIGHT))
	{
		if (wk.move.x > 0.0f)
		{
			grassrat->pos.x -= (x + w) - block->pos.x;
			grassrat->isTurn = false;
		}
		else if (wk.move.x < 0.0f)
		{
			grassrat->pos.x += (block->pos.x + MAP_CHIP_WIDTH) - x;
			grassrat->isTurn = true;
		}
	}
	
}

void GrassRatHitNormalBlockY(MapChipData mapChipData, GrassRatData* grassrat)
{
	GrassRatData wk = *grassrat;
	BlockData* block = mapChipData.data;
	const float POS_OFFSET = GRASSRAT_MAP_COLLISION_OFFSET;
	const float SIZE_OFFSET = GRASSRAT_MAP_COLLISION_OFFSET * 2;



	float x, y, w, h;
	CalcBoxCollision(wk, x, y, w, h);

	if (CheckSquareSquare(x + POS_OFFSET, y + POS_OFFSET, w - SIZE_OFFSET, h - SIZE_OFFSET,
		block->pos.x, block->pos.y, MAP_CHIP_WIDTH, MAP_CHIP_HEIGHT))
	{
		grassrat->move.y = 0.0f;

		if (wk.move.y > 0.0f)
		{
			grassrat->pos.y -= (y + h) - block->pos.y;
			grassrat->isAir = false;
		}
		else if (wk.move.y < 0.0f)
		{
			grassrat->pos.y += (block->pos.y + MAP_CHIP_WIDTH) - y;
		}
	}
}

void StartGrassRatAnimation(GrassRatAnimationType anim, GrassRatData* grassrat)
{
	if (anim == grassrat->grassratAnim) return;

	grassrat->grassratAnim = anim;

	AnimationData* animData = &grassrat->animation[anim];
	GrassRatAnimationParam animParam = GRASSRAT_ANIM_PARAM[anim];

	StartAnimation(animData, grassrat->pos.x, grassrat->pos.y, animParam.interval, animParam.frameNum, animParam.width, animParam.height, true);
}

void UpdateGrassRatAnimation(GrassRatData* grassrat)
{
	GrassRatAnimationType animType = grassrat->grassratAnim;
	AnimationData* animData = &grassrat->animation[animType];
	UpdateAnimation(animData);
}

void CalcBoxCollision(GrassRatData slime, float& x, float& y, float& w, float& h)
{
	x = slime.pos.x + slime.boxCollision.pos.x;
	y = slime.pos.y + slime.boxCollision.pos.y;
	w = slime.boxCollision.width;
	h = slime.boxCollision.height;
}

void GrassRatHitAttackDamage(GrassRatData* grassrat)
{
	grassrat->hp = grassrat->hp - 10;

	if (grassrat->hp <= 0)
	{
		grassrat->hpTimer = 40;

	}
}

void GrassRatHitAttack(AttackData* attack)
{
	GrassRatData* grassrat = g_GrassRatData;
	for (int i = 0; i < GRASSRAT_MAX; i++, grassrat++)
	{
		GrassRatData wk = *grassrat;
		const float POS_OFFSET = GRASSRAT_MAP_COLLISION_OFFSET;
		const float SIZE_OFFSET = GRASSRAT_MAP_COLLISION_OFFSET * 2;


		wk.pos.x = grassrat->pos.x;
		wk.pos.y = grassrat->pos.y;

		float x, y, w, h;
		CalcBoxCollision(wk, x, y, w, h);

		if (CheckSquareSquare(x + POS_OFFSET, y + POS_OFFSET, w - SIZE_OFFSET, h - SIZE_OFFSET, attack->pos.x, attack->pos.y, attack->width, attack->height))
		{
			GrassRatHitAttackDamage(grassrat);

			attack->active = false;
		}
	}
}