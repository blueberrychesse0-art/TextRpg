#include "Dragon.h"

float Dragon::Attack(Object* object)
{
    std::cout << "드래곤 브래스!" << std::endl;
    return object->TakeDamage(this->GetAtk());
}
