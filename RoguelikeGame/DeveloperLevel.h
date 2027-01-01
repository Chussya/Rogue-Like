#pragma once

#include <array>
#include <iostream>

#include "CustomMusic.h"
#include "Enemy.h"
#include "Floor.h"
#include "MazeNavigation.h"
#include "Player.h"
#include "Scene.h"
#include "Wall.h"

using namespace CustomEngine;

namespace RoguelikeGame
{
    class DeveloperLevel : public Scene
    {
      private:
        std::shared_ptr<CustomMusic> music;
        std::shared_ptr<Player> player;
        std::shared_ptr<MazeNavigation> navigation;
        GameObject *exitMarker{nullptr};
        std::vector<std::unique_ptr<Floor>> floors;
        std::vector<std::unique_ptr<Wall>> walls;

      public:
        // getters and setters

        std::vector<std::unique_ptr<Floor>> &getFloors();
        std::shared_ptr<MazeNavigation> getNavigation() const
        {
            return navigation;
        }

        // core methods

        void start() override;
        void restart() override;
        void stop() override;

        // additional methods

        void createSpawner();
        bool hasReachedExit() const;
    };
} // namespace RoguelikeGame
