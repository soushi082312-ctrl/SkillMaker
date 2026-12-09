#include "DxLib.h"
#include "GrassRat.h"
#include "../../Collision/Collision.h"
#include "../../Camera/Camera.h"

struct GrassRatAnimationParam
{
	int interval;
	int frameNum;
	int width;
	int height;
};

const GrassRatAnimationParam GRASSRAT_ANIM_PARAM[GRASSRAT_ANIM_MAX] =
{
	8, 6, 27, 30,
};

#define GRASSRAT_DEFAULT_POS_X (500.0f)
#define GRASSRAT_DEFAULT_POS_Y (824.0f)
#define GRASSRAT_MOVE_SPEED (1.0f)

#define GRASSRAT_GRAVITY (0.4f)

#define GRASSRAT_MAP_COLLISION_OFFSET (0.05f)
#define GRASSRAT_BOX_COLLISION_OFFSET_X (24)
#define GRASSRAT_BOX_COLLISION_OFFSET_Y (20)
#define GRASSRAT_BOX_COLLISION_WIDTH (20)
#define GRASSRAT_BOX_COLLISION_HEIGHT (4)

#define GRASSRAT_HP (20)

#define GRASSRAT_ATTACK_DAMAGE (10)

GrassRatData g_GrassRatData = { 0 };

void InitGrassRat()
{
	g_GrassRatData.pos.x = GRASSRAT_DEFAULT_POS_X;
	g_GrassRatData.pos.y = GRASSRAT_DEFAULT_POS_Y;
	g_GrassRatData.move.x = 0.0f;
	g_GrassRatData.move.y = 0.0f;
	g_GrassRatData.active = false;
	g_GrassRatData.handle = 0;
	g_GrassRatData.hp = 0;
	g_GrassRatData.grassratanim = GRASSRAT_ANIM_NONE;

	for (int i = 0; i < GRASSRAT_ANIM_MAX; i++)
	{
		InitAnimation(&g_GrassRatData.animation[i]);
	}
}