#pragma once
#include "../Manager/Framework.h"
#include "../Item/Item.h"
#include "Inventory.h"

class Object
{
protected:
	std::string name;
	int lv;
	float curHealth;
	float maxHealth;
	float curMana;
	float maxMana;
	float atk;
	float def;

	Inventory<Item*> inventory;

	// юс╫ц
	int hpPotion = 5;
	int mpPotion = 5;

public:

	Object(std::string name, int lv, float health, float mana, float atk, float def);
	virtual ~Object() = default;
	// getter
	std::string GetName() const { return name; }
	float GetCurHealth() const { return curHealth; }
	float GetMaxHealth() const { return maxHealth; }
	float GetCurMana() const { return curMana; }
	float GetMaxMana() const { return maxMana; }
	float GetAtk() const { return atk; }
	float GetDef() const { return def; }
	int GetLv() const { return lv; }
	Inventory<Item*>& GetInventory() { return inventory; }

	int GetHPPotion() const { return hpPotion; }
	int GetMPPotion() const { return mpPotion; }

	// setter
	void SetName(std::string name) { this->name = name; }
	void SetCurHealth(float curHealth) { this->curHealth = curHealth; }
	void SetMaxHealth(float maxHealth) { this->maxHealth = maxHealth; }
	void SetCurMana(float curMana) { this->curMana = curMana; }
	void SetMaxMana(float maxMana) { this->maxMana = maxMana; }
	void SetAtk(float atk) { this->atk = atk; }
	void SetDef(float def) { this->def = def; }

	void SetHPPotion(int count) { this->hpPotion = count; }
	void SetMPPotion(int count) { this->mpPotion = count; }

	virtual float Attack(Object* object) = 0;
	virtual float TakeDamage(float damage);
	void ApplyEffect(const PotionEffect& effect);
};

