#include "Object.h"

Object::Object(std::string name, int lv, float health, float mana, float atk, float def)
	: name(name), lv(lv), maxHealth(health), curHealth(health),
	maxMana(mana), curMana(mana), atk(atk), def(def)
{
}

void Object::ApplyEffect(const PotionEffect& effect)
{
	curHealth += effect.hpAmount;
	if (curHealth > maxHealth)
		curHealth = maxHealth;

	curMana += effect.mpAmount;
	if (curMana > maxMana)
		curMana = maxMana;
}

float Object::TakeDamage(float damage)
{
	float deal = damage - this->GetDef();

	if (deal < 1.0f)
	{
		deal = 1.0f;
	}

	this->curHealth -= deal;

	return deal;
}
