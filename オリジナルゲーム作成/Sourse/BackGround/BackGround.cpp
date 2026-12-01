#include "DxLib.h"
#include "BackGround.h"

#define BACK_GROUND_WIDTH	(1600)
#define BACK_GROUND_HEIGHT	(900)

int g_BackGroundHandle;

struct BackGroundData
{
	int handle;
};
BackGroundData g_BackGroundData[BACK_GROUND_LAYER_MAX] = { 0 };