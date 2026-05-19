#include "Spawner.h"
#include "../Object/Monster/Monster.h"
#include "../Object/Monster/Slime.h"
#include "../Object/Monster/Goblin.h"
#include "../Object/Monster/Orc.h"
#include "../Object/Monster/Dragon.h"

Spawner::Spawner()
{
	std::random_device rd;
	engine.seed(rd());
}

Monster* Spawner::SpawnRandomMonster()
{
	// 몬스터 랜덤 선택
	std::discrete_distribution<int> weightDist({ 70, 30 });
	int roll = weightDist(engine);

	// 몬스터 스탯 살짝씩 변화
	std::uniform_real_distribution<float> statsOffset(0.9f, 1.1f);
	float bonusMultiplier = statsOffset(engine);

	MonsterType selected = MonsterType::None;


	if (roll == 0) selected = MonsterType::Slime;
	else selected = MonsterType::Goblin;

    Monster* newMonster = nullptr;

    // 몬스터 생성
    switch (selected)
    {
    case MonsterType::Slime:
        newMonster = new Slime();
        break;
    case MonsterType::Goblin:
        newMonster = new Goblin();
        break;
    }

    return newMonster;
}

Monster* Spawner::SpawnMonster(MonsterType type)
{
    Monster* newMonster = nullptr;

    // 몬스터 생성
    switch (type)
    {
    case MonsterType::Slime:
        newMonster = new Slime();
        break;
    case MonsterType::Goblin:
        newMonster = new Goblin();
        break;
    case MonsterType::Orc:
        newMonster = new Orc();
        break;
    case MonsterType::Dragon:
        newMonster = new Dragon();
        break;
    }

    return newMonster;
}
