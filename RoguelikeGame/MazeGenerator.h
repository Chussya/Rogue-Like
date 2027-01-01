#pragma once

#include <random>
#include <vector>

namespace RoguelikeGame
{
    struct MazePoint
    {
        int x;
        int y;
    };

    class MazeGenerator
    {
      public:
        enum class Tile
        {
            Wall,
            Floor,
            Entrance,
            Exit
        };

        // Minimum number of tile steps between the two gates.
        MazeGenerator(int width, int height, int minGatePathLength = 20);
        void generate();
        int getWidth() const
        {
            return width;
        }
        int getHeight() const
        {
            return height;
        }
        Tile getTile(int x, int y) const
        {
            return tiles[y * width + x];
        }
        MazePoint getPlayerStart() const
        {
            return playerStart;
        }

      private:
        int width;
        int height;
        int minGatePathLength;
        std::vector<Tile> tiles; // Tiles of world object's types
        MazePoint playerStart{};
        std::mt19937 random;     // random index of frontier
    };
} // namespace RoguelikeGame
