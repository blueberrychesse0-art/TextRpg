#pragma once
#include "../../Manager/Framework.h"
#include "../Object.h"

class Item;

class Player : public Object
{
protected:
	PlayerJob job;
	int curExp;
	int maxExp;
public:
	Player(std::string name, PlayerJob job, int lv, float health, float mana, float atk, float def, int curExp = 0, int maxExp = 100)
		: Object(name, lv, health, mana, atk, def), job(job), curExp(curExp), maxExp(maxExp) {}

	virtual float Attack(Object* object) override;
	void AddExp(int exp);

	std::string GetJobName() const;

	void SetCurExp(int exp) { curExp = exp; }
	void SetMaxExp(int exp) { maxExp = exp; }
	

	int GetCurExp() { return curExp; }
	int GetMaxExp() { return maxExp; }

	bool UseItem(int index);
};

