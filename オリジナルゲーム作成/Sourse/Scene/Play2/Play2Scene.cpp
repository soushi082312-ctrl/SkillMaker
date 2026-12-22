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

void InitPlay2Scene()
{
	InitBackGround();

	InitPlayer();

	InitEnemy();

	InitSkill();

	InitMap();

	InitCamera();
}

void LoadPlay2Scene()
{
	LoadBackGround("Data/Map2/魔界.png", BACK_GROUND_LAYER_1);

	LoadPlayer();

	LoadEnemy();

	LoadSkill();

	LoadMap();
}

void StartPlay2Scene()
{
	StartPlayer();

	StartEnemy();

	StartMap();
}

void StepPlay2Scene()
{
	StepBackGround();

	StepPlayer();

	StepEnemy();

	StepSkill();

	StepCamera();
}

void UpdatePlay2Scene()
{
	UpdateBackGround();

	UpdatePlayer();

	UpdateEnemy();

	UpdateSkill();

	CheckCollision();
}

void DrawPlay2Scene()
{

}

void FinPlay2Scene()
{

}