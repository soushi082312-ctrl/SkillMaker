#include "DxLib.h"
#include "GameOveraScene.h"
#include "../../BackGround/BackGround.h"

int g_GameOverHandle = 0;

void InitGameOverScene()
{
	InitBackGround();

}

void LoadGameOverScene()
{
	g_GameOverHandle = LoadGraph("");
}

void StartGameOverScene()
{

}

void StepGameOverScene()
{

}

void UpdateGameOverScene()
{

}

void DrawGameOverScene()
{
	DrawBackGround();
}

void FinGameOverScene()
{
	FinBackGround();
}