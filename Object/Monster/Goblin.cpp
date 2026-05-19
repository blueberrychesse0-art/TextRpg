#include "Goblin.h"

float Goblin::Attack(Object* object)
{
	return object->TakeDamage(this->GetAtk());
}
