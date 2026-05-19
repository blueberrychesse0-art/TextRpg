#pragma once
#include "Framework.h"
#include "../Object/Object.h"
#include "../Object/Player/Player.h"
#include "../Object/Player/Warrior.h"
#include "../Object/Player/Mage.h"
#include "../Object/Player/Rogue.h"
#include "../Object/Player/Archer.h"
#include "../Object/Monster/Monster.h"
#include "../Object/Inventory.h"
#include "../Item/Item.h"
#include "Spawner.h"
#include "ItemManager.h"
#include "InputManager.h"

class GameManager
{
private:
	static GameManager* instance;
	Player* player = nullptr;
	GameState gameState = GameState::CreatePlayer;
	Spawner spawner;

	std::vector<Monster*> monsters;
	ItemManager* itemManager = nullptr;
	InputManager Input;

private:
	GameManager() {}
	GameManager(const GameManager&) {}
	GameManager& operator=(const GameManager&) {}

public:
	static GameManager* getInstance();
	~GameManager();

	void SetGameState(GameState gameState) { this->gameState = gameState; }
	GameState GetGameState() const { return gameState; }

	void CreatePlayer();
	void DrawScreen(DrawMenu screen, std::string name = "");
	void Battle(MonsterType type);
	void DunGeon();
	void MainMenu();
	void PotionShop();
	void Init();
	void Release();
	void OnMonsterDeath(Monster* monster);
};

