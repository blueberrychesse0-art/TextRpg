#include "Archer.h"

float Archer::Attack(Object* object)
{
	int damage = (int)this->atk / 3;
	float damageSum = 0;

	damageSum += object->TakeDamage((float)damage);

	std::cout << "화살을 쏜다! " <<  damageSum << "데미지 (x3)" << std::endl;;

	for (int i = 0; i < 2; ++i)
	{
		damageSum += object->TakeDamage((float)damage);
	}

	return damageSum;
}
