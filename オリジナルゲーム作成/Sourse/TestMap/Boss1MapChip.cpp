#include "Boss1MapChip.h"
#include "DxLib.h"
#include "../GameSetting/GameSetting.h"
#include "MapParameter.h"
#include "Block.h"

Boss1MapChipData g_Boss1MapChip[BOSS1_MAP_CHIP_Y_NUM][BOSS1_MAP_CHIP_X_NUM] = { 0 };

void LoadBoss1MapChipData()
{
	FILE* fp;
	if (fopen_s(&fp, "Data/BossMap/Map.bin", "rb") != 0) return;

	for (int i = 0; i < BOSS1_MAP_CHIP_Y_NUM; i++)
	{
		for (int j = 0; j < BOSS1_MAP_CHIP_X_NUM; j++)
		{
			int map = fgetc(fp);
			g_Boss1MapChip[i][j].mapChip = map;
		}
	}
}

void CreateBoss1Map()
{
	for (int i = 0; i < BOSS1_MAP_CHIP_Y_NUM; i++)
	{
		for (int j = 0; j < BOSS1_MAP_CHIP_X_NUM; j++)
		{
			MapChipType type =
				(MapChipType)g_Boss1MapChip[i][j].mapChip;

			if (type == MAP_CHIP_NONE) continue;

			VECTOR pos = VGet(j * MAP_CHIP_WIDTH, i * MAP_CHIP_HEIGHT, 0.0f);
			g_Boss1MapChip[i][j].data = CreateBlock(type, pos);
		}
	}
}

Boss1MapChipData GetBoss1MapChipData(int x, int y)
{
	return g_Boss1MapChip[y][x];
}