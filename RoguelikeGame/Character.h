#pragma once

#include <string>

#include "GameObject.h"
#include "Vector2D.h"

namespace RoguelikeGame
{
    class Character
    {
      protected:
        CustomEngine::GameObject *ptrGameObject;

        Character(const CustomEngine::Vector2Df &position, const std::string &name, const std::string &texture,
                  int size, float health);

      public:
        virtual ~Character() = default;

        CustomEngine::GameObject *getGameObject() const
        {
            return ptrGameObject;
        }
    };
} // namespace RoguelikeGame
