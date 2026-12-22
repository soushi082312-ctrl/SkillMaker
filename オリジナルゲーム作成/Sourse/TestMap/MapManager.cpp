#include "MapManager.h"
#include "MapParameter.h"
#include "MapChip.h"
#include "Boss1MapChip.h"
#include "Block.h"
#include "../Player/Player.h"
#include "../Enemy/Slime/Slime.h"
#include "../Enemy/GrassRat/GrassRat.h"
#include "../Scene/SceneManager.h"

#define CHECK_ROUND_NUM (2)

void InitMap()
{
	InitBlock();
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
}

void StartBoss1Map()
{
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

	int x_num = GetCurrentMapChipDataXNum();
	int y_num = GetCurrentMapChipDataYNum();

	for (int y = top; y <= bottom; y++)
	{
		if (y < 0 || y >= y_num) continue;

		for (int x = left; x <= right; x++)
		{
			if (x < 0 || x >= x_num) continue;

			MapChipData mapChipData = GetCurrentMapChipData(x, y);
			switch (mapChipData.mapChip)
			{
			case NORMAL_BLOCK_L:
			case NORMAL_BLOCK_C:
			case NORMAL_BLOCK_R:
			case WOODEN_BLOCK:
			case INVISIBLE_BLOCK:
				PlayerHitNormalBlockX(mapChipData);
				break;
			}
		}
	}

	for (int y = top; y <= bottom; y++)
	{
		if (y < 0 || y >= y_num) continue;

		for (int x = left; x <= right; x++)
		{
			if (x < 0 || x >= x_num) continue;

			MapChipData mapChipData = GetCurrentMapChipData(x, y);

			switch (mapChipData.mapChip)
			{
			case NORMAL_BLOCK_L:
			case NORMAL_BLOCK_C:
			case NORMAL_BLOCK_R:
			case WOODEN_BLOCK:
			case INVISIBLE_BLOCK:			
				PlayerHitNormalBlockY(mapChipData);
				break;

			case NEXT_STAGE:
				ChangeScene(SCENE_BOSS1);
				break;
			}
		}

	}

}

void ChceckMapSlimeCollision()
{
	SlimeData* slime = GetSlime();
	for (int i = 0; i < SLIME_MAX; i++, slime++)
	{
		int slimeX = (int)(slime->pos.x / MAP_CHIP_WIDTH);
		int slimeY = (int)((slime->pos.y + SLIME_HEIGHT) / MAP_CHIP_HEIGHT);
		int left = slimeX - CHECK_ROUND_NUM;
		int top = slimeY - CHECK_ROUND_NUM;
		int right = slimeX + CHECK_ROUND_NUM;
		int bottom = slimeY + CHECK_ROUND_NUM;

		int x_num = GetCurrentMapChipDataXNum();
		int y_num = GetCurrentMapChipDataYNum();

		for (int y = top; y <= bottom; y++)
		{
			if (y < 0 || y >= y_num) continue;

			for (int x = left; x <= right; x++)
			{
				if (x < 0 || x >= x_num) continue;

				MapChipData mapChipData = GetCurrentMapChipData(x, y);

				switch (mapChipData.mapChip)
				{
				case NORMAL_BLOCK_L:
				case NORMAL_BLOCK_C:
				case NORMAL_BLOCK_R:
				case WOODEN_BLOCK:
				case INVISIBLE_ENEMY_WALL:
				case INVISIBLE_BLOCK:
					SlimeHitNormalBlockX(mapChipData, slime);
					break;
				}
			}
		}

		for (int y = top; y <= bottom; y++)
		{
			if (y < 0 || y >= y_num) continue;

			for (int x = left; x <= right; x++)
			{
				if (x < 0 || x >= x_num) continue;

				MapChipData mapChipData = GetCurrentMapChipData(x, y);
				switch (mapChipData.mapChip)
				{
				case NORMAL_BLOCK_L:
				case NORMAL_BLOCK_C:
				case NORMAL_BLOCK_R:
				case WOODEN_BLOCK:
				case INVISIBLE_ENEMY_WALL:
				case INVISIBLE_BLOCK:
					SlimeHitNormalBlockY(mapChipData, slime);
					break;
				}
			}
		}
	}
}

void ChceckMapGrassRatCollision()
{
	GrassRatData* grassrat = GetGrassRat();
	for (int i = 0; i < GRASSRAT_MAX; i++, grassrat++)
	{
		int grassratX = (int)(grassrat->pos.x / MAP_CHIP_WIDTH);
		int grassratY = (int)((grassrat->pos.y + GRASSRAT_HEIGHT) / MAP_CHIP_HEIGHT);
		int left = grassratX - CHECK_ROUND_NUM;
		int top = grassratY - CHECK_ROUND_NUM;
		int right = grassratX + CHECK_ROUND_NUM;
		int bottom = grassratY + CHECK_ROUND_NUM;

		int x_num = GetCurrentMapChipDataXNum();
		int y_num = GetCurrentMapChipDataYNum();

		for (int y = top; y <= bottom; y++)
		{
			if (y < 0 || y >= y_num) continue;

			for (int x = left; x <= right; x++)
			{
				if (x < 0 || x >= x_num) continue;

				MapChipData mapChipData = GetCurrentMapChipData(x, y);
				switch (mapChipData.mapChip)
				{
				case NORMAL_BLOCK_L:
				case NORMAL_BLOCK_C:
				case NORMAL_BLOCK_R:
				case WOODEN_BLOCK:
				case INVISIBLE_ENEMY_WALL:
				case INVISIBLE_BLOCK:
					GrassRatHitNormalBlockX(mapChipData, grassrat);
					break;
				}
			}

		}

		for (int y = top; y <= bottom; y++)
		{
			if (y < 0 || y >= y_num) continue;

			for (int x = left; x <= right; x++)
			{
				if (x < 0 || x >= x_num) continue;

				MapChipData mapChipData = GetCurrentMapChipData(x, y);
				switch (mapChipData.mapChip)
				{
				case NORMAL_BLOCK_L:
				case NORMAL_BLOCK_C:
				case NORMAL_BLOCK_R:
				case WOODEN_BLOCK:
				case INVISIBLE_ENEMY_WALL:
				case INVISIBLE_BLOCK:
					GrassRatHitNormalBlockY(mapChipData, grassrat);
					break;
				}
			}
		}
	}
}


MapChipData GetCurrentMapChipData(int x, int y)
{
	MapChipData mapChipData = { 0 };

	switch (GetNowScene())
	{
	case SCENE_PLAY:
		mapChipData = GetMapChipData(x, y);
		break;
	case SCENE_BOSS1:
		mapChipData = GetBoss1MapChipData(x, y);
		break;
	}

	return mapChipData;
}



int GetCurrentMapChipDataXNum()
{
	int num = 0;

	switch (GetNowScene())
	{
	case SCENE_PLAY:
		num = MAP_CHIP_X_NUM;
		break;
	case SCENE_BOSS1:
		num = BOSS1_MAP_CHIP_X_NUM;
		break;
	}

	return num;
}


int GetCurrentMapChipDataYNum()
{
	int num = 0;

	switch (GetNowScene())
	{
	case SCENE_PLAY:
		num = MAP_CHIP_Y_NUM;
		break;
	case SCENE_BOSS1:
		num = BOSS1_MAP_CHIP_Y_NUM;
		break;
	}

	return num;
}

