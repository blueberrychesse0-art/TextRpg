#pragma once
#include <random>

class Helper
{
public:
	
	// min ~ max 사이의 랜덤한 실수 반환, min포함 max미포함
	static float RandomRange(float min, float max)
	{
		static std::random_device rd;
		static std::mt19937 gen(rd());
		std::uniform_real_distribution<float> dist(min, max);
		return dist(gen);
	}

	// min ~ max 사이의 랜덤한 정수 반환, min포함 max포함
	static int RandomRange(int min, int max)
	{
		static std::random_device rd;
		static std::mt19937 gen(rd());
		std::uniform_int_distribution<int> dist(min, max);
		return dist(gen);
	}

	// chance는 0.0f ~ 1.0f (0% ~ 100%)
	// chance확률에 성공하면 true반환;
	static bool RandomChance(float chance)
	{
		if (chance >= 1.0f) return true;
		if (chance <= 0.0f) return false;
		return RandomRange(0.0f, 1.0f) < chance;
	}
};

