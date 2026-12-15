#pragma once
#include "GameWorld.h"
#include "CommonUtilities/pch.h"

#include <tge/graphics/GraphicsEngine.h>
#include <tge/drawers/SpriteDrawer.h>
#include <tge/texture/TextureManager.h>
#include <tge/drawers/DebugDrawer.h>
#include <tge/input/InputManager.h>
#include <tge/application.h>
#include <random>
#include <iostream>

#include <nlohmann/json.hpp>
#include <fstream>


#include "QrikkeyData.h"

using jsonf = nlohmann::json;

using namespace Tga;
using namespace CommonUtilities;

GameWorld::GameWorld() :

	myApplication(*Tga::Application::GetInstance()),
	myPlayerScoreText("Text/arial.ttf", Tga::FontSize_48), myFailScoreText("Text/arial.ttf", Tga::FontSize_48),
	myScreenText("Text/arial.ttf", Tga::FontSize_72),

	myObstacleHandler(ObstacleHandler(&myObstacleTemplate))

{

}

GameWorld::~GameWorld()
{

}

bool IsRectsCollide(Tga::Sprite2DInstanceData aSprite0, Tga::Sprite2DInstanceData aSprite1)
{
	if (aSprite0.position.x >= aSprite1.position.x - (aSprite0.size.x / 2))
	{
		return true;
	}
	else if (aSprite0.position.x <= 0 + (aSprite1.size.x / 2))
	{
		return true;
	}

	return false;
}

void GameWorld::Init()
{


	SetResolution();

	jsonf j;

	std::ifstream fileToReadFrom("../Source/Game/source/Qrikkojson.json", std::ifstream::in);
	fileToReadFrom >> j;
	j = j.at("Qrikko");
	std::cout << j << std::endl;

	size_t titleTextCount = j.at("TextData").at("Title").size();
	for (size_t i = 0; i < titleTextCount; i++)
	{
		jsonf titleTextData = j.at("TextData").at("Title")[i];
		const Tga::Vector2f position = Tga::Vector2f(titleTextData.at("x"), titleTextData.at("y")) * myResolution;

		myTitleTexts.push_back(Tga::Text("Text/arial.ttf", Tga::FontSize_24));
		myTitleTexts[i].SetText(titleTextData.at("Text"));
		myTitleTexts[i].SetPosition(position);
		float indexPercentValue = ((i + 1.0f) / titleTextCount);
		std::cout << indexPercentValue << std::endl;
		myTitleTexts[i].SetColor(Tga::Color(indexPercentValue, 0, indexPercentValue, 1));
	}

	size_t titleImageCount = j.at("Images").at("Title").size();
	for (size_t i = 0; i < titleImageCount; i++)
	{
		jsonf imageData = j.at("Images").at("Title")[i];
		std::string path(imageData.at("Path"));
		myTitleImages.push_back(GameData::Sprite(path.c_str(), Tga::Vector2f(100.0f, 100.0f)));
		myTitleImages[i].SetPosition(Tga::Vector2f(imageData.at("x"), imageData.at("y")) * myResolution);
	}


	{
		mySharedData.texture = GraphicsEngine::GetInstance()->GetTextureManager().GetTexture(
			(new std::string(j.at("Images").at("TgaLogo")))->c_str());
		myTGELogoInstance.pivot = { 0.5f, 0.5f };
		myTGELogoInstance.position = Tga::Vector2f{ 0.5f, 0.5f } * myResolution;
		myTGELogoInstance.size = Tga::Vector2f{ 0.33f, 0.33f } * myResolution.y;
		myTGELogoInstance.color = Tga::Color(1, 1, 1, 1);

		myScore.player = 0;
		myPlayerScoreText.SetText(std::to_string(0));
		myPlayerScoreText.SetPosition(Tga::Vector2f{ 0.9f, 0.9f } * myResolution);

		myFailScoreText.SetText(std::to_string(0));
		myFailScoreText.SetPosition(Tga::Vector2f{ 0.25f, 0.2f } * myResolution);
		myFailScoreText.SetText("You crashed the Qrikkopter!!");
		myFailScoreText.SetColor(Tga::Color(1.0f, 1.0f, 0.0f, 0.5f));

		myScreenText.SetText(j.at("TextData").at("GameName"));
		myScreenText.SetColor(Tga::Color(1.0f, 1.0f, 0.0f, 1.0f));
		myScreenText.SetPosition(Tga::Vector2f{ 0.35f, 0.75f } * myResolution);

		myStartText.SetText(j.at("TextData").at("Start"));
		myStartText.SetColor(Tga::Color(1.0f, 1.0f, 0.0f, 1.0f));
		myStartText.SetPosition(Tga::Vector2f{ 0.35f, 0.75f } * myResolution);
	}

	GameData::SpriteObject* spriteObjectsInitArray[] = { &myPlayerTemplate, &myObstacleTemplate };
	constexpr int SpriteObject = std::size(spriteObjectsInitArray);

	for (int i = 0; i < SpriteObject; i++)
	{
		spriteObjectsInitArray[i]->spriteShared.texture = GraphicsEngine::GetInstance()->GetTextureManager().GetTexture(
			spriteObjectsInitArray[i]->spriteAdress);
		spriteObjectsInitArray[i]->spriteInstance.position *= myResolution;
		spriteObjectsInitArray[i]->spriteInstance.size *= myResolution.y;
	}

	myPlayer = new GameData::SpriteObject(myPlayerTemplate);

}

void GameWorld::Update(float aTimeDelta, Tga::InputManager& aInputManager)
{
	if (aInputManager.IsKeyPressed('Q'))
	{
		myIsCheatsOn = true;
		
	}
	if (aInputManager.IsKeyPressed('S'))
	{
		myScore.player += 5000;

	}

	switch (myState)
	{
		case Florida::Title:
		{
			if (aInputManager.IsKeyPressed(VK_RETURN))
			{
				myState = Florida::Game;
			}
			//draw score in title for cheat confirm fast fix
			UpdateScore(0);
			break;
		}
		case Florida::Game:
		{
			if (aInputManager.IsKeyPressed('W') || aInputManager.IsKeyPressed(VK_SPACE))
			{
				myPlayerAcceleration = { 0, 0 };
				myPlayerVelocity = { 0, myPlayer->speed };
			}
			else
			{
				myPlayerVelocity -= {0, myPlayer->grav* aTimeDelta};
			}
			myPlayer->spriteInstance.position += myPlayerVelocity * myResolution.y * aTimeDelta;

			if (myIsCheatsOn)
			{
				myPlayer->spriteInstance.position.y = CommonUtilities::Clamp(myPlayer->spriteInstance.position.y, myPlayer->spriteInstance.size.y / 2.0f, myResolution.y - myPlayer->spriteInstance.size.y / 2.0f);
			}

			UpdateScore(aTimeDelta);

			{
				float cheatBonusValue = 1.0f;
				if (myIsCheatsOn == true)
				{
					cheatBonusValue += 0.0f;

				}
				myObstacleHandler.BoundsUpdate(myResolution, aTimeDelta * cheatBonusValue);

				myObstacleHandler.ObstacleUpdate(myResolution, aTimeDelta * cheatBonusValue, RandomNumber(0.0f, 1.0f), myScore.player);
			}
			if (HasPlayerCollided() == true && myIsCheatsOn == false)
			{
				LoseGame();
			}
			if (aInputManager.IsKeyHeld('W') || aInputManager.IsKeyHeld(VK_SPACE))
			{
				myPlayer->direction.y = 1;
			}
			else
			{
				myPlayer->direction.y = -1;
			}
			break;
		}
		case Florida::Qrikketed:
		{
			if (aInputManager.IsKeyPressed(VK_RETURN))
			{
				Restart();
			}
			break;
		}
	}
}

void GameWorld::Render()
{
	auto& graphicsEngine = *Tga::GraphicsEngine::GetInstance();

	// Game update
	{
		Tga::SpriteDrawer& spriteDrawer(graphicsEngine.GetSpriteDrawer());
		spriteDrawer.Draw(mySharedData, myTGELogoInstance);
		myObstacleHandler.DrawObstacles(spriteDrawer);

		spriteDrawer.Draw(myPlayer->spriteShared, myPlayer->spriteInstance);
		switch (myState)
		{
			case Florida::Title:
			{
				myStartText.Render();
				for (size_t i = 0; i < myTitleTexts.size(); i++)
				{
					myTitleTexts[i].Render();
				}
				for (size_t i = 0; i < myTitleImages.size(); i++)
				{
					myTitleImages[i].Draw(spriteDrawer);
				}
				break;
			}
			case Florida::Game:
			{
				myScreenText.Render();
				break;
			}
			case Florida::Qrikketed:
			{
				myFailScoreText.Render();
				break;
			}
		}
		myPlayerScoreText.Render();

	}

}

void GameWorld::LoseGame()
{
	myState = Florida::Qrikketed;

	std::cout << "You crashed the Qrikkopter!!" << '\n';
}

bool GameWorld::HasPlayerCollided()
{
	const GameData::Bounds playerBounds = myPlayer->GetBounds();

	const size_t sizeObstacles = myObstacleHandler.GetObstacles().size();
	for (size_t i = 0; i < sizeObstacles; i++)
	{
		GameData::SpriteObject& obstacle = *myObstacleHandler.GetObstacles()[i];

		obstacle.spriteInstance.position += (obstacle.direction * obstacle.speed);
		if (IsPointRectCollision(myPlayer->spriteInstance.position, obstacle) || playerBounds.up >= myResolution.y ||
			playerBounds.down <= 0)
		{
			return true;
		}
	}
	const size_t sizeBounds = myObstacleHandler.GetBoundsObjects().size();
	for (size_t i = 0; i < sizeBounds; i++)
	{
		GameData::SpriteObject& boundsObjects = *myObstacleHandler.GetBoundsObjects()[i];

		boundsObjects.spriteInstance.position += (boundsObjects.direction * boundsObjects.speed);
		if (IsPointRectCollision(myPlayer->spriteInstance.position, boundsObjects) || playerBounds.up >= myResolution.y
			|| playerBounds.down <= 0)
		{
			return true;
		}
	}

	return false;
}

void GameWorld::SetResolution()
{
	Tga::Vector2ui intResolution = myApplication.GetRenderSize();
	myResolution = { static_cast<float>(intResolution.x), static_cast<float>(intResolution.y) };
}

void GameWorld::UpdateScore(const float aDeltaTime)
{
	myScore.player += aDeltaTime * myScore.mult;
	myPlayerScoreText.SetText(std::to_string(static_cast<int>(myScore.player)));
	
}

void GameWorld::Restart()
{
	{
		delete myPlayer;
		myPlayer = new GameData::SpriteObject(myPlayerTemplate);
		myPlayerVelocity = { 0, 0 };
		myIsCheatsOn = false;
	}
	{
		myObstacleHandler.Reset();
	}
	//score
	{
		myScore.player = 0;

		myPlayerScoreText.SetText("0");
	}

	myState = Florida::Game;
}

bool IsPointRectCollision(const Tga::Vector2f aPoint, GameData::SpriteObject aSpriteObject)
{
	//Qrikketed
	{
		GameData::Bounds spriteBounds = aSpriteObject.GetBounds();
		return
			aPoint.x >= spriteBounds.left &&
			aPoint.x <= spriteBounds.right &&
			aPoint.y >= spriteBounds.down &&
			aPoint.y <= spriteBounds.up;
	}
}

float RandomNumber(const float aMin, const float aMax)
{
	static std::random_device rd;
	static std::mt19937 gen(rd());

	std::uniform_real_distribution<float> dis(aMin, aMax);

	const float randomNumb = dis(gen);
	return randomNumb;
}
