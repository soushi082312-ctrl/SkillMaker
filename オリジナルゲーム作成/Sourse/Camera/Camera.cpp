#include "DxLib.h"
#include "Camera.h"
#include "../Input/Input.h"
#include "../Player/Player.h"
#include "../GameSetting/GameSetting.h"

#define DEBUG_CAMERA_SPEED (4.0f)
#define CAMERA_SCROLL_SRART_X (200.0f)

CameraData g_CameraData = { 0 };

void InitCamera()
{
}

void StepCamera()
{
	PlayerData player = GetPlayer();

	if (player.pos.x < CAMERA_SCROLL_SRART_X)
	{
		g_CameraData.pos.x = 0.0f;
	}
	else if (player.pos.x > 102 * MAP_CHIP_WIDTH - SCREEN_WIDTH + CAMERA_SCROLL_SRART_X)
	{
		g_CameraData.pos.x = 102 * MAP_CHIP_WIDTH - SCREEN_WIDTH;
	}
	else
	{
		g_CameraData.pos.x = player.pos.x - CAMERA_SCROLL_SRART_X;
	}
}

void DrawCamera()
{
}

CameraData GetCamera()
{
	return g_CameraData;
}