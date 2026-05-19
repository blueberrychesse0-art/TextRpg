#pragma once
#include "Monster.h"

class Orc : public Monster
{
public:
	Orc(std::string name = "ø¿≈©", MonsterType type = MonsterType::Orc, int lv = 5,
		float health = 100.0f, float mana = 50.0f, float atk = 40.0f, float def = 10.0f, int exp = 50)
		: Monster(name, type, lv, health, mana, atk, def, exp)
	{
		dropTable.push_back({ ItemType::HPPotion, 0.5f });
	}

	float Attack(Object* object) override;
};

