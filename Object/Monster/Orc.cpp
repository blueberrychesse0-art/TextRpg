#include "Orc.h"

float Orc::Attack(Object* object)
{
	return object->TakeDamage(this->GetAtk());
}
