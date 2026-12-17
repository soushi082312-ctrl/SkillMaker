#pragma once
#include "MapParameter.h"

void InitMap();
void LoadMap();
void LoadBoss1Map();
void LoadMap2();
void StartMap();
void StartBoss1Map();
void DrawMap();
void FinMap();

void ChceckMapPlayerCollision();
void ChceckMapSlimeCollision();
void ChceckMapGrassRatCollision();


MapChipData GetCurrentMapChipData(int x, int y);
int GetCurrentMapChipDataXNum();
int GetCurrentMapChipDataYNum();

