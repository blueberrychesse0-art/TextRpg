#pragma once
#include "Monster.h"

class Goblin : public Monster
{
public:
	Goblin(std::string name = "°íºí¸°", MonsterType type = MonsterType::Goblin, int lv = 3,
		float health = 80.0f, float mana = 20.0f, float atk = 20.0f, float def = 5.0f, int exp = 30)
		: Monster(name, type, lv, health, mana, atk, def, exp)
	{
		dropTable.push_back({ ItemType::HPPotion, 0.3f });
		dropTable.push_back({ ItemType::Berry, 0.5f });
	}

	float Attack(Object* object) override;
};

