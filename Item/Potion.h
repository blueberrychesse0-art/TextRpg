#pragma once
#include "Item.h"

class Potion : public Item
{
private:
	PotionEffect potionEffect;
public:
	Potion(ItemType type, PotionEffect potionEffect, int price, std::string itemName, int maxCount = 100, int count = 1) 
		: Item(type, price, itemName, maxCount, count), potionEffect(potionEffect) {}

	Potion* Clone() const { return new Potion(*this); }

	bool Use(Object* object) override;
};

