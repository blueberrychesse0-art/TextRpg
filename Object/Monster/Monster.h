#pragma once
#include "../Object.h"

class Monster : public Object
{
protected:
	MonsterType type;
	std::vector<DropInfo> dropTable;
	int exp;
public:
	Monster(std::string name, MonsterType type, int lv, float health, float mana, float atk, float def, int exp)
		: Object(name, lv, health, mana, atk, def), type(type), exp(exp) {}

	virtual float Attack(Object* object) override;
	
	std::string GetTypeName() const;
	std::vector<DropResult> GetDroppedTable();
	int GetExp() { return exp; }
};

