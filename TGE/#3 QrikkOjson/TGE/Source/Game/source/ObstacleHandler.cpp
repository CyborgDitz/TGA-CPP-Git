#include "ObstacleHandler.h"
#include <tge/graphics/GraphicsEngine.h>
#include <nlohmann/json.hpp>
#include <fstream>

ObstacleHandler::ObstacleHandler(GameData::SpriteObject* aSpriteObjectTemplate) :
	myObstacleTemplate(aSpriteObjectTemplate)
{
}

void ObstacleHandler::ObstacleUpdate(Tga::Vector2f aResolution, float aTimeDelta, float aRand, float aScore)
{

	myTotalTime += aTimeDelta;
	if (myShouldSpawnObstacles == false)
	{
		return;
	}

	struct RandVals
	{
		float max;
		float min;
		float posY = min + (max - min);
		float objectY;
		bool isRandInRes;
	};

	RandVals rVals;
	{
		rVals.max = aResolution.y * myBounds.high - (myObstacleTemplate->spriteInstance.size.y / 2.0f);
		rVals.min = aResolution.y * myBounds.low + (myObstacleTemplate->spriteInstance.size.y / 2.0f);
		rVals.posY = rVals.min + ((rVals.max - rVals.min) * aRand);
		rVals.objectY = rVals.posY + (myObstacleTemplate->spriteInstance.size.y * ((rVals.posY > aResolution.y / 2.0f) ? -1.0f : 1.0f));
		rVals.isRandInRes = rVals.posY < aResolution.y / 3.0f || rVals.posY > aResolution.y * 2.0f / 3.0f;
	}

	if (myObstacles.empty())
	{
		CreateObstacle(rVals.posY);
		if (rVals.isRandInRes)
		{
			CreateObstacle(rVals.objectY);
		}
	}

	{
		size_t obstaclesSize = myObstacles.size();
		GameData::SpriteObject& lastObstacle = *myObstacles[obstaclesSize - 1];
		bool isObstaclesSpawning = lastObstacle.spriteInstance.position.x <= aResolution.x / 3;
		if (isObstaclesSpawning)
		{
			CreateObstacle(rVals.posY);
			if (rVals.isRandInRes)
			{
				CreateObstacle(rVals.objectY);
			}
		}

		float deltaMult = aResolution.y * aTimeDelta;
		float acc = {};
		const float accDiv = { 500.0f };
		for (size_t i = 0; i < obstaclesSize; i++)
		{
			acc = myObstacles[i]->speed + (aScore * myObstacles[i]->skillDiff) / accDiv;
			myObstacles[i]->spriteInstance.position += myObstacles[i]->direction * deltaMult * (acc);
			

			myObstacles[i]->spriteInstance.position += (myObstacles[i]->direction * myObstacles[i]->speed) * deltaMult;
			if (myObstacles[i]->GetBounds().right < 0)
			{
				myObstacles.erase(myObstacles.begin() + i);
				--obstaclesSize;
			}
		}
	}

}

void ObstacleHandler::BoundsUpdate(Tga::Vector2f aResolution, float aTimeDelta)
{

	const float floorObjectPos = aResolution.y * (myBounds.high + std::sin(myTotalTime) * (1 - myBounds.high));
	const float ceilingObjectPos = aResolution.y * (myBounds.low - (std::sin(myTotalTime)) * myBounds.low);

	if (myBoundsObjects.empty())
	{
		const float xValue = aResolution.x + myObstacleTemplate->spriteInstance.size.x / 2.0f;
		CreateScreenBounds(myObstacleTemplate->spriteInstance.size, { xValue, ceilingObjectPos });
		CreateScreenBounds(myObstacleTemplate->spriteInstance.size, { xValue,floorObjectPos });
	}
	//boundsUpdate
	{
		size_t boundsSize = myBoundsObjects.size();
		GameData::SpriteObject& lastBoundsObject = *myBoundsObjects[boundsSize - 1];
		bool isBoundsSpawning = lastBoundsObject.spriteInstance.position.x <= aResolution.x;

		//spawn 
		if (isBoundsSpawning == true)
		{
			const float xValue = lastBoundsObject.GetBounds().right + myObstacleTemplate->spriteInstance.size.x / 2.0f;

			CreateScreenBounds(myObstacleTemplate->spriteInstance.size, { xValue, ceilingObjectPos });
			CreateScreenBounds(myObstacleTemplate->spriteInstance.size, { xValue,floorObjectPos });
		}

		float deltaMult = aResolution.y * aTimeDelta;
		//move and delete
		for (size_t i = 0; i < boundsSize; i++)
		{
			myBoundsObjects[i]->spriteInstance.position += (myBoundsObjects[i]->direction * myBoundsObjects[i]->speed) * deltaMult;
			if (myBoundsObjects[i]->GetBounds().right < 0)
			{
				myBoundsObjects.erase(myBoundsObjects.begin() + i);
				--boundsSize;
			}
		}
	}
	if (myShouldSpawnObstacles == false && myBoundsObjects.front()->GetBounds().left <= 0)
	{
		myShouldSpawnObstacles = true;
	}

}

void ObstacleHandler::CreateObstacle(float aPosY)
{
	GameData::SpriteObject* newObject = new GameData::SpriteObject(*myObstacleTemplate);

	newObject->spriteInstance.position.y = aPosY;

	myObstacles.push_back(newObject);

}
void ObstacleHandler::CreateScreenBounds(Tga::Vector2f aSize, Tga::Vector2f aPos)
{
	GameData::SpriteObject* newObject = new GameData::SpriteObject(*myObstacleTemplate);

	newObject->spriteInstance.size = aSize;
	newObject->spriteInstance.position = aPos;

	myBoundsObjects.push_back(newObject);
	const float r = CommonUtilities::Clamp(std::sin(myTotalTime*2.0f)*2.0f, 0.0f,1.0f);
	const float g = std::cos(myTotalTime);
	const float b = -std::cos(myTotalTime);
	std::cout << r << ", " << g << ", " << b << ", " << std::endl;
	myBoundsObjects.back()->spriteInstance.color = Tga::Color(r, g, b, 1.0f);
}
void ObstacleHandler::Reset()
{
	myObstacles.clear();
	myBoundsObjects.clear();
	const int size = static_cast<int>(myObstacles.size());
	std::cout << "size of objstacles emptied to" << size << '\n';
	myShouldSpawnObstacles = false;
}

void ObstacleHandler::DrawObstacles(Tga::SpriteDrawer& aSpriteDrawer)
{
	const int obstacleSize = static_cast<int>(myObstacles.size());
	for (size_t i = obstacleSize; i > 0; i--)
	{
		aSpriteDrawer.Draw(myObstacles[i - 1]->spriteShared, myObstacles[i - 1]->spriteInstance);
	}
	const int boundsSize = static_cast<int>(myBoundsObjects.size());
	for (size_t i = boundsSize; i > 0; i--)
	{
		aSpriteDrawer.Draw(myBoundsObjects[i - 1]->spriteShared, myBoundsObjects[i - 1]->spriteInstance);
	}
}
