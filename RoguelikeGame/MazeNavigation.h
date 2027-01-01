#pragma once

#include "MazeGenerator.h"
#include <Vector2D.h>
#include <vector>

namespace RoguelikeGame
{
    class MazeNavigation
    {
      public:
        explicit MazeNavigation(const MazeGenerator &maze);
        CustomEngine::Vector2Df getWaypoint(CustomEngine::Vector2Df position, CustomEngine::Vector2Df target);
        bool isWalkable(CustomEngine::Vector2Df position) const { return indexAt(position) >= 0; }

      private:
        int width;
        int height;
        int targetIndex{-1};
        std::vector<bool> walkable;
        std::vector<int> distances;

        int indexAt(CustomEngine::Vector2Df position) const;
        void rebuild(int target);
    };
} // namespace RoguelikeGame
