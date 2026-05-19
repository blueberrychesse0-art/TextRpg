#include "Slime.h"

float Slime::Attack(Object* object)
{
	return object->TakeDamage(this->GetAtk());
}
