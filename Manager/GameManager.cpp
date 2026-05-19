#include "GameManager.h"

GameManager* GameManager::getInstance()
{
	if (instance == nullptr)
	{
		instance = new GameManager();
	}

	return instance;
}

GameManager::~GameManager()
{
	if (player != nullptr)
	{
		delete player;
	}
	if (instance != nullptr)
	{
		delete instance;
	}
	if (itemManager != nullptr)
	{
		delete itemManager;
	}
}

void GameManager::DrawScreen(DrawMenu screen, std::string name)
{
	switch (screen)
	{
	case DrawMenu::TopMenu:
		std::cout << "===========================================" << std::endl;
		std::cout << "     [ 던전 탈출 텍스트 RPG ]               " << std::endl;
		std::cout << "===========================================" << std::endl;
		break;
	case DrawMenu::PlayerStat:
		std::cout << std::endl << "------------------------------------" << std::endl;
		std::cout << "닉네임: " << player->GetName() << "  |  직업: " << player->GetJobName() 
			<< "  |  Lv." << player->GetLv() << " (" << player->GetCurExp() << "/" << player->GetMaxExp() << ")" << std::endl;
		std::cout << "HP: " << player->GetCurHealth() << " / " << player->GetMaxHealth() << "     ";
		std::cout << "MP: " << player->GetCurMana() << " / " << player->GetMaxMana() << "     " << std::endl;
		std::cout << "공격력: " << player->GetAtk() << "         ";
		std::cout << "방어력: " << player->GetDef() << "     " << std::endl;
		std::cout << "------------------------------------" << std::endl;
		break;
	case DrawMenu::PreMenu:
		std::cout << "* HP 포션 5개, MP 포션 5개가 기본 지급되었습니다. " << std::endl;
		std::cout << "====================================" << std::endl;
		std::cout << "< 캐릭터 강화 >                      " << std::endl;
		std::cout << "1. HP UP    2. MP UP   3. 공격력 2배 " << std::endl;
		std::cout << "4. 방어력 2배  5. 현재 능력치  0. 게임 시작 " << std::endl;
		std::cout << "====================================" << std::endl;
		break;
	case DrawMenu::WaitMenu:
		std::cout << std::endl << "엔터를 눌러 다음으로";
		std::cin.get();
		system("cls");
		break;
	case DrawMenu::SelectJobMenu:
		std::cout << "< 전직 시스템 > " << std::endl;
		std::cout << name << "님, 직업을 선택해주세요." << std::endl;
		std::cout << ToInt(PlayerJob::Warrior) << ". 전사  " << ToInt(PlayerJob::Mage) << ". 마법사  "
			<< ToInt(PlayerJob::Rogue) << ". 도적  " << ToInt(PlayerJob::Archer) << ". 궁수  " << std::endl;
		break;
	case DrawMenu::MainMenu:
		std::cout << std::endl << "=== 메인 메뉴 ===" << std::endl;
		std::cout << "1. 던전 입장" << std::endl;
		std::cout << "2. 인벤토리 확인" << std::endl;
		std::cout << "3. 포션 제작소" << std::endl;
		std::cout << "4. 플레이어 스탯 확인" << std::endl;
		std::cout << "0. 게임 종료" << std::endl;
		break;
	case DrawMenu::Inventory:
		std::cout << "[ 인벤토리  (" << player->GetInventory().GetCount() << "/" << player->GetInventory().GetCapacity() << ")   ]" << std::endl;
		for (int i = 0; i < player->GetInventory().GetCapacity(); ++i)
		{
			std::cout << i + 1 << ". ";
			if (player->GetInventory()[i] == nullptr)
			{
				std::cout << "-------";
			}
			else
			{
				std::cout << player->GetInventory()[i]->GetItemName() << " x " << player->GetInventory()[i]->GetCount()
					<< " (" << player->GetInventory()[i]->GetPrice() * player->GetInventory()[i]->GetCount() << "G)";
			}
			std::cout << std::endl;
		}
		break;
	case DrawMenu::BattleMenu:
		std::cout << ToInt(PlayerBattleAction::Attack) << ". 공격" << std::endl;
		std::cout << ToInt(PlayerBattleAction::UseItem) << ". 아이템 사용" << std::endl;
		std::cout << ToInt(PlayerBattleAction::ViewTarget) << ". 적 정보보기" << std::endl;
		std::cout << ToInt(PlayerBattleAction::Escape) << ". 도망" << std::endl;
		break;
	case DrawMenu::TargetMonsterStat:
		std::cout << std::endl << "------------------------------------" << std::endl;
		std::cout << "이름: " << monsters[0]->GetName() << "  |  Lv." << monsters[0]->GetLv() << std::endl;
		std::cout << "HP: " << monsters[0]->GetCurHealth() << " / " << monsters[0]->GetMaxHealth() << "     ";
		std::cout << "MP: " << monsters[0]->GetCurMana() << " / " << monsters[0]->GetMaxMana() << "     " << std::endl;
		std::cout << "공격력: " << monsters[0]->GetAtk() << "         ";
		std::cout << "방어력: " << monsters[0]->GetDef() << "     " << std::endl;
		std::cout << "------------------------------------" << std::endl;
		break;
	case DrawMenu::PotionShopMenu:
		std::cout << "=== 포션 제작소 ===" << std::endl;
		std::cout << ToInt(PotionShopMenu::SeeAllRecipe) << ". 전체 레시피 보기" << std::endl;
		std::cout << ToInt(PotionShopMenu::SearchPotionName) << ". 포션 이름으로 검색" << std::endl;
		std::cout << ToInt(PotionShopMenu::SearchPotionIngredient) << ". 재료로 검색" << std::endl;
		std::cout << "0. 돌아가기" << std::endl;
		break;
	default:
		break;
	}
	
}

void GameManager::Battle(MonsterType type)
{
	//monsters.push_back(spawner.SpawnRandomMonster());
	monsters.push_back(spawner.SpawnMonster(type));

	float tempHp;
	float damage;
	std::cout << monsters[0]->GetTypeName() << "이 등장했다!" << std::endl;
	std::cout << std::endl << "--- 플레이어 턴 ---" << std::endl << std::endl;
	DrawScreen(DrawMenu::BattleMenu);

	while (monsters[0]->GetCurHealth() > 0 && player->GetCurHealth() > 0)
	{
		// 플레이어 턴		
		int select = -1;
		std::cout << "\n선택: ";
		Input.GetInput(select);

		system("cls");

		std::cout << std::endl << "----- 플레이어 턴 -----" << std::endl;
		DrawScreen(DrawMenu::BattleMenu);
		std::cout << std::endl;

		if (select == ToInt(PlayerBattleAction::Attack))
		{
			tempHp = monsters[0]->GetCurHealth();
			damage = player->Attack(monsters[0]);
			std::cout << monsters[0]->GetTypeName() << "에게 총" << damage << "데미지!" << std::endl;
			std::cout << monsters[0]->GetTypeName() << " HP:  " << tempHp << " -> " << monsters[0]->GetCurHealth();
			if (monsters[0]->GetCurHealth() <= 0)
			{
				std::cout << " (사망)";
				std::cout << std::endl << "★ 전투 승리!" << std::endl;
				OnMonsterDeath(monsters[0]);
				break;
			}
			std::cout << std::endl << "-------------------" << std::endl;
		}
		else if (select == ToInt(PlayerBattleAction::UseItem))
		{
			int index = -1;
			DrawScreen(DrawMenu::Inventory);
			std::cout << "사용할 아이템 번호: ";
			Input.GetInput(index);
			player->UseItem(index);
		}
		else if (select == ToInt(PlayerBattleAction::ViewTarget))
		{
			DrawScreen(DrawMenu::TargetMonsterStat);
			continue;
		}
		else if(select == ToInt(PlayerBattleAction::Escape))
		{
			break;
		}
		else
		{
			continue;
		}

		
		// 몬스터 턴
		if (player->GetCurHealth() > 0)
		{
			std::cout << std::endl << "----- " << monsters[0]->GetTypeName() << " 턴----- " << std::endl << std::endl;
			tempHp = player->GetCurHealth();
			damage = monsters[0]->Attack(player);
			std::cout << player->GetName() << "에게 " << damage << "데미지!" << std::endl;
			std::cout << player->GetName() << " HP:  " << tempHp << " -> " << player->GetCurHealth();
			if (player->GetCurHealth() <= 0)
			{
				std::cout << " (사망)";
				std::cout << std::endl << "게임 패배!" << std::endl;
				SetGameState(GameState::EndGame);
				break;
			}
			std::cout << std::endl << "-------------------" << std::endl;

			std::cout << std::endl << "--- 플레이어 턴 ---" << std::endl << std::endl;
			DrawScreen(DrawMenu::BattleMenu);
		}
	}

	std::cout << std::endl;

	if (player->GetCurHealth() > 0.0f && monsters[0]->GetCurHealth() > 0.0f)
	{
		std::cout << "도망!" << std::endl;
		SetGameState(GameState::StartGame);
	}

	for (auto m : monsters)
	{
		delete m;
	}
	monsters.clear();

	DrawScreen(DrawMenu::WaitMenu);
	
}

void GameManager::DunGeon()
{
	MonsterType dungeon[4] = { MonsterType::Slime, MonsterType::Goblin, MonsterType::Orc, MonsterType::Dragon };
	for (int i = 0; i < 3; ++i)
	{
		if (gameState == GameState::Battle)
		{
			std::cout << "======= " << i + 1 << " 번 방 =======" << std::endl;
			Battle(dungeon[i]);
		}
	}
	if (gameState == GameState::Battle)
	{
		system("cls");
		std::cout << "\n★ 보스방 개방!" << std::endl;
		Battle(dungeon[3]);
		if (gameState == GameState::Battle)
		{
			std::cout << MonsterTypeToString(dungeon[3]) << "을 처치했습니다!" << std::endl;
			std::cout << "=== 게임 클리어! ===" << std::endl;
			gameState = GameState::EndGame;
			std::cin.get();
		}
	}
}

void GameManager::CreatePlayer()
{
	std::string name;
	float hp = 0.0f;
	float mp = 0.0f;
	float atk = 0.0f;
	float def = 0.0f;
	int hpPotion = 5;
	int mpPotion = 5;

	// 기본 정보
	while (1)
	{
		DrawScreen(DrawMenu::TopMenu);
		std::cout << std::endl;

		// 이름
		if (name.empty())
		{
			std::cout << "용사의 이름을 입력해주세요: ";
			Input.GetInput(name);
			system("cls");
			continue;
		}
		
		//체력 마나
		if (!hp)
		{
			while (1)
			{
				std::cout << "HP와 MP를 입력해주세요: ";
				Input.GetInput(hp);
				Input.GetInput(mp);

				if (hp >= 50 && mp >= 50)
				{
					break;
				}
				else
				{
					std::cout << "HP나 MP의 값이 너무 작습니다. 다시 입력해주세요." << std::endl;
				}
			}
			system("cls");
			continue;
		}
		if (!atk)
		{
			while (1)
			{
				std::cout << "공격력과 방어력을 입력해주세요: ";
				Input.GetInput(atk);
				Input.GetInput(def);

				if (atk >= 20 && def >= 10)
				{
					break;
				}
				else
				{
					std::cout << "공격력이나 방어력이 너무 작습니다. 다시 입력해주세요." << std::endl;
				}
			}
			system("cls");
			continue;
		}
		std::cout << "====================================" << std::endl;
		std::cout << name << " 의 현재 능력치 " << std::endl;
		std::cout << "====================================" << std::endl;
		std::cout << "HP: " << hp << "            " << "MP:  " << mp << std::endl;
		std::cout << "공격력: " << atk << "         " << "방어력: " << def << std::endl;

		DrawScreen(DrawMenu::WaitMenu);
		break;
	}

	// 스탯 변경
	DrawScreen(DrawMenu::PreMenu);
	while (GetGameState() != GameState::SelectJob)
	{
		std::cout << "번호를 선택해주세요: ";
		int num = -1;
		Input.GetInput(num);
		system("cls");
		DrawScreen(DrawMenu::PreMenu);
		switch (num)
		{
		case 0:
			std::cout << "게임을 시작합니다!" << std::endl;
			SetGameState(GameState::SelectJob);
			break;
		case 1:
			if (!hpPotion)
			{
				std::cout << "* 포션 부족! *" << std::endl;
				break;
			}

			hpPotion--;
			hp += 20.0f;
			std::cout << " * HP가 20 증가했습니다. (HP 포션 차감 : 남은 포션 " << hpPotion << "개)" << std::endl;
			break;
		case 2:
			if (!mpPotion)
			{
				std::cout << "* 포션 부족! *" << std::endl;
				break;
			}

			mpPotion--;
			mp += 20.0f;;
			std::cout << " * MP가 20 증가했습니다. (MP 포션 차감 : 남은 포션 " << mpPotion << "개)" << std::endl;
			break;
		case 3:
			std::cout << " 공격력이 2배가 되었습니다. " << std::endl;
			atk *= 2.0f;
			break;
		case 4:
			std::cout << " 방어력이 2배가 되었습니다. " << std::endl;
			def *= 2.0f;
			break;
		case 5:
			std::cout << "====================================" << std::endl;
			std::cout << name << " 의 현재 능력치 " << std::endl;
			std::cout << "====================================" << std::endl;
			std::cout << "HP: " << hp << "            " << "MP:  " << mp << std::endl;
			std::cout << "공격력: " << atk << "         " << "방어력: " << def << std::endl;
			break;
		default:
			break;
		}
	}
	DrawScreen(DrawMenu::WaitMenu);

	// 직업 선택
	int job = -1;
	DrawScreen(DrawMenu::SelectJobMenu, name);
	while (job < ToInt(PlayerJob::Warrior) || job > ToInt(PlayerJob::Archer))
	{
		Input.GetInput(job);
		system("cls");
		DrawScreen(DrawMenu::SelectJobMenu, name);

		switch (job)
		{
		case ToInt(PlayerJob::Warrior):
			player = new Warrior(name, PlayerJob::Warrior, 1, hp+50.0f, mp, atk, def);
			std::cout << "* 전사로 전직하였습니다. (HP + 50)" << std::endl;
			break;
		case ToInt(PlayerJob::Mage):
			player = new Mage(name, PlayerJob::Mage, 1, hp, mp+50.0f, atk, def);
			std::cout << "* 마법사로 전직하였습니다. (MP + 50)" << std::endl;
			break;
		case ToInt(PlayerJob::Rogue):
			player = new Rogue(name, PlayerJob::Rogue, 1, hp+20.0f, mp, atk+10.0f, def);
			std::cout << "* 도적으로 전직하였습니다. (HP + 20), (ATK + 10)" << std::endl;
			break;
		case ToInt(PlayerJob::Archer):
			player = new Archer(name, PlayerJob::Archer, 1, hp, mp, atk+15.0f, def);
			std::cout << "* 궁수로 전직하였습니다. (ATK + 15)" << std::endl;
			break;
		default:
			std::cout << "그런 직업은 없습니다." << std::endl;
			break;
		}
	}
	DrawScreen(DrawMenu::PlayerStat);
	SetGameState(GameState::StartGame);
	DrawScreen(DrawMenu::WaitMenu);

	// 기본 아이템 지급
	ItemType initialItems[] = { ItemType::HPPotion, ItemType::MPPotion, ItemType::Herb };

	for (ItemType type : initialItems)
	{
		Item* newItem = itemManager->CreateItem(type);
		if (newItem != nullptr)
		{
			if (newItem->GetItemCode() == ItemType::Potion)
			{
				newItem->SetCount(5);
			}
			player->GetInventory().AddItem(newItem);
		}
	}
}

void GameManager::MainMenu()
{
	int select;
	DrawScreen(DrawMenu::MainMenu);
	while (GetGameState() == GameState::StartGame)
	{
		Input.GetInput(select);
		system("cls");
		DrawScreen(DrawMenu::MainMenu);
		switch (select)
		{
		case 0: // 게임종료
			SetGameState(GameState::EndGame);
			break;
		case 1: // 전투
			SetGameState(GameState::Battle);
			break;
		case 2: // 인벤토리 확인
			DrawScreen(DrawMenu::Inventory);
			break;
		case 3: // 포션 제작소
			SetGameState(GameState::PotionShop);
			break;
		case 4: // 스탯 확인
			DrawScreen(DrawMenu::PlayerStat);
			break;
		default:
			break;
		}
	}
}

void GameManager::PotionShop()
{
	system("cls");
	int select;
	std::string name;
	DrawScreen(DrawMenu::PotionShopMenu);
	while (GetGameState() == GameState::PotionShop)
	{
		std::cout << "선택: ";
		Input.GetInput(select);
		system("cls");
		DrawScreen(DrawMenu::PotionShopMenu);
		switch (select)
		{
		case ToInt(PotionShopMenu::SeeAllRecipe):
			itemManager->ShowAllRecipes();
			break;
		case ToInt(PotionShopMenu::SearchPotionName):
			std::cout << "검색할 포션 이름: ";
			Input.GetInput(name);
			itemManager->SearchByName(name);
			break;
		case ToInt(PotionShopMenu::SearchPotionIngredient):
			std::cout << "검색할 재료: ";
			Input.GetInput(name);
			itemManager->SearchByIngredient(name);
			break;
		case 0:
			gameState = GameState::StartGame;
			system("cls");
			break;
		default:
			break;
		}
	}
}

void GameManager::Init()
{
	itemManager = new ItemManager();

	itemManager->Init();
}

void GameManager::Release()
{
	if (itemManager != nullptr)
	{
		itemManager->Release();
	}
}

void GameManager::OnMonsterDeath(Monster* monster)
{
	std::vector<DropResult> items = monster->GetDroppedTable();

	if (!items.empty()) // 드랍된 아이템이 없다
	{
		for (const auto& item : items)
		{
			Item* newItem = itemManager->CreateItem(item.type);

			if (newItem != nullptr)
			{
				newItem->SetCount(item.count);
				std::cout << "  -> " << newItem->GetItemName() << " " << item.count << "개" << " 획득!" << std::endl;

				player->GetInventory().AddItem(newItem);
			}
		}
	}

	if (monster->GetExp() != 0)
	{
		std::cout << "  -> 경험치 +" << monster->GetExp() << " 획득! (현재 경험치: "
			<< player->GetCurExp() + monster->GetExp() << "/" << player->GetMaxExp() << ")" << std::endl;
		std::cout << std::endl;
		player->AddExp(monster->GetExp());
	}
}
