#include "Warrior.h"

float Warrior::Attack(Object* object)
{
	std::cout << "장검을 휘두른다!" << std::endl;

	return object->TakeDamage(this->GetAtk());
}