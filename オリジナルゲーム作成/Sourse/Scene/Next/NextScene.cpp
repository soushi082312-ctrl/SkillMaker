#include "DxLib.h"
#include "NextScene.h"
#include "../../BackGround/BackGround.h"
#include "../../Input/Input.h"
#include "../../Scene/SceneManager.h"

int g_NextHandle = 0;

int g_NextReStartHandle = 0;

int g_BackGroundNextHandle = 0;

void InitNextScene()
{
	InitBackGround();

}

void LoadNextScene()
{
	g_BackGroundNextHandle = LoadGraph("Data/Map/背景_平原.png");
	g_NextHandle = LoadGraph("Data/Scene/ボス撃破.png");
	g_NextReStartHandle = LoadGraph("Data/Scene/次のステージへ.png");
}

void StartNextScene()
{

}

void StepNextScene()
{

}

void UpdateNextScene()
{
	if (IsTriggerKey(KEY_F))
	{
		ChangeScene(SCENE_PLAY2);
	}
}

void DrawNextScene()
{
	DrawGraph(0, 0, g_BackGroundNextHandle, false);
	DrawGraph(288, 83, g_NextHandle, true);
	DrawGraph(564, 510, g_NextReStartHandle, true);
}

void FinNextScene()
{
	FinBackGround();
}
