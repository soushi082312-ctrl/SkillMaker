#pragma once
#include "../TestMap/MapParameter.h"
#include "../Animation/Animation.h"
#include "../Collision/Collision.h"


#define PLAYER_WIDTH	(43.0f)
#define PLAYER_HEIGHT	(76.0f)
#define PLAYER_RADIUS	(0.0f)


enum PlayerAnimationType
{
	PLAYER_ANIM_IDLE,
	PLAYER_ANIM_RUN,
	PLAYER_ANIM_JUMP,
	PLAYER_ANIM_FALL,
	PLAYER_ANIM_LANDING,
	PLAYER_ANIM_ATTACK,
	PLAYER_ANIM_SKILL_POSE,
	PLAYER_ANIM_MAX,
	PLAYER_ANIM_NONE = -1
};

struct PlayerData
{
	bool active;
	bool isTurn;
	bool isAir;
	bool isAttack;   
	bool isPose;
	int skill;
	int attackTimer;
	int poseTimer;
	int skillIntervalTimer;
	int hp;
	int attack;
	VECTOR pos;
	VECTOR move;
	int handle;	
	AnimationData animation[PLAYER_ANIM_MAX];
	PlayerAnimationType playAnim;
	BoxCollision boxCollision;
};

void InitPlayer();
void LoadPlayer();
void StartPlayer();
void StepPlayer();
void UpdatePlayer();
void DrawPlayer();
void FinPlayer();

PlayerData GetPlayer();

int GetSelectedSkill();

void PlayerHitNormalBlockX(MapChipData mapChipData);
void PlayerHitNormalBlockY(MapChipData mapChipData);
void PlayerHitNormalBlockX(Boss1MapChipData boss1mapChipData);
void PlayerHitNormalBlockY(Boss1MapChipData boss1mapChipData);

void PlayerHitSlime();

void PlayerDead();