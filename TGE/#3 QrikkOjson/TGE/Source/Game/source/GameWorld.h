#pragma once
#include "GameData.h"
#include <tge/sprite/sprite.h>
#include <random>
#include <tge/text/text.h>
#include <vector>
#include <tge/application.h>
#include "ObstacleHandler.h"


namespace Tga
{
	class InputManager;
}

class GameWorld
{
public:
	GameWorld(); 
	~GameWorld();

	void Init();

	void Update(float aTimeDelta, Tga::InputManager& aInputManager);
	void Render();
	bool HasPlayerCollided();
	void UpdateScore(float aDeltaTime);
	void LoseGame();
	void Restart();

private:

	bool myIsCheatsOn = false;
	enum class Florida
	{
		Title,
		Game,
		Qrikketed
	};
	Florida myState = Florida::Title;
	
	Tga::Application& myApplication;
	Tga::Vector2f myResolution;
	void SetResolution();

	GameData::SpriteObject myPlayerTemplate = GameData::SpriteObject(GameData::SpriteObject::Type::Player);

	GameData::SpriteObject myObstacleTemplate = GameData::SpriteObject(GameData::SpriteObject::Type::Obstacle);

	GameData::SpriteObject* myPlayer;
	Tga::Vector2f myPlayerVelocity;
	Tga::Vector2f myPlayerAcceleration;
	
	GameData::SpriteObject* myObstacle;

	ObstacleHandler myObstacleHandler;

	Tga::Sprite2DInstanceData myTGELogoInstance = {};
	Tga::SpriteSharedData mySharedData = {};

	GameData::Score myScore;
	Tga::Text myPlayerScoreText;
	Tga::Text myFailScoreText;
	Tga::Text myScreenText;
	Tga::Text myStartText;

	std::vector<Tga::Text> myTitleTexts;
	std::vector<GameData::Sprite> myTitleImages; 
};

bool IsPointRectCollision(Tga::Vector2f aPoint, GameData::SpriteObject aSpriteObject);
float RandomNumber(const float aMin, const float aMax);

