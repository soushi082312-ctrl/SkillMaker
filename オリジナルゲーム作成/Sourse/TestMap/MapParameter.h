#pragma once
#include "DxLib.h"

#define BLOCK_MAX 1024
#define MAP_CHIP_X_NUM (104)
#define MAP_CHIP_Y_NUM (18)
#define BOSS1_MAP_CHIP_X_NUM (26)
#define BOSS1_MAP_CHIP_Y_NUM (18)
#define MAP_CHIP_WIDTH (50.0f)
#define MAP_CHIP_HEIGHT (50.0f)

enum MapChipType
{
	MAP_CHIP_NONE,
	NORMAL_BLOCK_L,
	NORMAL_BLOCK_C,
	NORMAL_BLOCK_R,
	WOODEN_BOX,
	INVISIBLE_BLOCK = 99,
	BLOCK_TYPE_MAX,
};

struct BlockData
{
	bool active;
	int handle;
	MapChipType type;
	VECTOR pos;
	float width;
	float height;
};

struct MapChipData
{
	int mapChip;
	BlockData* data;
};

struct Boss1MapChipData
{
	int mapChip;
	BlockData* data;
};