#include "DxLib.h"
#include "BackGround.h"

#define BACK_GROUND_WIDTH	(1600)
#define BACK_GROUND_HEIGHT	(900)

int g_BackGroundHandle;

struct BackGroundData
{
	int handle;
	VECTOR pos;
};
BackGroundData g_BackGroundData[BACK_GROUND_LAYER_MAX] = { 0 };

void InitBackGround()
{
	for (int i = 0; i < BACK_GROUND_LAYER_MAX; i++)
	{
		g_BackGroundData[i].handle = 0;
		g_BackGroundData[i].pos.x = 0.0f;
		g_BackGroundData[i].pos.y = 0.0f;
	}
}

void LoadBackGround(const char* path, BackGroundLayer layer)
{
	g_BackGroundHandle = LoadGraph(path);
}

void StepBackGround()
{
}

void UpdateBackGround()
{
}

void DrawBackGround()
{
	DrawGraph(0, 0, g_BackGroundHandle, TRUE);
}

void FinBackGround()
{
	for (int i = 0; i < BACK_GROUND_LAYER_MAX; i++)
	{
		if (g_BackGroundData[i].handle != 0)
		{
			DeleteGraph(g_BackGroundData[i].handle);
			g_BackGroundData[i].handle = 0;
		}
	}
}