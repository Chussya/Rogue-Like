#pragma once

#include "CameraComponent.h"
#include "GameObject.h"
#include "GameWorld.h"
#include "InputComponent.h"
#include "RenderSystem.h"
#include "SpriteRendererComponent.h"

namespace RoguelikeGame
{
    class Player
    {
      private:
        CustomEngine::GameObject *ptrGameObject;

      public:
        Player(const CustomEngine::Vector2Df &position);
        CustomEngine::GameObject *getGameObject();
    };
} // namespace RoguelikeGame