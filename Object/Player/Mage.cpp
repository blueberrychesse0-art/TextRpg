#include "Mage.h"

float Mage::Attack(Object* object)
{
	std::cout << "파이어볼 발사!" << std::endl;

	return object->TakeDamage(this->GetAtk());
}