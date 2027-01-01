#include "MazeNavigation.h"

#include <algorithm>
#include <cmath>
#include <queue>

namespace RoguelikeGame
{
    namespace
    {
        constexpr float tileSize = 128.f;
        const MazePoint directions[] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
    } // namespace

    MazeNavigation::MazeNavigation(const MazeGenerator &maze)
        : width(maze.getWidth()), height(maze.getHeight()), walkable(width * height), distances(width * height, -1)
    {
        for (int y = 0; y < height; ++y)
            for (int x = 0; x < width; ++x)
                walkable[y * width + x] = maze.getTile(x, y) == MazeGenerator::Tile::Floor;
    }

    int MazeNavigation::indexAt(CustomEngine::Vector2Df position) const
    {
        const int x = static_cast<int>(std::floor(position.x / tileSize + 0.5f));
        const int y = static_cast<int>(std::floor(position.y / tileSize + 0.5f));

        if (x < 0 || x >= width || y < 0 || y >= height)
            return -1;

        const int index = y * width + x;

        return walkable[index] ? index : -1;
    }

    void MazeNavigation::rebuild(int target)
    {
        targetIndex = target;
        std::fill(distances.begin(), distances.end(), -1);

        if (target < 0)
            return;

        std::queue<int> pending;

        distances[target] = 0;
        pending.push(target);

        while (!pending.empty())
        {
            const int current = pending.front();
            pending.pop();

            for (auto direction : directions)
            {
                const int x = current % width + direction.x;
                const int y = current / width + direction.y;

                if (x < 0 || x >= width || y < 0 || y >= height)
                    continue;

                const int next = y * width + x;

                if (!walkable[next] || distances[next] >= 0)
                    continue;

                distances[next] = distances[current] + 1;
                pending.push(next);
            }
        }
    }

    CustomEngine::Vector2Df MazeNavigation::getWaypoint(CustomEngine::Vector2Df position,
                                                        CustomEngine::Vector2Df target)
    {
        const int targetCell = indexAt(target);

        if (targetCell != targetIndex)
            rebuild(targetCell);

        const int current = indexAt(position);

        if (current < 0 || targetCell < 0 || distances[current] < 0)
            return position;
        if (current == targetCell)
            return target;

        const CustomEngine::Vector2Df center{(current % width) * tileSize, (current / width) * tileSize};
        for (auto direction : directions)
        {
            const int x = current % width + direction.x;
            const int y = current / width + direction.y;

            if (x < 0 || x >= width || y < 0 || y >= height)
                continue;

            const int next = y * width + x;

            if (distances[next] != distances[current] - 1)
                continue;

            // Align with the corridor before turning into it.
            if ((direction.x != 0 && std::abs(position.y - center.y) > 1.f) ||
                (direction.y != 0 && std::abs(position.x - center.x) > 1.f))
                return center;

            return {x * tileSize, y * tileSize};
        }
        return position;
    }
} // namespace RoguelikeGame
