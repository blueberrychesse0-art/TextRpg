#include "Potion.h"
#include "../Object/Object.h"

bool Potion::Use(Object* object)
{
	if (object == nullptr) return false;

	float preHP = object->GetCurHealth();
	float preMP = object->GetCurMana();

	object->ApplyEffect(potionEffect);
	if (potionEffect.hpAmount > 0)
	{
		std::cout << "HP " << potionEffect.hpAmount << " 회복 (" << preHP << " -> " << object->GetCurHealth() << ")" << std::endl;
	}
	if (potionEffect.mpAmount > 0)
	{
		std::cout << "MP " << potionEffect.mpAmount << " 회복 (" << preMP << " -> " << object->GetCurMana() << ")" << std::endl;
	}
	return true;
}
