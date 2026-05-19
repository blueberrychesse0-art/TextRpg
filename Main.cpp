#include "Manager/Gamemanager.h"

GameManager* GameManager::instance = nullptr;

int main()
{
	GameManager::getInstance()->Init();
	GameManager::getInstance()->SetGameState(GameState::CreatePlayer);

	while (true)
	{
		switch (GameManager::getInstance()->GetGameState())
		{
		case GameState::CreatePlayer:
			GameManager::getInstance()->CreatePlayer();
			break;
		case GameState::Battle:
			GameManager::getInstance()->DunGeon();
			break;
		case GameState::StartGame:
			GameManager::getInstance()->MainMenu();
			break;
		case GameState::PotionShop:
			GameManager::getInstance()->PotionShop();
			break;
		case GameState::EndGame:
			GameManager::getInstance()->Release();
			exit(0);
			break;
		default:
			break;
		}
	}
	return 0;
}