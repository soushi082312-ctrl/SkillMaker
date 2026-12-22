#pragma once
#include "../../TestMap/MapParameter.h"
#include "../../Animation/Animation.h"
#include "../../Collision/Collision.h"
#include "../../Attack/AttackManager.h"

#define GRASSRAT_MAX (10)
#define GRASSRAT_WIDTH (27.0f)
#define GRASSRAT_HEIGHT (30.0f)
#define GRASSRAT_RADIUS (0.0f)

enum GrassRatAnimationType
{
	GRASSRAT_ANIM_RUN,
	GRASSRAT_ANIM_MAX,
	GRASSRAT_ANIM_NONE = -1
};

struct GrassRatData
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
	AnimationData animation[GRASSRAT_ANIM_MAX];
	GrassRatAnimationType grassratAnim;
	BoxCollision boxCollision;
};

void InitGrassRat();
void LoadGrassRat();
void StartGrassRat();
void StepGrassRat();
void UpdateGrassRat();
void DrawGrassRat();
void FinGrassRat();

void CreateGrassRat(VECTOR pos);
GrassRatData* GetGrassRat();

void GrassRatHitNormalBlockX(MapChipData mapChipData, GrassRatData* grassrat);
void GrassRatHitNormalBlockY(MapChipData mapChipData, GrassRatData* grassrat);

void GrassRatHitAttackDamage(GrassRatData* grassrat);

void GrassRatHitAttack(AttackData* attack);