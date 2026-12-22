#include "DxLib.h"
#include "Slime.h"
#include "../../Collision/Collision.h"
#include "../../Camera/Camera.h"
#include "../../Attack/AttackManager.h"

struct SlimeAnimationParam
{
	int interval;
	int frameNum;
	int width;
	int height;
};

const SlimeAnimationParam SLIME_ANIM_PARAM[SLIME_ANIM_MAX] =
{
	8, 4, 32, 32,
	8, 6, 32, 32,
	10, 5, 32, 32,
};

#define SLIME_DEFAULT_POS_X (400.0f)
#define SLIME_DEFAULT_POS_Y (824.0f)
#define SLIME_MOVE_SPEED (1.0f)

#define SLIME_GRAVITY (0.4f)

#define SLIME_MAP_COLLISION_OFFSET (0.05f)
#define SLIME_BOX_COLLISION_OFFSET_X (6)
#define SLIME_BOX_COLLISION_OFFSET_Y (9)
#define SLIME_BOX_COLLISION_WIDTH (19)
#define SLIME_BOX_COLLISION_HEIGHT (16)

#define SLIME_HP (20)

#define SLIME_ATTACK_DAMAGE (10)

SlimeData g_SlimeData[SLIME_MAX] = { 0 };

void StartSlimeAnimation(SlimeAnimationType anim, SlimeData* slime);
void UpdateSlimeAnimation(SlimeData* slime);
void CalcBoxCollision(SlimeData slime, float& x, float& y, float& w, float& h);

void InitSlime()
{
	SlimeData* slime = g_SlimeData;
	for (int i = 0; i < SLIME_MAX; i++, slime++)
	{
		slime->pos.x = 0.0f;
		slime->pos.y = 0.0f;
		slime->move.x = 0.0f;
		slime->move.y = 0.0f;
		slime->active = false;
		slime->handle = 0;
		slime->hp = 0;
		slime->attack = 0;
		slime->slimeAnim = SLIME_ANIM_NONE;
		slime->hpTimer = 0;

		for (int i = 0; i < SLIME_ANIM_MAX; i++)
		{
			InitAnimation(&slime->animation[i]);
		}

		memset(&slime->boxCollision, 0, sizeof(slime->boxCollision));
	}
}

void LoadSlime()
{
	SlimeData* slime = g_SlimeData;
	for (int i = 0; i < SLIME_MAX; i++, slime++)
	{
		slime->animation[SLIME_ANIM_IDLE].handle = LoadGraph("Data/Enemy/Slime/FreeSlime/slime_idle.png");
		slime->animation[SLIME_ANIM_RUN].handle = LoadGraph("Data/Enemy/Slime/FreeSlime/slime_run.png");
		slime->animation[SLIME_ANIM_DIE].handle = LoadGraph("Data/Enemy/Slime/FreeSlime/slime_die.png");
	}
}

void StartSlime()
{
}

void StepSlime()
{
	SlimeData* slime = g_SlimeData;
	for (int i = 0; i < SLIME_MAX; i++, slime++)
	{
		if (!slime->active)
		{
			continue;
		}

		if (slime->isTurn)
		{
			slime->move.x = SLIME_MOVE_SPEED;
		}
		else
		{
			slime->move.x = -SLIME_MOVE_SPEED;
		}

		slime->prevPos = slime->pos;


		slime->move.y += SLIME_GRAVITY;

		if (slime->hpTimer == 0)
		{
			StartSlimeAnimation(SLIME_ANIM_RUN, slime);
		}
	}


}

void UpdateSlime()
{
	SlimeData* slime = g_SlimeData;
	for (int i = 0; i < SLIME_MAX; i++, slime++)
	{
		if (!slime->active)
		{
			continue;
		}

		if (slime->move.y < 0.0f || slime->move.y > SLIME_GRAVITY)
		{
			slime->isAir = true;
		}

		slime->pos.x += slime->move.x;
		slime->pos.y += slime->move.y;



		if (slime->hpTimer > 0)
		{
			slime->hpTimer--;

			if (slime->hpTimer == 0)
			{
				slime->active = false;
			}
		}

		UpdateSlimeAnimation(slime);
	}
}

void DrawSlime()
{
	SlimeData* slime = g_SlimeData;
	for (int i = 0; i < SLIME_MAX; i++, slime++)
	{
		if (!slime->active) continue;

		CameraData camera = GetCamera();

		SlimeAnimationType animType = slime->slimeAnim;
		AnimationData* animData = &slime->animation[animType];
		DrawAnimation(animData, slime->pos.x - camera.pos.x, slime->pos.y - camera.pos.y, !slime->isTurn);
	}
}

void FinSlime()
{
	SlimeData* slime = g_SlimeData;
	for (int i = 0; i < SLIME_MAX; i++, slime++)
	{
		for (int i = 0; i < SLIME_ANIM_MAX; i++)
		{
			DeleteGraph(slime->animation[i].handle);
		}
	}
}

void CreateSlime(VECTOR pos)
{
	SlimeData* slime = g_SlimeData;
	for (int i = 0; i < SLIME_MAX; i++, slime++)
	{
		if (!slime->active)
		{
			slime->active = true;
			slime->pos.x = pos.x;
			slime->pos.y = pos.y;
			slime->boxCollision.pos.x = SLIME_BOX_COLLISION_OFFSET_X;
			slime->boxCollision.pos.y = SLIME_BOX_COLLISION_OFFSET_Y;
			slime->boxCollision.width = SLIME_BOX_COLLISION_WIDTH;
			slime->boxCollision.height = SLIME_BOX_COLLISION_HEIGHT;

			slime->hp = SLIME_HP;
			slime->attack = SLIME_ATTACK_DAMAGE;

			StartSlimeAnimation(SLIME_ANIM_IDLE, slime);

			break;
		}
	}
}


SlimeData* GetSlime()
{
	return g_SlimeData;
}

void SlimeHitNormalBlockX(MapChipData mapChipData, SlimeData* slime)
{
	SlimeData wk = *slime;
	BlockData* block = mapChipData.data;
	const float POS_OFFSET = SLIME_MAP_COLLISION_OFFSET;
	const float SIZE_OFFSET = SLIME_MAP_COLLISION_OFFSET * 2;

	wk.pos.x = slime->pos.x;
	wk.pos.y = slime->prevPos.y;

	float x, y, w, h;
	CalcBoxCollision(wk, x, y, w, h);

	if (CheckSquareSquare(x + POS_OFFSET, y + POS_OFFSET, w - SIZE_OFFSET, h - SIZE_OFFSET, block->pos.x, block->pos.y, MAP_CHIP_WIDTH, MAP_CHIP_HEIGHT))
	{
		if (wk.move.x > 0.0f)
		{
			slime->pos.x -= (x + w) - block->pos.x;
			slime->isTurn = false;
		}
		else if (wk.move.x < 0.0f)
		{
			slime->pos.x += (block->pos.x + MAP_CHIP_WIDTH) - x;
			slime->isTurn = true;
		}
	}
}

void SlimeHitNormalBlockY(MapChipData mapChipData, SlimeData* slime)
{
	SlimeData wk = *slime;
	BlockData* block = mapChipData.data;
	const float POS_OFFSET = SLIME_MAP_COLLISION_OFFSET;
	const float SIZE_OFFSET = SLIME_MAP_COLLISION_OFFSET * 2;



	float x, y, w, h;
	CalcBoxCollision(wk, x, y, w, h);

	if (CheckSquareSquare(x + POS_OFFSET, y + POS_OFFSET, w - SIZE_OFFSET, h - SIZE_OFFSET,
		block->pos.x, block->pos.y, MAP_CHIP_WIDTH, MAP_CHIP_HEIGHT))
	{
		slime->move.y = 0.0f;

		if (wk.move.y > 0.0f)
		{
			slime->pos.y -= (y + h) - block->pos.y;
			slime->isAir = false;
		}
		else if (wk.move.y < 0.0f)
		{
			slime->pos.y += (block->pos.y + MAP_CHIP_WIDTH) - y;
		}
	}
}

void StartSlimeAnimation(SlimeAnimationType anim, SlimeData* slime)
{

	if (anim == slime->slimeAnim) return;

	slime->slimeAnim = anim;

	AnimationData* animData = &slime->animation[anim];
	SlimeAnimationParam animParam = SLIME_ANIM_PARAM[anim];

	StartAnimation(animData, slime->pos.x, slime->pos.y, animParam.interval, animParam.frameNum, animParam.width, animParam.height, true);
}

void UpdateSlimeAnimation(SlimeData* slime)
{
	SlimeAnimationType animType = slime->slimeAnim;
	AnimationData* animData = &slime->animation[animType];
	UpdateAnimation(animData);
}

void CalcBoxCollision(SlimeData slime, float& x, float& y, float& w, float& h)
{
	x = slime.pos.x + slime.boxCollision.pos.x;
	y = slime.pos.y + slime.boxCollision.pos.y;
	w = slime.boxCollision.width;
	h = slime.boxCollision.height;
}

void SlimeHitAttackDamage(SlimeData* slime)
{
	slime->hp = slime->hp - 10;

	if (slime->hp <= 0)
	{
		slime->hpTimer = 40;

		StartSlimeAnimation(SLIME_ANIM_DIE, slime);
	}
}

void SlimeHitAttack(AttackData* attack)
{
	SlimeData* slime = g_SlimeData;
	for (int i = 0; i < SLIME_MAX; i++, slime++)
	{
		SlimeData wk = *slime;
		const float POS_OFFSET = SLIME_MAP_COLLISION_OFFSET;
		const float SIZE_OFFSET = SLIME_MAP_COLLISION_OFFSET * 2;


		wk.pos.x = slime->pos.x;
		wk.pos.y = slime->pos.y;

		float x, y, w, h;
		CalcBoxCollision(wk, x, y, w, h);

		if (CheckSquareSquare(x + POS_OFFSET, y + POS_OFFSET, w - SIZE_OFFSET, h - SIZE_OFFSET, attack->pos.x, attack->pos.y, attack->width, attack->height))
		{
			SlimeHitAttackDamage(slime);

			attack->active = false;
		}
	}
}