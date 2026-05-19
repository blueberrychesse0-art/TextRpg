#pragma once
#include "../Manager/Framework.h"

class Object;

class Item
{
protected:
	ItemType type;
	int price;
	std::string itemName;
	int count;			// 현재 아이템갯수
	int maxCount;		// 최대 스택 수

public:
	Item(ItemType type, int price,  std::string itemName, int maxCount = 100, int count = 1)
		: type(type), price(price), itemName(itemName), maxCount(maxCount), count(count){}

	// getter
	ItemType GetItemCode() const { return type; }
	int GetPrice() const { return price; }
	std::string GetItemName() const { return itemName; }
	int GetCount() const { return count; }
	int GetMaxCount() const { return maxCount; }

	// setter
	void SetPrice(int price) { this->price = price; }
	void SetItemName(std::string itemName) { this->itemName = itemName; }
	void SetCount(int count) { this->count = count; }

	void AddCount(int amount) { count += amount; }
	void RemoveCount(int amount) { count -= amount; }
	bool IsFull() const { return count >= maxCount; }

	// 나중에 꼭 delete 하기
	virtual Item* Clone() const { return new Item(*this); }

	virtual bool Use(Object* object) { return false; }

};

