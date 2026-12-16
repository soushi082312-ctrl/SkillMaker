#include "DxLib.h"
#include "../../Scene/SceneManager.h"
#include "BOSS1.h"
#include "../../TestMap/MapManager.h"
#include "../../Player/Player.h"
#include "../../BackGround/BackGround.h"
#include "../../Enemy/EnemyManager.h"
#include "../../BackGround/BackGround.h"
#include "../../Skill/Skill.h"
#include "../../Camera/Camera.h"
#include "../../Collision/Collision.h"



void InitBoss1Scene()
{
	InitBackGround();

	InitPlayer();

	InitEnemy();

	InitSkill();

	InitMap();

	InitCamera();
}

void LoadBoss1Scene()
{
	LoadBackGround("Data/Map/背景_平原.png", BACK_GROUND_LAYER_1);

	LoadPlayer();

	LoadEnemy();

	LoadSkill();

	LoadBoss1Map();
}

void StartBoss1Scene()
{
	StartPlayer();

	StartEnemy();

	StartMap();
}

void StepBoss1Scene()
{
	StepBackGround();

	StepPlayer();

	StepEnemy();

	StepSkill();

	StepCamera();
}

void UpdateBoss1Scene()
{
	UpdateBackGround();

	UpdatePlayer();

	UpdateEnemy();

	UpdateSkill();

	CheckCollision();
}

void DrawBoss1Scene()
{
	DrawBackGround();

	DrawEnemy();

	DrawMap();

	DrawPlayer();

	DrawSkill();

	DrawCamera();
}

void FinBoss1Scene()
{
	FinBackGround();

	FinMap();

	FinPlayer();

	FinEnemy();

	FinSkill();
}