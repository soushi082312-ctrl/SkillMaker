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

GrassRatData g_GrassRatData = { 0 };
GrassRatData g_PrevGrassRatData = { 0 };

void StartGrassRatAnimation(GrassRatAnimationType anim);
void UpdateGrassRatAnimation();
void CalcBoxCollision(GrassRatData grassrat, float& x, float& y, float& w, float& h);

void InitGrassRat()
{
	g_GrassRatData.pos.x = GRASSRAT_DEFAULT_POS_X;
	g_GrassRatData.pos.y = GRASSRAT_DEFAULT_POS_Y;
	g_GrassRatData.move.x = 0.0f;
	g_GrassRatData.move.y = 0.0f;
	g_GrassRatData.active = false;
	g_GrassRatData.handle = 0;
	g_GrassRatData.hp = 0;
	g_GrassRatData.hpTimer = 0;
	g_GrassRatData.grassratAnim = GRASSRAT_ANIM_NONE;

	for (int i = 0; i < GRASSRAT_ANIM_MAX; i++)
	{
		InitAnimation(&g_GrassRatData.animation[i]);
	}

	memset(&g_GrassRatData.boxCollision, 0, sizeof(g_GrassRatData.boxCollision));
}

void LoadGrassRat()
{
	g_GrassRatData.animation[GRASSRAT_ANIM_RUN].handle = LoadGraph("Data/Enemy/GrassRat/GrassRat.png");
}

void StartGrassRat()
{
	g_GrassRatData.active = true;

	g_GrassRatData.boxCollision.pos.x = GRASSRAT_BOX_COLLISION_OFFSET_X;
	g_GrassRatData.boxCollision.pos.y = GRASSRAT_BOX_COLLISION_OFFSET_Y;
	g_GrassRatData.boxCollision.width = GRASSRAT_BOX_COLLISION_WIDTH;
	g_GrassRatData.boxCollision.height = GRASSRAT_BOX_COLLISION_HEIGHT;

	g_GrassRatData.hp = GRASSRAT_HP;
	g_GrassRatData.attack = GRASSRAT_ATTACK_DAMAGE;
}

void StepGrassRat()
{
	if (!g_GrassRatData.active)
	{
		return;
	}

	if (g_GrassRatData.isTurn)
	{
		g_GrassRatData.move.x = GRASSRAT_MOVE_SPEED;
	}
	else
	{
		g_GrassRatData.move.x = -GRASSRAT_MOVE_SPEED;
	}

	g_PrevGrassRatData = g_GrassRatData;

	g_GrassRatData.move.y += GRASSRAT_GRAVITY;

	if (g_GrassRatData.hpTimer == 0)
	{
		StartGrassRatAnimation(GRASSRAT_ANIM_RUN);
	}
}

void UpdateGrassRat()
{
	if (g_GrassRatData.move.y < 0.0f || g_GrassRatData.move.y > GRASSRAT_GRAVITY)
	{
		g_GrassRatData.isAir = true;
	}

	g_GrassRatData.pos.x += g_GrassRatData.move.x;
	g_GrassRatData.pos.y += g_GrassRatData.move.y;



	if (g_GrassRatData.hpTimer > 0)
	{
		g_GrassRatData.hpTimer--;

		if (g_GrassRatData.hpTimer == 0)
		{
			g_GrassRatData.active = false;
		}
	}

	UpdateGrassRatAnimation();
}

void DrawGrassRat()
{
	if (!g_GrassRatData.active) return;

	CameraData camera = GetCamera();

	GrassRatAnimationType animType = g_GrassRatData.grassratAnim;
	AnimationData* animData = &g_GrassRatData.animation[animType];
	DrawAnimation(animData, g_GrassRatData.pos.x - camera.pos.x, g_GrassRatData.pos.y - camera.pos.y, !g_GrassRatData.isTurn);
}

void FinGrassRat()
{
	for (int i = 0; i < GRASSRAT_ANIM_MAX; i++)
	{
		DeleteGraph(g_GrassRatData.animation[i].handle);
	}
}

GrassRatData GetGrassRat()
{
	return g_GrassRatData;
}

void GrassRatHitNormalBlockX(MapChipData mapChipData)
{
	GrassRatData grassrat = g_GrassRatData;
	BlockData* block = mapChipData.data;
	const float POS_OFFSET = GRASSRAT_MAP_COLLISION_OFFSET;
	const float SIZE_OFFSET = GRASSRAT_MAP_COLLISION_OFFSET * 2;


	grassrat.pos.x = g_GrassRatData.pos.x;
	grassrat.pos.y = g_PrevGrassRatData.pos.y;

	float x, y, w, h;
	CalcBoxCollision(grassrat, x, y, w, h);

	if (CheckSquareSquare(x + POS_OFFSET, y + POS_OFFSET, w - SIZE_OFFSET, h - SIZE_OFFSET, block->pos.x, block->pos.y, MAP_CHIP_WIDTH, MAP_CHIP_HEIGHT))
	{
		if (grassrat.move.x > 0.0f)
		{
			g_GrassRatData.pos.x -= (x + w) - block->pos.x;
			g_GrassRatData.isTurn = false;
		}
		else if (grassrat.move.x < 0.0f)
		{
			g_GrassRatData.pos.x += (block->pos.x + MAP_CHIP_WIDTH) - x;
			g_GrassRatData.isTurn = true;
		}
	}
}

void GrassRatHitNormalBlockY(MapChipData mapChipData)
{
	GrassRatData grassrat = g_GrassRatData;
	BlockData* block = mapChipData.data;
	const float POS_OFFSET = GRASSRAT_MAP_COLLISION_OFFSET;
	const float SIZE_OFFSET = GRASSRAT_MAP_COLLISION_OFFSET * 2;



	float x, y, w, h;
	CalcBoxCollision(grassrat, x, y, w, h);

	if (CheckSquareSquare(x + POS_OFFSET, y + POS_OFFSET, w - SIZE_OFFSET, h - SIZE_OFFSET,
		block->pos.x, block->pos.y, MAP_CHIP_WIDTH, MAP_CHIP_HEIGHT))
	{
		g_GrassRatData.move.y = 0.0f;

		if (grassrat.move.y > 0.0f)
		{
			g_GrassRatData.pos.y -= (y + h) - block->pos.y;
			g_GrassRatData.isAir = false;
		}
		else if (grassrat.move.y < 0.0f)
		{
			g_GrassRatData.pos.y += (block->pos.y + MAP_CHIP_WIDTH) - y;
		}
	}
}

void StartGrassRatAnimation(GrassRatAnimationType anim)
{
	if (anim == g_GrassRatData.grassratAnim) return;

	g_GrassRatData.grassratAnim = anim;

	AnimationData* animData = &g_GrassRatData.animation[anim];
	GrassRatAnimationParam animParam = GRASSRAT_ANIM_PARAM[anim];

	StartAnimation(animData, g_GrassRatData.pos.x, g_GrassRatData.pos.y, animParam.interval, animParam.frameNum, animParam.width, animParam.height, true);
}

void UpdateGrassRatAnimation()
{
	GrassRatAnimationType animType = g_GrassRatData.grassratAnim;
	AnimationData* animData = &g_GrassRatData.animation[animType];
	UpdateAnimation(animData);
}

void CalcBoxCollision(GrassRatData slime, float& x, float& y, float& w, float& h)
{
	x = slime.pos.x + slime.boxCollision.pos.x;
	y = slime.pos.y + slime.boxCollision.pos.y;
	w = slime.boxCollision.width;
	h = slime.boxCollision.height;
}

void GrassRatHitAttackDamage()
{
	g_GrassRatData.hp = g_GrassRatData.hp - 10;

	if (g_GrassRatData.hp <= 0)
	{
		g_GrassRatData.hpTimer = 40;

	}
}

void GrassRatHitAttack(AttackData* attack)
{
	GrassRatData grassrat = g_GrassRatData;
	const float POS_OFFSET = GRASSRAT_MAP_COLLISION_OFFSET;
	const float SIZE_OFFSET = GRASSRAT_MAP_COLLISION_OFFSET * 2;


	grassrat.pos.x = g_GrassRatData.pos.x;
	grassrat.pos.y = g_GrassRatData.pos.y;

	float x, y, w, h;
	CalcBoxCollision(grassrat, x, y, w, h);

	if (CheckSquareSquare(x + POS_OFFSET, y + POS_OFFSET, w - SIZE_OFFSET, h - SIZE_OFFSET, attack->pos.x, attack->pos.y, attack->width, attack->height))
	{
		GrassRatHitAttackDamage();

		attack->active = false;
	}
}