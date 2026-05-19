#pragma once
#include "Item.h"

class Ingredient : public Item
{
public:
	Ingredient(ItemType type, int price, std::string itemName, int maxCount = 100, int count = 1) 
		: Item(type, price,  itemName, maxCount, count) {}

	Ingredient* Clone() const { return new Ingredient(*this); }
};

