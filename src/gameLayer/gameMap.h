#pragma once
#include <vector>
#include <blocks.h>

struct GameMap
{
	int width{ 0 };
	int height{ 0 };

	std::vector<Block> mapData{};
	std::vector<Block> backgroundMapData{};

	void create(int width, int height);

	Block& getBlockUnSafe(int x, int y);
	Block* getBlockSafe(int x, int y);

	Block& getBackgroundBlockUnSafe(int x, int y);
	Block* getBackgroundBlockSafe(int x, int y); 
};