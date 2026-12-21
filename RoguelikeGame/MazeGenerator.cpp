#include "MazeGenerator.h"

#include <algorithm>
#include <queue>
#include <stdexcept>

namespace RoguelikeGame
{
    MazeGenerator::MazeGenerator(int width, int height, int minGatePathLength)
        : width(width), height(height), minGatePathLength(minGatePathLength), random(std::random_device{}())
    {
        if (width < 5 || height < 5 || width % 2 == 0 || height % 2 == 0)
            throw std::invalid_argument("Maze dimensions must be odd and at least 5.");
        if (minGatePathLength < 0)
            throw std::invalid_argument("Minimum gate path length must be non-negative.");
        tiles.resize(width * height, Tile::Wall);
    }

    void MazeGenerator::generate()
    {
        std::fill(tiles.begin(), tiles.end(), Tile::Wall);

        const int columns = (width - 1) / 2;
        const int rows = (height - 1) / 2;
        std::vector<bool> visited(columns * rows, false);
        struct Edge
        {
            MazePoint from;
            MazePoint to;
        };
        std::vector<Edge> frontier;
        const MazePoint directions[] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};

        auto visit = [&](MazePoint cell) {
            visited[cell.y * columns + cell.x] = true;
            tiles[(2 * cell.y + 1) * width + 2 * cell.x + 1] = Tile::Floor;

            for (auto direction : directions)
            {
                MazePoint next{cell.x + direction.x, cell.y + direction.y};

                if (next.x >= 0 && next.x < columns && next.y >= 0 && next.y < rows &&
                    !visited[next.y * columns + next.x])
                    frontier.push_back({cell, next});
            }
        };
        visit({0, 0});
        while (!frontier.empty())
        {
            std::uniform_int_distribution<std::size_t> pick(0, frontier.size() - 1);
            const auto index = pick(random);
            const Edge edge = frontier[index];

            frontier[index] = frontier.back();
            frontier.pop_back();

            if (visited[edge.to.y * columns + edge.to.x])
                continue;

            tiles[(edge.from.y + edge.to.y + 1) * width + edge.from.x + edge.to.x + 1] = Tile::Floor;
            visit(edge.to);
        }

        struct Gate
        {
            MazePoint border;
            MazePoint inside;
        };
        std::vector<Gate> gates;
        for (int x = 1; x < width - 1; x += 2)
        {
            gates.push_back({{x, 0}, {x, 1}});
            gates.push_back({{x, height - 1}, {x, height - 2}});
        }
        for (int y = 1; y < height - 1; y += 2)
        {
            gates.push_back({{0, y}, {1, y}});
            gates.push_back({{width - 1, y}, {width - 2, y}});
        }
        std::shuffle(gates.begin(), gates.end(), random);

        struct GatePair
        {
            std::size_t first;
            std::size_t second;
        };
        std::vector<GatePair> candidates;
        std::vector<GatePair> farthestPairs;
        int farthest = -1;

        for (std::size_t i = 0; i < gates.size(); ++i)
        {
            std::vector<int> distance(width * height, -1);
            std::queue<MazePoint> pending;
            const auto start = gates[i].inside;
            distance[start.y * width + start.x] = 0;
            pending.push(start);

            while (!pending.empty())
            {
                const auto current = pending.front();
                pending.pop();

                for (auto direction : directions)
                {
                    MazePoint next{current.x + direction.x, current.y + direction.y};

                    if (next.x < 0 || next.x >= width || next.y < 0 || next.y >= height)
                        continue;

                    const int index = next.y * width + next.x;

                    if (tiles[index] != Tile::Floor || distance[index] >= 0)
                        continue;

                    distance[index] = distance[current.y * width + current.x] + 1;
                    pending.push(next);
                }
            }
            for (std::size_t j = i + 1; j < gates.size(); ++j)
            {
                const auto end = gates[j].inside;
                const int insideDistance = distance[end.y * width + end.x];

                if (insideDistance <= 0)
                    continue;

                const int gateDistance = insideDistance + 2;

                if (gateDistance >= minGatePathLength)
                    candidates.push_back({i, j});
                if (gateDistance > farthest)
                {
                    farthest = gateDistance;
                    farthestPairs.clear();
                }
                if (gateDistance == farthest)
                    farthestPairs.push_back({i, j});
            }
        }
        const auto &pairs = candidates.empty() ? farthestPairs : candidates;

        std::uniform_int_distribution<std::size_t> pickPair(0, pairs.size() - 1);

        const auto pair = pairs[pickPair(random)];
        const Gate entrance = gates[pair.first];
        const Gate exit = gates[pair.second];

        tiles[entrance.border.y * width + entrance.border.x] = Tile::Entrance;
        tiles[exit.border.y * width + exit.border.x] = Tile::Exit;
        playerStart = entrance.inside;
    }
} // namespace RoguelikeGame
