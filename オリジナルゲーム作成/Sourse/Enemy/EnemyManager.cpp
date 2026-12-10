#include "DxLib.h"
#include "EnemyManager.h"
#include "../Enemy/Slime/Slime.h"
#include "../Enemy/GrassRat/GrassRat.h"

void InitEnemy()
{
	InitSlime();

	InitGrassRat();
}

void LoadEnemy()
{
	LoadSlime();

	LoadGrassRat();
}

void StartEnemy()
{
	StartSlime();

	StartGrassRat();
}

void StepEnemy()
{
	StepSlime();

	StepGrassRat();
}

void UpdateEnemy()
{
	UpdateSlime();

	UpdateGrassRat();
}

void DrawEnemy()
{
	DrawSlime();

	DrawGrassRat();
}

void FinEnemy()
{
	FinSlime();

	FinGrassRat();
}