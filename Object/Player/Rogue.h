#pragma once
#include "Player.h"
class Rogue :
    public Player
{
public:
    Rogue(std::string name, PlayerJob job, int lv, float health, float mana, float atk, float def, int curExp = 0, int maxExp = 100)
        : Player(name, job, lv, health, mana, atk, def, curExp, maxExp) {}

    float Attack(Object* object) override;
};

