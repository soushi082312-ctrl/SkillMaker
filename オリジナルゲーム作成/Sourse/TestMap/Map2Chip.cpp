#include "MapChip.h"
#include "DxLib.h"
#include "../GameSetting/GameSetting.h"
#include "MapParameter.h"
#include "Block.h"

MapChipData g_Map2Chip[MAP2_CHIP_Y_NUM][MAP2_CHIP_X_NUM] = { 0 };

void LoadMap2ChipData()
{
	FILE* fp;
	if (fopen_s(&fp, "Data/Map2/Map.bin", "rb") != 0) return;

	for (int i = 0; i < MAP2_CHIP_Y_NUM; i++)
	{
		for (int j = 0; j < MAP2_CHIP_X_NUM; j++)
		{
			int map = fgetc(fp);
			g_Map2Chip[i][j].mapChip = map;
		}
	}
}

void CreateMap2Chip()
{
	for (int i = 0; i < MAP2_CHIP_Y_NUM; i++)
	{

	}
}