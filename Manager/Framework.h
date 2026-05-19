#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <random>
#include <map>


// item
enum class ItemType
{
	None = 0,
	Potion = 1000,
	HPPotion,
	MPPotion,
	SlimeJelly,
	Herb,
	Water,
	Berry,
};

struct DropInfo
{
	ItemType type;   // 아이템타입
	float chance;    // 드랍 확률 (0.0f ~ 1.0f)
	int minCount;    // 최소 개수 (기본값 1)
	int maxCount;    // 최대 개수 (기본값 1)

	DropInfo(ItemType t, float c, int min = 1, int max = 1)
		: type(t), chance(c), minCount(min), maxCount(max) {}
};

struct DropResult
{
	ItemType type;
	int count;

	DropResult(ItemType t, int c) : type(t), count(c) {}
};

struct ItemRecipe 
{
	std::string name;
	int requiredCount;
};

struct RecipeInfo
{
	std::string resultName;
	std::vector<ItemRecipe> ingredients;
};

struct PotionEffect 
{
    int hpAmount = 0;
    int mpAmount = 0;
};

// player
enum class PlayerJob
{
	None = 0,
	Warrior,
	Mage,
	Rogue,
	Archer
};

enum class PlayerBattleAction
{
	None = 0,
	Attack,
	UseItem,
	ViewTarget,
	Escape,
};

// monster
enum class MonsterType
{
	None = 0,
	Slime = 400,
	Goblin,
	Orc,
	Dragon,
};


// draw 
enum class DrawMenu
{
	None = 0,
	TopMenu = 100,
	PlayerStat,
	PreMenu,
	WaitMenu,
	SelectJobMenu,
	MainMenu,
	Inventory,
	BattleMenu,
	TargetMonsterStat,
	PotionShopMenu,
};

enum class GameState
{
	None = 0,
	CreatePlayer = 200,
	SelectJob,
	StartGame,
	Battle,
	PotionShop,
	EndGame,
};

enum class PotionShopMenu
{
	None = 0,
	SeeAllRecipe,
	SearchPotionName,
	SearchPotionIngredient,
	Quit,
};

inline std::string JobToString(PlayerJob job) 
{
	switch (job) 
	{
	case PlayerJob::Warrior: 
		return "전사";
	case PlayerJob::Mage:
		return "마법사";
	case PlayerJob::Rogue:
		return "도적";
	case PlayerJob::Archer:
		return "궁수";
	default:
		return "무직";
	}
}

inline std::string MonsterTypeToString(MonsterType type) 
{
	switch (type) 
	{
	case MonsterType::Slime:  
		return "슬라임";
	case MonsterType::Goblin: 
		return "고블린";
	case MonsterType::Orc:
		return "오크";
	case MonsterType::Dragon:
		return "드래곤";
	default:
		return "알수없음";
	}
}

template <typename T>
constexpr int ToInt(T e) 
{
	return static_cast<int>(e);
}