#include "Rogue.h"

float Rogue::Attack(Object* object)
{
	int damage = (int)this->atk / 5;
	float damageSum = 0;

	damageSum += object->TakeDamage((float)damage);

	std::cout << "단검을 찌른다! " << damageSum << "데미지 (x5)" << std::endl;;

	for (int i = 0; i < 4; ++i)
	{
		damageSum += object->TakeDamage((float)damage);
	}

	return damageSum;
}