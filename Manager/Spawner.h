#pragma once
#include "Framework.h"

class Monster;

class Spawner
{
private:
	std::mt19937 engine;
public:
	Spawner();
	Monster* SpawnRandomMonster();
	Monster* SpawnMonster(MonsterType type);
};

