#include "Monster.h"
#include "../../Manager/Helper.h"

float Monster::Attack(Object* object)
{
	return object->TakeDamage(this->GetAtk());
}

std::string Monster::GetTypeName() const
{
	return MonsterTypeToString(this->type);
}

// 드랍된 아이템들 목록
std::vector<DropResult> Monster::GetDroppedTable()
{
	std::vector<DropResult> result;
	for (const auto& item : dropTable)
	{
		if (Helper::RandomChance(item.chance))
		{
			int count = Helper::RandomRange(item.minCount, item.maxCount);

			result.push_back( { item.type, count} );
		}
	}
	return result;
}
