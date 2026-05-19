#include "Player.h"
#include "../../Item/Potion.h"

float Player::Attack(Object* object)
{
	std::cout << "공격!" << std::endl;

	return object->TakeDamage(this->GetAtk());
}

void Player::AddExp(int exp)
{
	curExp += exp;
	if (curExp >= maxExp)
	{
		std::cout << "... 레벨업 조건 충족" << std::endl;
		std::cout << "  -> 레벨 업! Lv." << lv << " -> Lv.";

		lv++;
		curExp -= maxExp;
		maxExp += 20;
		maxHealth += 10.0f;
		curHealth += 10.0f;
		maxMana += 5.0f;
		curMana += 5.0f;
		atk += 5.0f;

		std::cout << lv << std::endl;
		std::cout << "  Hp +10, Mp +5, 공격력 +5 증가!" << std::endl;
		
	}
}

std::string Player::GetJobName() const
{
	return JobToString(this->job);
}


bool Player::UseItem(int index)
{
	index--;

	if (index < 0 || index >= inventory.GetCapacity())
	{
		return false;
	}

	Item* item = inventory[index];

	if (item == nullptr)
	{
		return false;
	}
	else if (item->GetItemCode() == ItemType::Potion)
	{
		std::cout << "* " << item->GetItemName() << "사용!" << std::endl;
		
		item->Use(this);

		inventory.RemoveItem(index);

	}
	else
	{
		std::cout << "이 아이템은 사용할 수 없습니다." << std::endl;
	}
	return true;
	
}
