#include "ItemManager.h"
#include "../Item/Potion.h"
#include "../Item/Ingredient.h"

void ItemManager::Init()
{
	Release();

    // 제작가능한 아이템들
    {
        items[ItemType::HPPotion] = new Potion(ItemType::Potion, { 50, 0 }, 10, "체력 물약", 5);
        craftableList.push_back({ "체력 물약", {{"허브", 1}, {"맑은물", 1}} });

        items[ItemType::MPPotion] = new Potion(ItemType::Potion, { 0, 50 }, 15, "마나 물약", 5);
        craftableList.push_back({ "마나 물약", {{"허브", 1}, {"베리", 1}} });
    }
    
    items[ItemType::SlimeJelly] = new Ingredient(ItemType::SlimeJelly, 10, "슬라임 젤리", 10);
    items[ItemType::Herb] = new Ingredient(ItemType::Herb, 5, "허브", 30);
    items[ItemType::Water] = new Ingredient(ItemType::Water, 2, "맑은물", 30);
    items[ItemType::Berry] = new Ingredient(ItemType::Berry, 3, "베리", 30);

}

void ItemManager::Release()
{
    for (auto& pair : items)
    {
        delete pair.second;
    }
    items.clear();
}

Item* ItemManager::CreateItem(ItemType type)
{
    if (items.count(type)) 
    {
        return items[type]->Clone();
    }
    return nullptr;
}

void ItemManager::SearchByName(const std::string& name)
{
    for (const auto& recipe : craftableList)
    {
        if (recipe.resultName == name)
        {
            std::cout << "-> " << recipe.resultName << ": ";
            for (const auto& ingrd : recipe.ingredients)
            {
                std::cout << ingrd.name << " x" << ingrd.requiredCount << ", ";
            }
            std::cout << std::endl;
        }
    }
}

void ItemManager::SearchByIngredient(const std::string& ingredient)
{
    for (const auto& recipe : craftableList)
    {
        for (const auto& ingrd : recipe.ingredients)
        {
            if (ingrd.name == ingredient)
            {
                std::cout << "-> " << recipe.resultName << ": (";
                for (const auto& r : recipe.ingredients)
                {
                    std::cout << r.name << " x" << r.requiredCount << ", ";
                }
                std::cout << ")" << std::endl;
                break;
            }
        }
    }
}

void ItemManager::ShowAllRecipes()
{
    for (const auto& recipe : craftableList)
    {
        std::cout << "-> " << recipe.resultName << ": ";
        for (const auto& ingrd : recipe.ingredients)
        {
            std::cout << ingrd.name << " x" << ingrd.requiredCount << ", ";
        }
        std::cout << std::endl;
    }
}



