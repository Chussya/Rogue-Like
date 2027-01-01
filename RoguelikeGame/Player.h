#pragma once

#include "Character.h"
#include "CameraComponent.h"
#include "GameObject.h"
#include "GameWorld.h"
#include "InputComponent.h"
#include "RenderSystem.h"
#include "SpriteRendererComponent.h"

namespace RoguelikeGame
{
    class Player : public Character
    {
      public:
        Player(const CustomEngine::Vector2Df &position);
    };
} // namespace RoguelikeGame
