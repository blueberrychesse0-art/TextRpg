#pragma once
#include "Monster.h"

class Slime : public Monster
{
public:
    Slime(std::string name = "ΩΩ∂Û¿”", MonsterType type = MonsterType::Slime, int lv = 1, 
        float health = 50.0f, float mana = 10.0f, float atk = 15.0f, float def = 2.0f, int exp = 20)
        : Monster(name, type, lv, health, mana, atk, def, exp) 
    {
        dropTable.push_back({ ItemType::SlimeJelly, 0.6f, 2, 4 });
        dropTable.push_back({ ItemType::HPPotion, 0.1f });
        dropTable.push_back({ ItemType::Water, 0.4f, 1, 3 });
    }

    float Attack(Object* object) override;
};

