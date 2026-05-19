#pragma once
#include "Monster.h"
class Dragon : public Monster
{
public:
	Dragon(std::string name = "µå·¡°ï", MonsterType type = MonsterType::Dragon, int lv = 10,
		float health = 200.0f, float mana = 100.0f, float atk = 60.0f, float def = 20.0f, int exp = 200)
		: Monster(name, type, lv, health, mana, atk, def, exp)
	{
		//dropTable.push_back({ ItemType::HPPotion, 0.3f });
	}

	float Attack(Object* object) override;
};

