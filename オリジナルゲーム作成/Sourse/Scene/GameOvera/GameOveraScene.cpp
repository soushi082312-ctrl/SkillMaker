#include "DxLib.h"
#include "GameOveraScene.h"
#include "../../BackGround/BackGround.h"
#include "../../Input/Input.h"
#include "../../Scene/SceneManager.h"

int g_GameOverHandle = 0;

int g_GameOverReStartHandle = 0;

int g_BackGroundGameOverHandle = 0;

void InitGameOverScene()
{
	InitBackGround();

}

void LoadGameOverScene()
{
	g_BackGroundGameOverHandle = LoadGraph("Data/Scene/ゲームオーバー背景.png");
	g_GameOverHandle = LoadGraph("Data/Scene/ゲームオーバー.png");
	g_GameOverReStartHandle = LoadGraph("Data/Scene/リスタート文字.png");
}

void StartGameOverScene()
{

}

void StepGameOverScene()
{

}

void UpdateGameOverScene()
{
	if (IsTriggerKey(KEY_F))
	{
		ChangeScene(SCENE_PLAY);
	}
}

void DrawGameOverScene()
{
	DrawGraph(0, 0, g_BackGroundGameOverHandle, false);
	DrawGraph(288, 83, g_GameOverHandle, true);
	DrawGraph(564, 510, g_GameOverReStartHandle, true);
}

void FinGameOverScene()
{
	FinBackGround();
}
