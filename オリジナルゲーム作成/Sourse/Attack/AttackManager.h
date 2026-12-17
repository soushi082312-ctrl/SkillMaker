#pragma once
#include "../Collision/Collision.h"

void InitAttack();
void LoadAttack();
void StartAttack();
void StepAttack();
void UpdateAttack();
void DrawAttack();
void FinAttack();

struct AttackData
{
	bool active;
	VECTOR pos;
	int width;
	int height;
	int handle;
	int timer;
	BoxCollision boxCollision;
};

void RequestAttack(int timer, VECTOR pos, int width, int height);

void CheckAttackSlimeCollision();
void CheckAttackGrassRatCollision();
void CheckAttackWoodenBlockCollision();