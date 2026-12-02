#include "DxLib.h"
#include "../../Scene/SceneManager.h"
#include "../../TestMap/MapManager.h"
#include "../../Player/Player.h"
#include "../../BackGround/BackGround.h"
#include "../../Enemy/EnemyManager.h"
#include "../../BackGround/BackGround.h"
#include "../../Skill/Skill.h"
#include "../../Camera/Camera.h"
#include "../../Collision/Collision.h"

void InitPlayScene()
{
	InitBackGround();

	InitPlayer();

	InitEnemy();

	InitSkill();

	InitMap();

	InitCamera();
}

void LoadPlayScene()
{
	LoadBackGround("Data/Map/背景_平原.png", BACK_GROUND_LAYER_1);

    LoadPlayer();

	LoadEnemy();

	LoadSkill();

	LoadMap();
}

void StartPlayScene()
{
	StartPlayer();

	StartEnemy();

	StartMap();
}

void StepPlayScene()
{
	StepBackGround();

	StepPlayer();

	StepEnemy();

	StepSkill();

	StepCamera();
}

void UpdatePlayScene()
{
	UpdateBackGround();

	UpdatePlayer();

	UpdateEnemy();

	UpdateSkill();

	CheckCollision();
}

void DrawPlayScene()
{	
	DrawBackGround();

	DrawEnemy();

	DrawMap();
   
	DrawPlayer();
	
	DrawSkill();
	
	DrawCamera();
}

void FinPlayScene()
{
	FinBackGround();

	FinMap();

	FinPlayer();

	FinEnemy();

	FinSkill();
}