//#pragma once
//#include "DxLib.h"
//#include "../../TestMap/MapParameter.h"
//#include "../../Animation/Animation.h"
//#include "../../Collision/Collision.h"
//
//#define BOSS1_MAX (1)
//#define BOSS1_WIDTH (27.0f)
//#define BOSS1_HEIGHT (30.0f)
//#define BOSS1_RADIUS (0.0f)
//
//enum Boss1AnimationType
//{
//	BOSS1_ANIM_IDLE,
//	BOSS1_ANIM_MOVE,
//	BOSS1_ANIM_ATTACK,
//	BOSS1_ANIM_DAMAGE,
//	BOSS1_ANIM_DEATH,
//	BOSS1_ANIM_MAX
//};
//
//
//struct Boss1Data
//{
//	bool active;
//	bool isTurn;
//	bool isAir;
//	int hp;
//	int handle;
//	int attack;
//	int hpTimer;
//	VECTOR pos;
//	VECTOR prevPos;
//	VECTOR move;
//	AnimationData animation[BOSS1_ANIM_MAX];
//	Boss1AnimationType boss1Anim;
//	BoxCollision boxCollision;
//};
//
//void InitBoss1();
//void LoadBoss1();
//void StartBoss1();
//void StepBoss1();
//void UpdateBoss1();
//void DrawBoss1();
//void FinBoss1();
//
//void CreateBoss1(VECTOR pos);
//Boss1Data* GetBoss1();

//void Boss1HitNormalBlockX(MapChipData mapChipData, Boss1Data* boss1);
//void Boss1HitNormalBlockY(MapChipData mapChipData, Boss1Data* boss1);

//void Boss1HitAttackDamage(Boss1Data* boss1);

//void Boss1HitAttack(AttackData* attack);