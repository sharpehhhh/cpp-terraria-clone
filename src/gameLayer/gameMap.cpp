#include "gameMap.h"
#include <asserts.h>

void GameMap::create(int width, int height)
{
	*this = {}; //resets all the data
	mapData.resize(width * height);
	backgroundMapData.resize(width * height);

	this->width = width;
	this->height = height;

	for (auto& e : mapData) 
	{
		e = {}; // clear block data
	}

	for (auto& e : backgroundMapData)
	{
		e = {}; // clear background data
	}
}

Block& GameMap::getBlockUnSafe(int x, int y)
{
	permaAssertCommentDevelopement(mapData.size() == width * height, "Map data not initialized");

	permaAssertCommentDevelopement(x >= 0 &&
		y >= 0 && x < width && y < height, "getBlockUnSafe out of bounds error");

	return mapData[x + y * width];
}

Block* GameMap::getBlockSafe(int x, int y)
{
	permaAssertCommentDevelopement(mapData.size() == width * height, "Map data not initialized");
	
	if (x < 0 || y < 0 || x >= width || y >= height)
	{
		return nullptr;
	}

	return &mapData[x + y * width];
}

Block& GameMap::getBackgroundBlockUnSafe(int x, int y)
{
	permaAssertCommentDevelopement(backgroundMapData.size() == width * height, "Background map data not initialized");

	permaAssertCommentDevelopement(x >= 0 &&
		y >= 0 && x < width && y < height, "getBackgroundBlockUnSafe out of bounds error");

	return backgroundMapData[x + y * width];
}

Block* GameMap::getBackgroundBlockSafe(int x, int y)
{
	permaAssertCommentDevelopement(backgroundMapData.size() == width * height, "Background map data not initialized");

	if (x < 0 || y < 0 || x >= width || y >= height)
	{
		return nullptr;
	}

	return &backgroundMapData[x + y * width];
}


