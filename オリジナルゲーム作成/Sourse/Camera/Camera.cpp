#include "DxLib.h"
#include "Camera.h"
#include "../Input/Input.h"
#include "../Player/Player.h"
#include "../GameSetting/GameSetting.h"
#include "../Scene/SceneManager.h"

#define DEBUG_CAMERA_SPEED (4.0f)
#define CAMERA_SCROLL_SRART_X (200.0f)

CameraData g_CameraData = { 0 };

void InitCamera()
{
}

void StepCamera()
{
	PlayerData player = GetPlayer();

	// 横方向のブロックの数
	int BlockNum = MAP_CHIP_X_NUM;

	Scene scene = GetNowScene();

	if (scene == SCENE_BOSS1)
	{
		BlockNum = BOSS1_MAP_CHIP_X_NUM - 2;
	}
	else if (scene == SCENE_PLAY)
	{
		BlockNum = MAP_CHIP_X_NUM - 2;
	}

	if (player.pos.x < CAMERA_SCROLL_SRART_X)
	{
		g_CameraData.pos.x = 0.0f;
	}
	else if (player.pos.x > BlockNum * MAP_CHIP_WIDTH - SCREEN_WIDTH + CAMERA_SCROLL_SRART_X)
	{
		g_CameraData.pos.x = BlockNum * MAP_CHIP_WIDTH - SCREEN_WIDTH;
	}
	else
	{
		g_CameraData.pos.x = player.pos.x - CAMERA_SCROLL_SRART_X;
	}

	if (g_CameraData.pos.x < 0)
	{
		g_CameraData.pos.x = 0;
	}
}

void DrawCamera()
{
}

CameraData GetCamera()
{
	return g_CameraData;
}