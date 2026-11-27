#pragma once
#include <random>
#include <cstdint>

float getRandomFloat(std::ranlux24_base& rng, float min, float max);

int getRandomInt(std::ranlux24_base& rng, int min, int max);

bool getRandomChance(std::ranlux24_base& rng, float chance);

inline std::uint32_t hashPosition(int x, int y)
{
	std::uint32_t h = (std::uint32_t)x * 374761393u + (std::uint32_t)y * 668265263u;
	h = (h ^ (h >> 13)) * 1274126177u;
	return h ^ (h >> 16);
}