#include "DxLib.h"
#include "Player.h"
#include "../Input/Input.h"
#include "../Collision/Collision.h"
#include "../Camera/Camera.h"
#include "../Skill/SkillManager.h"
#include "../Skill/Skill.h"
#include "../Scene/SceneManager.h"
#include "../Attack/AttackManager.h"

struct PlayerAnimationParam
{
	int interval;
	int frameNum;
	int width;
	int height;
};
const PlayerAnimationParam PLAYER_ANIM_PARAM[PLAYER_ANIM_MAX] =
{
	8, 1, 90, 76,
	4, 8, 98, 76,
	8, 1, 98, 76,
	8, 1, 98, 76,
	8, 1, 95, 76,
	4, 10, 110, 76,
	6, 8, 135, 76
};

#define PLAYER_DEFAULT_POS_X (100.0f)
#define PLAYER_DEFAULT_POS_Y (786.0f)
#define PLAYER_MOVE_SPEED (4.0f)
#define PLAYER_SKILL_INTERVAL (15)

#define PLAYER_JUMP_POWER (10.0f)
#define PLAYER_GRAVITY (0.4f)

#define PLAYER_SKILL_SPEED	  (10.0f)
#define PLAYER_SKILL_LIFE	  (600)
#define PLAYER_SKILL_OFFSET_X (23.0f)
#define PLAYER_SKILL_OFFSET_Y (-3.0f)

#define PLAYER_MAP_COLLISION_OFFSET (0.05f)
#define PLAYER_BOX_COLLISION_OFFSET_X (36)
#define PLAYER_BOX_COLLISION_OFFSET_Y (13)
#define PLAYER_BOX_COLLISION_WIDTH (25)
#define PLAYER_BOX_COLLISION_HEIGHT (49)

#define SKILL_LIFE (120)
#define SKILL_SPEED (20.0f)
#define SKILL_RADIUS (15.0f)

#define PLAYER_HP (100)
#define PLAYER_ATTACK_DAMAGE (10)

PlayerData g_PlayerData = { 0 };
PlayerData g_PrevPlayerData = { 0 };

static int g_SelectedSkill = 0;
static int g_SkillHandle[6];

bool IsShowDrawSelectSkill = false;

void StartPlayerAnimation(PlayerAnimationType anim);
void UpdatePlayerAnimation();
void CalcBoxCollision(PlayerData player, float& x, float& y, float& w, float& h);
void DrawSelectSkill();

void InitPlayer()
{
	g_PlayerData.pos.x = PLAYER_DEFAULT_POS_X;
	g_PlayerData.pos.y = PLAYER_DEFAULT_POS_Y;
	g_PlayerData.move.x = 0.0f;
	g_PlayerData.move.y = 0.0f;
	g_PlayerData.active = false;
	g_PlayerData.playAnim = PLAYER_ANIM_NONE;
	g_PlayerData.isAttack = false;
	g_PlayerData.attackTimer = 0;
	g_PlayerData.isPose = false;
	g_PlayerData.poseTimer = 0;
	g_PlayerData.skillIntervalTimer = 0;
	g_PlayerData.hp = 0;
	g_PlayerData.attack = 0;

	for (int i = 0; i < PLAYER_ANIM_MAX; i++)
	{
		InitAnimation(&g_PlayerData.animation[i]);
	}

	memset(&g_PlayerData.boxCollision, 0, sizeof(g_PlayerData.boxCollision));
}

void LoadPlayer()
{
	g_PlayerData.animation[PLAYER_ANIM_IDLE].handle = LoadGraph("Data/Player/Player_待機モーション.png");
	g_PlayerData.animation[PLAYER_ANIM_RUN].handle = LoadGraph("Data/Player/Player_移動モーション.png");
	g_PlayerData.animation[PLAYER_ANIM_JUMP].handle = LoadGraph("Data/Player/Player_ジャンプモーション.png");
	g_PlayerData.animation[PLAYER_ANIM_FALL].handle = LoadGraph("Data/Player/Player_落下モーション.png");
	g_PlayerData.animation[PLAYER_ANIM_LANDING].handle = LoadGraph("Data/Player/Player_着地モーション.png");
	g_PlayerData.animation[PLAYER_ANIM_ATTACK].handle = LoadGraph("Data/Player/Player_攻撃モーション.png");
	g_PlayerData.animation[PLAYER_ANIM_SKILL_POSE].handle = LoadGraph("Data/Player/Player_スキルモーション.png");
	g_SkillHandle[0] = LoadGraph("Data/Skill/Select_火（範囲攻撃）.png");
	g_SkillHandle[1] = LoadGraph("Data/Skill/Select_水（遠距離攻撃）.png");
	g_SkillHandle[2] = LoadGraph("Data/Skill/Select_雷（近距離攻撃）.png");
	g_SkillHandle[3] = LoadGraph("Data/Skill/Select_隕石（必殺技）.png");
	g_SkillHandle[4] = LoadGraph("Data/Skill/Select_足場生成.png");
	g_SkillHandle[5] = LoadGraph("Data/Skill/Select_時間停止.png");
}

void StartPlayer()
{
	g_PlayerData.active = true;

	g_PlayerData.boxCollision.pos.x = PLAYER_BOX_COLLISION_OFFSET_X;
	g_PlayerData.boxCollision.pos.y = PLAYER_BOX_COLLISION_OFFSET_Y;
	g_PlayerData.boxCollision.width = PLAYER_BOX_COLLISION_WIDTH;
	g_PlayerData.boxCollision.height = PLAYER_BOX_COLLISION_HEIGHT;

	g_PlayerData.skill = GetSelectedSkill();
	
	g_PlayerData.hp = PLAYER_HP;
	g_PlayerData.attack = PLAYER_ATTACK_DAMAGE;
	
	StartPlayerAnimation(PLAYER_ANIM_IDLE);
}

void StepPlayer()
{
	if (!g_PlayerData.active)
	{
		return;
	}

	g_PrevPlayerData = g_PlayerData;

	if (IsInputKey(KEY_D))
	{
		g_PlayerData.move.x = 0.0f;
		g_PlayerData.move.y = 0.0f;

		if (IsTriggerKey(KEY_LEFT))
		{
			g_SelectedSkill--;

			if (g_SelectedSkill < 0)
			{
				g_SelectedSkill = 5;
			}
		}
		else if (IsTriggerKey(KEY_RIGHT))
		{
			g_SelectedSkill++;

			if (g_SelectedSkill > 5)
			{
				g_SelectedSkill = 0;
			}
		}

		IsShowDrawSelectSkill = true;
		

		return;
	}
	else
	{
		IsShowDrawSelectSkill = false;
	}

	g_PlayerData.move.y += PLAYER_GRAVITY;

	if (g_PlayerData.skillIntervalTimer > 0)
	{
		g_PlayerData.skillIntervalTimer--;
	}

	g_PlayerData.move.x = 0.0f;

	if (IsInputKey(KEY_LEFT))
	{
		g_PlayerData.move.x = -PLAYER_MOVE_SPEED;
		g_PlayerData.isTurn = true;
	}
	else if (IsInputKey(KEY_RIGHT))
	{
		g_PlayerData.move.x = PLAYER_MOVE_SPEED;
		g_PlayerData.isTurn = false;
	}

	if (IsTriggerKey(KEY_SPACE))
	{
		if (!g_PlayerData.isAir)
		{
			g_PlayerData.move.y = -PLAYER_JUMP_POWER;
		}
	}

	if (IsTriggerKey(KEY_F) && !g_PlayerData.isAttack)
	{
		g_PlayerData.isAttack = true;
		g_PlayerData.attackTimer = 0;
		g_PlayerData.attack = PLAYER_ATTACK_DAMAGE;

		VECTOR vec;
		if (g_PlayerData.isTurn)
		{
			vec = VGet(g_PlayerData.pos.x - 100, g_PlayerData.pos.y, 0.0f);
		}
		else
		{
			vec = VGet(g_PlayerData.pos.x + 100, g_PlayerData.pos.y, 0.0f);
		}

		RequestAttack(3, vec, 100, 100);

		StartPlayerAnimation(PLAYER_ANIM_ATTACK);
	}


	if (IsTriggerKey(KEY_S) &&
		!g_PlayerData.isPose &&
		g_PlayerData.skillIntervalTimer <= 0)
	{
		g_PlayerData.skill = g_SelectedSkill;

		StartSkill(
			g_SelectedSkill,
			VGet(g_PlayerData.pos.x, g_PlayerData.pos.y, 0.0f),
			g_PlayerData.isTurn
		);

		g_PlayerData.isPose = true;
		g_PlayerData.poseTimer = 0;

		g_PlayerData.skillIntervalTimer = 60;

		StartPlayerAnimation(PLAYER_ANIM_SKILL_POSE);
	}

}

void UpdatePlayer()
{
	if (!g_PlayerData.active) return;

	if (IsInputKey(KEY_D))
	{
		return;
	}

	if (g_PlayerData.move.y < 0.0f || g_PlayerData.move.y > PLAYER_GRAVITY)
	{
		g_PlayerData.isAir = true;
	}

	if (g_PlayerData.isAttack)
	{
		g_PlayerData.attackTimer++;

		if (g_PlayerData.attackTimer >= 32)
		{
			g_PlayerData.isAttack = false;
			g_PlayerData.attackTimer = 0;
		}
	}

	if (g_PlayerData.isPose)
	{
		g_PlayerData.poseTimer++;

		if (g_PlayerData.poseTimer >= 32)
		{
			g_PlayerData.isPose = false;
			g_PlayerData.poseTimer = 0;
		}
	}

	if (g_PlayerData.pos.y > 1000)
	{
		g_PlayerData.hp = 0;

	}

	if (g_PlayerData.hp <= 0)
	{
		ChangeScene(SCENE_GAME_OVER);
	}

	g_PlayerData.pos.x += g_PlayerData.move.x;
	g_PlayerData.pos.y += g_PlayerData.move.y;

	UpdatePlayerAnimation();
}

void DrawPlayer()
{
	if (!g_PlayerData.active) return;

	CameraData camera = GetCamera();

	PlayerAnimationType animType = g_PlayerData.playAnim;
	AnimationData* animData = &g_PlayerData.animation[animType];
	DrawAnimation(animData, g_PlayerData.pos.x - camera.pos.x, g_PlayerData.pos.y - camera.pos.y, g_PlayerData.isTurn);
	if (IsShowDrawSelectSkill)
	{
		DrawSelectSkill();
	}
}

void FinPlayer()
{
	for (int i = 0; i < PLAYER_ANIM_MAX; i++)
	{
		DeleteGraph(g_PlayerData.animation[i].handle);
	}
}

PlayerData GetPlayer()
{
	return g_PlayerData;
}

int GetSelectedSkill()
{
	return g_SelectedSkill;
}

void PlayerHitNormalBlockX(MapChipData mapChipData)
{
	PlayerData player = g_PlayerData;
	BlockData* block = mapChipData.data;
	const float POS_OFFSET = PLAYER_MAP_COLLISION_OFFSET;
	const float SIZE_OFFSET = PLAYER_MAP_COLLISION_OFFSET * 2;

	player.isTurn = g_PrevPlayerData.isTurn;

	player.pos.x = g_PlayerData.pos.x;
	player.pos.y = g_PrevPlayerData.pos.y;

	float x, y, w, h;
	CalcBoxCollision(player, x, y, w, h);

	if (CheckSquareSquare(x + POS_OFFSET, y + POS_OFFSET, w - SIZE_OFFSET, h - SIZE_OFFSET, block->pos.x, block->pos.y, MAP_CHIP_WIDTH, MAP_CHIP_HEIGHT))
	{
		if (player.move.x > 0.0f)
		{
			g_PlayerData.pos.x -= (x + w) - block->pos.x;
		}
		else if (player.move.x < 0.0f)
		{
			g_PlayerData.pos.x += (block->pos.x + MAP_CHIP_WIDTH) - x;
		}
	}
}

void PlayerHitNormalBlockY(MapChipData mapChipData)
{
	PlayerData player = g_PlayerData;
	BlockData* block = mapChipData.data;
	const float POS_OFFSET = PLAYER_MAP_COLLISION_OFFSET;
	const float SIZE_OFFSET = PLAYER_MAP_COLLISION_OFFSET * 2;

	player.isTurn = g_PrevPlayerData.isTurn;

	float x, y, w, h;
	CalcBoxCollision(player, x, y, w, h);

	if (CheckSquareSquare(x + POS_OFFSET, y + POS_OFFSET, w - SIZE_OFFSET, h - SIZE_OFFSET,
		block->pos.x, block->pos.y, MAP_CHIP_WIDTH, MAP_CHIP_HEIGHT))
	{
		g_PlayerData.move.y = 0.0f;

		if (player.move.y > 0.0f)
		{
			g_PlayerData.pos.y -= (y + h) - block->pos.y;
			g_PlayerData.isAir = false;
		}
		else if (player.move.y < 0.0f)
		{
			g_PlayerData.pos.y += (block->pos.y + MAP_CHIP_WIDTH) - y;
		}
	}
}

void PlayerHitNormalBlockX(Boss1MapChipData boss1mapChipData)
{
	PlayerData player = g_PlayerData;
	BlockData* block = boss1mapChipData.data;
	const float POS_OFFSET = PLAYER_MAP_COLLISION_OFFSET;
	const float SIZE_OFFSET = PLAYER_MAP_COLLISION_OFFSET * 2;

	player.isTurn = g_PrevPlayerData.isTurn;

	player.pos.x = g_PlayerData.pos.x;
	player.pos.y = g_PrevPlayerData.pos.y;

	float x, y, w, h;
	CalcBoxCollision(player, x, y, w, h);

	if (CheckSquareSquare(x + POS_OFFSET, y + POS_OFFSET, w - SIZE_OFFSET, h - SIZE_OFFSET, block->pos.x, block->pos.y, MAP_CHIP_WIDTH, MAP_CHIP_HEIGHT))
	{
		if (player.move.x > 0.0f)
		{
			g_PlayerData.pos.x -= (x + w) - block->pos.x;
		}
		else if (player.move.x < 0.0f)
		{
			g_PlayerData.pos.x += (block->pos.x + MAP_CHIP_WIDTH) - x;
		}
	}
}

void PlayerHitNormalBlockY(Boss1MapChipData boss1mapChipData)
{
	PlayerData player = g_PlayerData;
	BlockData* block = boss1mapChipData.data;
	const float POS_OFFSET = PLAYER_MAP_COLLISION_OFFSET;
	const float SIZE_OFFSET = PLAYER_MAP_COLLISION_OFFSET * 2;

	player.isTurn = g_PrevPlayerData.isTurn;

	float x, y, w, h;
	CalcBoxCollision(player, x, y, w, h);

	if (CheckSquareSquare(x + POS_OFFSET, y + POS_OFFSET, w - SIZE_OFFSET, h - SIZE_OFFSET,
		block->pos.x, block->pos.y, MAP_CHIP_WIDTH, MAP_CHIP_HEIGHT))
	{
		g_PlayerData.move.y = 0.0f;

		if (player.move.y > 0.0f)
		{
			g_PlayerData.pos.y -= (y + h) - block->pos.y;
			g_PlayerData.isAir = false;
		}
		else if (player.move.y < 0.0f)
		{
			g_PlayerData.pos.y += (block->pos.y + MAP_CHIP_WIDTH) - y;
		}
	}
}

void StartPlayerAnimation(PlayerAnimationType anim)
{
	if (anim == g_PlayerData.playAnim) return;

	g_PlayerData.playAnim = anim;

	AnimationData* animData = &g_PlayerData.animation[anim];
	PlayerAnimationParam animParam = PLAYER_ANIM_PARAM[anim];

	StartAnimation(animData, g_PlayerData.pos.x, g_PlayerData.pos.y, animParam.interval, animParam.frameNum, animParam.width, animParam.height, true);
}

void UpdatePlayerAnimation()
{
	if (g_PlayerData.isAttack)
	{
		PlayerAnimationType animType = g_PlayerData.playAnim;
		AnimationData* animData = &g_PlayerData.animation[animType];
		UpdateAnimation(animData);
		return;
	}

	if (g_PlayerData.isPose)
	{
		PlayerAnimationType animType = g_PlayerData.playAnim;
		AnimationData* animData = &g_PlayerData.animation[animType];
		UpdateAnimation(animData);
		return;
	}

	if (!g_PlayerData.isAir)
	{
		if (g_PlayerData.move.x != 0.0f)
		{
			StartPlayerAnimation(PLAYER_ANIM_RUN);
		}
		else
		{
			StartPlayerAnimation(PLAYER_ANIM_IDLE);
		}
	}
	else
	{
		if (g_PlayerData.move.y < 0.0f)
		{
			StartPlayerAnimation(PLAYER_ANIM_JUMP);
		}
		else if (g_PlayerData.move.y > 0.0f)
		{
			StartPlayerAnimation(PLAYER_ANIM_FALL);
		}
	}

	PlayerAnimationType animType = g_PlayerData.playAnim;
	AnimationData* animData = &g_PlayerData.animation[animType];
	UpdateAnimation(animData);
}

void CalcBoxCollision(PlayerData player, float& x, float& y, float& w, float& h)
{
	
	x =	player.pos.x + player.boxCollision.pos.x;
	y = player.pos.y + player.boxCollision.pos.y;
	w = player.boxCollision.width;
	h = player.boxCollision.height;
}

void DrawSelectSkill()
{
	DrawExtendString(700, 100, 2, 2,"スキル一覧", GetColor(0, 0, 0));

	DrawGraph(550, 200, g_SkillHandle[g_SelectedSkill], TRUE);

	DrawExtendString(650, 500, 3, 3, "← →：SELECT", GetColor(0, 0, 0));
}

void PlayerDead()
{
	if (g_PlayerData.hp <= 0)
	{
		g_PlayerData.active = false;		
	}
}

void PlayerHitSlime()
{
	g_PlayerData.hp--;
	if (g_PlayerData.hp <= 0)
	{
		PlayerDead();
	}
}