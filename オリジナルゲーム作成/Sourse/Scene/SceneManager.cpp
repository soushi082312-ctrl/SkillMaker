#include "SceneManager.h"
#include "Play/PlayScene.h"
#include "Play2/Play2Scene.h"
#include "Boss1/Boss1Scene.h"
#include "Next/NextScene.h"
#include "GameOvera/GameOveraScene.h"

Scene g_NowScene = SCENE_PLAY;

Scene g_NextScene = SCENE_PLAY;

SceneState g_SceneState = SCENE_STATE_INIT;

bool g_IsLoopEnd = false;

Scene GetNowScene()
{
	return g_NowScene;
}

void SceneManagerUpdate()
{
	switch (g_SceneState)
	{
	case SCENE_STATE_INIT:
		InitScene();

		g_SceneState = SCENE_STATE_LOAD;
		break;

	case SCENE_STATE_LOAD:
		LoadScene();

		g_IsLoopEnd = false;

		g_SceneState = SCENE_STATE_START;
		break;

	case SCENE_STATE_START:
		StartScene();

		g_SceneState = SCENE_STATE_LOOP;
		break;

	case SCENE_STATE_LOOP:	
		StepScene();
		UpdateScene();
		DrawScene();

		if (g_IsLoopEnd)
		{
			g_SceneState = SCENE_STATE_FIN;
		}
		break;

	case SCENE_STATE_FIN:	
		FinScene();

		g_NowScene = g_NextScene;
		
		g_SceneState = SCENE_STATE_INIT;
		break;
	}
}

void InitScene()
{
	switch (g_NowScene)
	{
	case SCENE_PLAY:	
		InitPlayScene();
		break;

	case SCENE_BOSS1:
		InitBoss1Scene();
		break;

	case SCENE_NEXT:
		InitNextScene();
		break;

	case SCENE_PLAY2:
		InitPlay2Scene();
		break;
	
	case SCENE_GAME_OVER:
		InitGameOverScene();
		break;
	}
}

void LoadScene()
{
	switch (g_NowScene)
	{
	case SCENE_PLAY:	
		LoadPlayScene();
		break;

	case SCENE_BOSS1:
		LoadBoss1Scene();
		break;

	case SCENE_NEXT:
		LoadNextScene();
		break;

	case SCENE_PLAY2:
		LoadPlay2Scene();
		break;
	
	case SCENE_GAME_OVER:
		LoadGameOverScene();
		break;
	}
}

void StartScene()
{
	switch (g_NowScene)
	{
	case SCENE_PLAY:	
		StartPlayScene();
		break;

	case SCENE_BOSS1:
		StartBoss1Scene();

	case SCENE_NEXT:
		StartNextScene();

	case SCENE_PLAY2:
		StartPlay2Scene();
		break;
	
	case SCENE_GAME_OVER:
		StartGameOverScene();
		break;
	}
}

void StepScene()
{
	switch (g_NowScene)
	{
	case SCENE_PLAY:	
		StepPlayScene();
		break;

	case SCENE_BOSS1:
		StepBoss1Scene();
		break;

	case SCENE_NEXT:
		StepNextScene();
		break;

	case SCENE_PLAY2:
		StepPlay2Scene();
		break;
	
	case SCENE_GAME_OVER:
		StepGameOverScene();
		break;
	}
}

void UpdateScene()
{
	switch (g_NowScene)
	{
	case SCENE_PLAY:	
		UpdatePlayScene();
		break;

	case SCENE_BOSS1:
		UpdateBoss1Scene();
		break;

	case SCENE_NEXT:
		UpdateNextScene();
		break;

	case SCENE_PLAY2:
		UpdatePlay2Scene();
		break;
	
	case SCENE_GAME_OVER:
		UpdateGameOverScene();
		break;
	}
}

void DrawScene()
{
	switch (g_NowScene)
	{
	case SCENE_PLAY:	
		DrawPlayScene();
		break;

	case SCENE_BOSS1:
		DrawBoss1Scene();
		break;

	case SCENE_NEXT:
		DrawNextScene();
		break;

	case SCENE_PLAY2:
		DrawPlay2Scene();
		break;
	
	case SCENE_GAME_OVER:
		DrawGameOverScene();
		break;
	}
}

void FinScene()
{
	switch (g_NowScene)
	{
	case SCENE_PLAY:	
		FinPlayScene();
		break;

	case SCENE_BOSS1:
		FinBoss1Scene();
		break;

	case SCENE_NEXT:
		FinNextScene();
		break;

	case SCENE_PLAY2:
		FinPlay2Scene();
		break;
	
	case SCENE_GAME_OVER:
		FinGameOverScene();
		break;
	}


}

void ChangeScene(Scene scene)
{
	g_NextScene = scene;

	g_IsLoopEnd = true;
}