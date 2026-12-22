#pragma once
#include "../../TestMap/MapParameter.h"
#include "../../Animation/Animation.h"
#include "../../Collision/Collision.h"
#include "../../Attack/AttackManager.h"

#define SLIME_MAX (100)
#define SLIME_WIDTH (32.0f)
#define SLIME_HEIGHT (32.0f)
#define SLIME_RADIUS (0.0f)

enum SlimeAnimationType
{
	SLIME_ANIM_IDLE,
	SLIME_ANIM_RUN,
	SLIME_ANIM_DIE,
	SLIME_ANIM_MAX, 
	SLIME_ANIM_NONE = -1
};

struct SlimeData
{
	bool active;
	bool isTurn;
	bool isAir;
	int hp;
	int handle;
	int attack;
	int hpTimer;
	VECTOR pos;
	VECTOR prevPos;
	VECTOR move;
	AnimationData animation[SLIME_ANIM_MAX];
	SlimeAnimationType slimeAnim;
	BoxCollision boxCollision;
};

void InitSlime();
void LoadSlime();
void StartSlime();
void StepSlime();
void UpdateSlime();
void DrawSlime();
void FinSlime();

void CreateSlime(VECTOR pos);
SlimeData* GetSlime();

void SlimeHitNormalBlockX(MapChipData mapChipData, SlimeData* slime);
void SlimeHitNormalBlockY(MapChipData mapChipData, SlimeData* slime);

void SlimeHitAttackDamage(SlimeData* slime);

void SlimeHitAttack(AttackData* attack);