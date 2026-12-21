#pragma once

#include <memory>

#include "CameraComponent.h"
#include "GameObject.h"
#include "GameWorld.h"
#include "InputComponent.h"
#include "RenderSystem.h"
#include "SpriteRendererComponent.h"
#include "Vector2D.h"

namespace RoguelikeGame
{
    class MazeNavigation;
    class Enemy
    {
      private:
        CustomEngine::GameObject *ptrGameObject;

      public:
        Enemy(const CustomEngine::Vector2Df &position, std::shared_ptr<MazeNavigation> navigation);

        CustomEngine::GameObject *getGameObject();
    };
} // namespace RoguelikeGame
