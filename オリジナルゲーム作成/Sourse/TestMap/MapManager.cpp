#include "MapManager.h"
#include "MapParameter.h"
#include "MapChip.h"
#include "Boss1MapChip.h"
#include "Block.h"
#include "../Player/Player.h"
#include "../Enemy/Slime/Slime.h"
#include "../Enemy/GrassRat/GrassRat.h"

#define CHECK_ROUND_NUM (2)

void InitMap()
{
}

void LoadMap()
{
    LoadBlock();
    LoadMapChipData();
}

void LoadBoss1Map()
{
	LoadBlock();
	LoadBoss1MapChipData();
}

void StartMap()
{
	CreateMap();
	CreateBoss1Map();
}

void DrawMap()
{
	DrawBlock();
}

void FinMap()
{
}

void ChceckMapPlayerCollision()
{
	PlayerData player = GetPlayer();
	int playerX = (int)(player.pos.x / MAP_CHIP_WIDTH);
	int playerY = (int)((player.pos.y + PLAYER_HEIGHT) / MAP_CHIP_HEIGHT);
	int left = playerX - CHECK_ROUND_NUM;
	int top = playerY - CHECK_ROUND_NUM;
	int right = playerX + CHECK_ROUND_NUM;
	int bottom = playerY + CHECK_ROUND_NUM;

	for (int y = top; y <= bottom; y++)
	{
		if (y < 0 || y >= MAP_CHIP_Y_NUM) continue;

		for (int x = left; x <= right; x++)
		{
			if (x < 0 || x >= MAP_CHIP_X_NUM) continue;

			MapChipData mapChipData = GetMapChipData(x, y);
			switch (mapChipData.mapChip)
			{
			case NORMAL_BLOCK_L:
			case NORMAL_BLOCK_C:
			case NORMAL_BLOCK_R:
			case WOODEN_BOX:
			case INVISIBLE_BLOCK:
				PlayerHitNormalBlockX(mapChipData);
				break;
			}
		}

		if (y < 0 || y >= BOSS1_MAP_CHIP_Y_NUM) continue;

		for (int x = left; x <= right; x++)
		{
			if (x < 0 || x >= BOSS1_MAP_CHIP_X_NUM) continue;

			Boss1MapChipData boss1mapChipData = GetBoss1MapChipData(x, y);
			switch (boss1mapChipData.mapChip)
			{
			case NORMAL_BLOCK_L:
			case NORMAL_BLOCK_C:
			case NORMAL_BLOCK_R:
			case INVISIBLE_BLOCK:
				PlayerHitNormalBlockX(boss1mapChipData);
				break;
			}
		}
	}

	for (int y = top; y <= bottom; y++)
	{
		if (y < 0 || y >= MAP_CHIP_Y_NUM) continue;

		for (int x = left; x <= right; x++)
		{
			if (x < 0 || x >= MAP_CHIP_X_NUM) continue;

			MapChipData mapChipData = GetMapChipData(x, y);
			switch (mapChipData.mapChip)
			{
			case NORMAL_BLOCK_L:
			case NORMAL_BLOCK_C:
			case NORMAL_BLOCK_R:
			case WOODEN_BOX:
			case INVISIBLE_BLOCK:
				PlayerHitNormalBlockY(mapChipData);
				break;
			}
		}

		if (y < 0 || y >= BOSS1_MAP_CHIP_Y_NUM) continue;

		for (int x = left; x <= right; x++)
		{
			if (x < 0 || x >= BOSS1_MAP_CHIP_X_NUM) continue;

			Boss1MapChipData bossMapChipData = GetBoss1MapChipData(x, y);
			switch (bossMapChipData.mapChip)
			{
			case NORMAL_BLOCK_L:
			case NORMAL_BLOCK_C:
			case NORMAL_BLOCK_R:
			case INVISIBLE_BLOCK:
				PlayerHitNormalBlockY(bossMapChipData);
				break;
			}
		}
	}

}

void ChceckMapSlimeCollision()
{
	SlimeData slime = GetSlime();
	int slimeX = (int)(slime.pos.x / MAP_CHIP_WIDTH);
	int slimeY = (int)((slime.pos.y + SLIME_HEIGHT) / MAP_CHIP_HEIGHT);
	int left = slimeX - CHECK_ROUND_NUM;
	int top = slimeY - CHECK_ROUND_NUM;
	int right = slimeX + CHECK_ROUND_NUM;
	int bottom = slimeY + CHECK_ROUND_NUM;

	for (int y = top; y <= bottom; y++)
	{
		if (y < 0 || y >= MAP_CHIP_Y_NUM) continue;

		for (int x = left; x <= right; x++)
		{
			if (x < 0 || x >= MAP_CHIP_X_NUM) continue;

			MapChipData mapChipData = GetMapChipData(x, y);
			switch (mapChipData.mapChip)
			{
			case NORMAL_BLOCK_L:
			case NORMAL_BLOCK_C:
			case NORMAL_BLOCK_R:
			case WOODEN_BOX:
			case INVISIBLE_BLOCK:
				SlimeHitNormalBlockX(mapChipData);
				break;
			}
		}
	}

	for (int y = top; y <= bottom; y++)
	{
		if (y < 0 || y >= MAP_CHIP_Y_NUM) continue;

		for (int x = left; x <= right; x++)
		{
			if (x < 0 || x >= MAP_CHIP_X_NUM) continue;

			MapChipData mapChipData = GetMapChipData(x, y);
			switch (mapChipData.mapChip)
			{
			case NORMAL_BLOCK_L:
			case NORMAL_BLOCK_C:
			case NORMAL_BLOCK_R:
			case WOODEN_BOX:
			case INVISIBLE_BLOCK:
				SlimeHitNormalBlockY(mapChipData);
				break;
			}
		}
	}

}

void ChceckMapGrassRatCollision()
{
	GrassRatData grassrat = GetGrassRat();
	int grassratX = (int)(grassrat.pos.x / MAP_CHIP_WIDTH);
	int grassratY = (int)((grassrat.pos.y + GRASSRAT_HEIGHT) / MAP_CHIP_HEIGHT);
	int left = grassratX - CHECK_ROUND_NUM;
	int top = grassratY - CHECK_ROUND_NUM;
	int right = grassratX + CHECK_ROUND_NUM;
	int bottom = grassratY + CHECK_ROUND_NUM;

	for (int y = top; y <= bottom; y++)
	{
		if (y < 0 || y >= MAP_CHIP_Y_NUM) continue;

		for (int x = left; x <= right; x++)
		{
			if (x < 0 || x >= MAP_CHIP_X_NUM) continue;

			MapChipData mapChipData = GetMapChipData(x, y);
			switch (mapChipData.mapChip)
			{
			case NORMAL_BLOCK_L:
			case NORMAL_BLOCK_C:
			case NORMAL_BLOCK_R:
			case WOODEN_BOX:
			case INVISIBLE_BLOCK:
				GrassRatHitNormalBlockX(mapChipData);
				break;
			}
		}

	}

	for (int y = top; y <= bottom; y++)
	{
		if (y < 0 || y >= MAP_CHIP_Y_NUM) continue;

		for (int x = left; x <= right; x++)
		{
			if (x < 0 || x >= MAP_CHIP_X_NUM) continue;

			MapChipData mapChipData = GetMapChipData(x, y);
			switch (mapChipData.mapChip)
			{
			case NORMAL_BLOCK_L:
			case NORMAL_BLOCK_C:
			case NORMAL_BLOCK_R:
			case WOODEN_BOX:
			case INVISIBLE_BLOCK:
				GrassRatHitNormalBlockY(mapChipData);
				break;
			}
		}
	}

}