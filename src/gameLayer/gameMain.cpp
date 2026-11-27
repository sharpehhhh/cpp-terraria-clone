#include <iostream>
#include <raylib.h>
#include <fstream>
#include <imgui.h>
#include <rlImGui.h>
#include "gameMain.h"
#include "gameMap.h"
#include "assetManager.h"
#include "helpers.h"
#include <raymath.h>
#include "randomStuff.h"

struct GameData
{
	GameMap gameMap{};
	Camera2D camera{};

	int selectedBlockType{ 0 };
	int randomBlockTexture{ 0 };
}gameData{};


namespace 
{
	std::ranlux24_base rng(std::random_device{}());
	AssetManager assetManager{};
}


bool initGame()
{
	assetManager.loadAll();

	gameData.gameMap.create(50, 50);

	/* fps test

	for (int y = 0; y < gameData.gameMap.height; y++)
	{
		for (int x = 0; x < gameData.gameMap.width; x++)
		{
			gameData.gameMap.getBlockUnSafe(x, y).type = Block::stone;
		}
	} 
	*/

	// shitty world gen
	for (int y = 0; y < gameData.gameMap.height; y++)
	{
		for (int x = 0; x < gameData.gameMap.width; x++)
		{
			float s = (std::sin(x) + 0.2f) / 2.0f;
			float s2 = (std::sin(x * 0.5f) + 1.0f) / 2.0f;

			if (gameData.gameMap.height - (gameData.gameMap.height * 0.3 * s) - gameData.gameMap.height * 0.5 * s2 < y)
			{
				gameData.gameMap.getBlockUnSafe(x, y).type = Block::dirt;
			}
			else if (gameData.gameMap.height - (gameData.gameMap.height * 0.5 * s) - gameData.gameMap.height * 0.5 * s2 < y)
			{
				gameData.gameMap.getBlockUnSafe(x, y).type = Block::grassBlock;
			}
			else
			{
				gameData.gameMap.getBlockUnSafe(x, y).type = Block::air;
			}
 		}
	}

	gameData.camera.target = { 0.0f, 0.0f };
	gameData.camera.offset = { 0.0f, 0.0f };
	gameData.camera.zoom = 50.0f; 

	return true;
}

bool updateGame()
{
	float deltaTime{ GetFrameTime() };

	if (deltaTime > 1.0f / 5)
	{
		deltaTime = 1 / 5.0f;
	}

	gameData.camera.offset = { GetScreenWidth() / 2.0f, GetScreenHeight() / 2.0f };

	ClearBackground({ 75, 75, 150, 255 });

#pragma region camera movement

	if (IsKeyDown(KEY_A)) gameData.camera.target.x -= 10.0f * deltaTime;
	if (IsKeyDown(KEY_D)) gameData.camera.target.x += 10.0f * deltaTime;
	if (IsKeyDown(KEY_W)) gameData.camera.target.y -= 10.0f * deltaTime;
	if (IsKeyDown(KEY_S)) gameData.camera.target.y += 10.0f * deltaTime;
#pragma endregion

	Vector2 worldPos = GetScreenToWorld2D(GetMousePosition(), gameData.camera);
	int blockX = (int)floor(worldPos.x);
	int blockY = (int)floor(worldPos.y);

#pragma region block selection
	ImGui::Begin("Block Selection");

	ImGui::InputInt("Block Type", &gameData.selectedBlockType);

	ImGui::End();
#pragma endregion

#pragma region camera zoom
	ImGui::Begin("Camera Zoom");

	ImGui::SliderFloat("Zoom", &gameData.camera.zoom, 1.0f, 100.0f);

	ImGui::End();
#pragma endregion

	if (IsMouseButtonDown(MOUSE_BUTTON_LEFT))
	{
		auto b = gameData.gameMap.getBlockSafe(blockX, blockY);
		auto bg = gameData.gameMap.getBackgroundBlockSafe(blockX, blockY);
		
		if (b)
		{
			*b = {};
		}

		if (bg)
		{
			*bg = {};
		}
	}
	else if (IsMouseButtonDown(MOUSE_BUTTON_RIGHT))
	{
		if (gameData.selectedBlockType >= Block::dirtWall)
		{
			if (auto bg = gameData.gameMap.getBackgroundBlockSafe(blockX, blockY))
			{
				bg->type = gameData.selectedBlockType;
				gameData.randomBlockTexture = getRandomInt(rng, 0, 3);
			}
		}
		else
		{
			if (auto b = gameData.gameMap.getBlockSafe(blockX, blockY))
			{
				b->type = gameData.selectedBlockType;
				gameData.randomBlockTexture = getRandomInt(rng, 0, 3);
				std::cout << gameData.randomBlockTexture;
			}
		}
	}

	BeginMode2D(gameData.camera);

	Vector2 topLeftView = GetScreenToWorld2D({ 0, 0 }, gameData.camera);
	Vector2 bottomRightView = GetScreenToWorld2D({ (float)GetScreenWidth(), (float)GetScreenHeight() }, gameData.camera);

	int startXView = (int)floorf(topLeftView.x - 1.0f);
	int endXView = (int)ceilf(bottomRightView.x + 1.0f);
	int startYView = (int)floorf(topLeftView.y - 1.0f);
	int endYView = (int)ceilf(bottomRightView.y + 1.0f);


	startXView = Clamp(startXView, 0, gameData.gameMap.width - 1);
	endXView = Clamp(endXView, 0, gameData.gameMap.width - 1);

	startYView = Clamp(startYView, 0, gameData.gameMap.height - 1);
	endYView = Clamp(endYView, 0, gameData.gameMap.height - 1);

	for (int y = startYView; y <= endYView; ++y)
	{
		for (int x = startXView; x <= endXView; ++x)
		{
			auto& block = gameData.gameMap.getBlockUnSafe(x, y);
			auto& backgroundBlock = gameData.gameMap.getBackgroundBlockUnSafe(x, y);
			
			if (backgroundBlock.type >= Block::dirtWall)
			{
				DrawTexturePro(assetManager.backgroundTextures, 
					getTextureAtlas(backgroundBlock.type, 0, 32, 32), // source
					{ (float)x, (float)y, 1, 1 },	// destination
					{0, 0},						// origin (coordinates)
					0.0f,						// rotation
					WHITE);						// tint
			}
#pragma region tree texture selection
			if (block.type == Block::woodLog)
			{
				int treeTextureX{ 0 };

				// this just needs to check EVERY thing around it and decides what to do
				// lowkey a tilemap would be better for this but idk how to do that rn
			
				// check for air 
				if (gameData.gameMap.getBlockSafe(x, y - 1) == nullptr || gameData.gameMap.getBlockSafe(x, y - 1)->type == Block::air ||
					gameData.gameMap.getBlockSafe(x, y + 1) == nullptr || gameData.gameMap.getBlockSafe(x, y + 1)->type == Block::air ||
					gameData.gameMap.getBlockSafe(x - 1, y) == nullptr || gameData.gameMap.getBlockSafe(x, y - 1)->type == Block::air ||
					gameData.gameMap.getBlockSafe(x + 1, y) == nullptr || gameData.gameMap.getBlockSafe(x, y - 1)->type == Block::air)
				{
					treeTextureX = 0;
				}

				if (gameData.gameMap.getBlockSafe(x, y + 1) == nullptr)
				{
					treeTextureX = 0;
				}
				else if (gameData.gameMap.getBlockSafe(x, y + 1)->type == Block::grassBlock || gameData.gameMap.getBlockSafe(x, y + 1)->type == Block::dirt)
				{
					treeTextureX = 7;

					if (gameData.gameMap.getBlockSafe(x, y - 1)->type == Block::woodLog)
					{
						treeTextureX = 4;
					} 
				}

				// if on log
				else if (gameData.gameMap.getBlockSafe(x, y + 1)->type == Block::woodLog)
				{
					treeTextureX = 0;
				}

				// leaves check
				if (gameData.gameMap.getBlockSafe(x - 1, y) == nullptr || gameData.gameMap.getBlockSafe(x + 1, y) == nullptr || gameData.gameMap.getBlockSafe(x, y - 1) == nullptr || gameData.gameMap.getBlockSafe(x, y + 1) == nullptr)
				{
					treeTextureX = 0;
				}
				else if (gameData.gameMap.getBlockSafe(x - 1, y)->type == Block::leaves && gameData.gameMap.getBlockSafe(x + 1, y)->type == Block::leaves && gameData.gameMap.getBlockSafe(x, y - 1)->type == Block::leaves)
				{
					treeTextureX = 5;
				}
				else if (gameData.gameMap.getBlockSafe(x - 1, y)->type == Block::leaves && gameData.gameMap.getBlockSafe(x + 1, y)->type == Block::leaves)
				{
					treeTextureX = 1;
				}
				else if (gameData.gameMap.getBlockSafe(x + 1, y)->type == Block::leaves)
				{
					treeTextureX = 2;
				}
				else if (gameData.gameMap.getBlockSafe(x - 1, y)->type == Block::leaves)
				{
					treeTextureX = 3;
				}

				DrawTexturePro(assetManager.treeTextures,
					getTextureAtlas(treeTextureX, 0, 32, 32), // source
					{ (float)x, (float)y, 1, 1 },	// destination						
					{ 0, 0 },						// origin (coordinates)            
					0.0f,						// rotation
					WHITE);						// tint
			}
#pragma endregion

			else if (block.type != Block::air)
			{
				switch (gameData.randomBlockTexture) {

					std::cout << gameData.randomBlockTexture;
				case 0:
					DrawTexturePro(assetManager.textures,
						getTextureAtlas(block.type, 0, 32, 32), // source
						{ (float)x, (float)y, 1, 1 },	// destination
						{ 0, 0 },						// origin (coordinates)
						0.0f,						// rotation
						WHITE);
					break;
				case 1:
					DrawTexturePro(assetManager.textures,
						getTextureAtlas(block.type, 1, 32, 32), // source
						{ (float)x, (float)y, 1, 1 },	// destination
						{ 0, 0 },						// origin (coordinates)
						0.0f,						// rotation
						WHITE);
					break;
				case 2:
					DrawTexturePro(assetManager.textures,
						getTextureAtlas(block.type, 2, 32, 32), // source
						{ (float)x, (float)y, 1, 1 },	// destination
						{ 0, 0 },						// origin (coordinates)
						0.0f,						// rotation
						WHITE);
					break;
				case 3:
					DrawTexturePro(assetManager.textures,
						getTextureAtlas(block.type, 3, 32, 32), // source
						{ (float)x, (float)y, 1, 1 },	// destination
						{ 0, 0 },						// origin (coordinates)
						0.0f,						// rotation
						WHITE);
					break;

				}					
			}
		}
	}

	DrawTexturePro(
		assetManager.frame,
		{ 0, 0, (float)assetManager.frame.width, (float)assetManager.frame.height },	// source
		{ (float)blockX, (float)blockY, 1, 1 },											// destination
		{ 0, 0 },																		// origin (coordinates)
		0.0f,																			// rotation
		WHITE																			// tint
	);

	EndMode2D();

	DrawFPS(10, 10);

	return true;
} 

void closeGame()
{
}
