#pragma once
#include <tge/math/vector2.h>
#include <tge/sprite/sprite.h>
#include <array>
#include <string>
#include <nlohmann/json.hpp>
#include <fstream>
#include <tge/graphics/GraphicsEngine.h>
#include <tge/texture/TextureManager.h>
#include <tge/drawers/SpriteDrawer.h>

namespace GameData
{
	class Sprite
	{
	public:
		Sprite(const char* aPath, const Tga::Vector2f aSize)
		{
			myShared.texture = Tga::GraphicsEngine::GetInstance()->GetTextureManager().GetTexture(aPath);
			myInstance.size = aSize;
		}
		void Draw(Tga::SpriteDrawer& aSpriteDrawer) const
		{
			aSpriteDrawer.Draw(myShared, myInstance);
		}
		void SetPosition(const Tga::Vector2f& aVector2)
		{
			myInstance.position = aVector2;
		}
	private:
		Tga::SpriteSharedData myShared;
		Tga::Sprite2DInstanceData myInstance;
	};

	struct Bounds
	{
		float left;
		float right;
		float down;
		float up;
	};
	struct Score
	{
		float mult = 67.69f;
		float player = { 0 };
		//	int bot = { 0 };
	};
	struct SpriteObject
	{
		enum class Type
		{
			Player,
			Obstacle
		};
		SpriteObject(const SpriteObject::Type aType)
		{
			using jsonf = nlohmann::json;
			std::ifstream fileToReadFrom("../Source/Game/source/Qrikkojson.json", std::ifstream::in);

			jsonf j;
			fileToReadFrom >> j;
			j = j.at("Qrikko");
			std::cout << j << std::endl;
	
			switch (aType)
			{
				default:
				{
					break;
				}
				case Type::Player:
				{
					// 2x1 scale
				
					spriteAdress = (new std::string(j.at("Images").at("Player")))->c_str();
					spriteInstance = {
							.position = {0.25f, 0.5f},
							.pivot = {0.5f,0.5f},
							.size = {0.2f, 0.1f},
							.color = {1.0f, 0.6f, 1.0f, 1.0f}
					};
					direction = { 0.0f,0.0f };
				//	speed = 0.3f;
					speed = j.at("Qrikkopter").at("FlyUp");
					grav = j.at("Qrikkopter").at("Grav");
					std::cout << "Setting grav to " << grav << std::endl;
					return;
				}
				case Type::Obstacle:
				{
					// 1x2 scale
					spriteAdress = (new std::string(j.at("Images").at("Obstacle")))->c_str();
					spriteInstance = {
						.position = {1.0f, 0.5f},
						.pivot = {0.5f,0.5f},
						.size = {j.at("Obstacles").at("Width"), j.at("Obstacles").at("Height")},
						.color = {1.0f, 0.0f, 1.0f, 1.0f}
					};
					direction = { -1.0f, 0.0f };
					speed = j.at("Obstacles").at("Qrikkocity");
					skillDiff = j.at("Obstacles").at("SkillDiff");
					return;
				}
			}
		}
		SpriteObject(const SpriteObject& aSpriteObject)
		{
			spriteAdress = aSpriteObject.spriteAdress;
			spriteInstance = aSpriteObject.spriteInstance;
			spriteShared = aSpriteObject.spriteShared;
			direction = aSpriteObject.direction;
			speed = aSpriteObject.speed;

 			skillDiff = aSpriteObject.skillDiff;
			grav = aSpriteObject.grav;
		};
		const char* spriteAdress;
		Tga::Sprite2DInstanceData spriteInstance =
		{
			.position = {0.5f,0.5f},
			.pivot = {0.5f,0.5f},
			.size = {0.3f, 0.1f},
			.color = {0.67f, 0.0f, 0.33f, 0.5f}
		};
		Tga::SpriteSharedData spriteShared = {};
		Tga::Vector2f direction = { 0.0f, 0.0f };
		float speed = { 1.0f };
		float grav = { 0.0f };
		float skillDiff = { 0.1f };
		Bounds GetBounds()
		{
			return Bounds
			{
				spriteInstance.position.x - spriteInstance.size.x / 2.0f,
				spriteInstance.position.x + spriteInstance.size.x / 2.0f,
				spriteInstance.position.y - spriteInstance.size.y / 2.0f,
				spriteInstance.position.y + spriteInstance.size.y / 2.0f
			};
		}
	};
	
}