#pragma once
#include "CommonUtilities/pch.h"
#include <vector>
#include "GameData.h"
#include <tge/drawers/SpriteDrawer.h>
#include <cmath>

class ObstacleHandler
{
public:
    ObstacleHandler(GameData::SpriteObject* aSpriteObjectTemplate);

    void ObstacleUpdate(Tga::Vector2f aResolution, float aTimeDelta, float aRand, float aScore);
    void BoundsUpdate(Tga::Vector2f aResolution, float aTimeDelta);

    void DrawObstacles(Tga::SpriteDrawer& aSpriteDrawer);
    void CreateObstacle(float aPosY);
    void CreateScreenBounds(Tga::Vector2f aSize, Tga::Vector2f aPos);
    std::vector < GameData::SpriteObject*> GetObstacles() { return myObstacles; }
    std::vector < GameData::SpriteObject*> GetBoundsObjects() { return myBoundsObjects; }
    void Reset();
private:

    float myTotalTime = 0.0f;

    struct Bounds
    {
        float n = 2.0f;
        const float nNegative = -CommonUtilities::Abs(n);
        const float nAbs = CommonUtilities::Abs(n);
      
        const Tga::Vector3f vectorN{ n, nNegative,  nAbs};

        float high = 0.9f;
        float low = 0.1f ;
        float GetDifference() const { return high - low; }
    } myBounds;
     
    
    const float myHorizontalRotation = 1.57f;
    //const float mySkillDiffMult = {1.0f / std::pow(10.0f, 3.0f)}; // haha math just use json lmao

    GameData::SpriteObject* myObstacleTemplate;

    std::vector<GameData::SpriteObject*> myObstacles;
    std::vector<GameData::SpriteObject*> myBoundsObjects;

    bool myShouldSpawnObstacles = false;
};
