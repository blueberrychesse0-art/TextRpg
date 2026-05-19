#pragma once
#include "Framework.h"
#include "../Item/Item.h"

class ItemManager
{
private:
	std::map<ItemType, Item*> items;						// 모든 아이템
	std::vector<RecipeInfo> craftableList; // 검색/출력 전용 리스트

public:
	ItemManager() {};
	void Init();
	void Release();

	Item* CreateItem(ItemType type);
	void SearchByName(const std::string& name);
	void SearchByIngredient(const std::string& ingredient);
	void ShowAllRecipes();
};

