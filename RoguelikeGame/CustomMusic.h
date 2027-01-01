#pragma once

#include <AudioComponent.h>
#include <GameObject.h>
#include <GameWorld.h>
#include <ResourceSystem.h>

namespace RoguelikeGame
{
    class CustomMusic
    {
      private:
        CustomEngine::GameObject *ptrGameObject;

      public:
        CustomMusic(const std::string &musicName);
    };
} // namespace RoguelikeGame
