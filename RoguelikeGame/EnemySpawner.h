#pragma once

#include <cstddef>
#include <optional>
#include <random>
#include <vector>

#include "Enemy.h"

namespace RoguelikeGame
{
    class DeveloperLevel;

    struct SpawnGroup
    {
        EnemyType type;
        std::size_t count;
        std::optional<EnemySettings> settings{};
    };

    struct SpawnSettings
    {
        std::vector<SpawnGroup> groups;
        float minDistanceFromPlayer{256.f};
    };

    class EnemySpawner
    {
      public:
        std::size_t spawn(DeveloperLevel *level, const SpawnSettings &settings);

      private:
        std::mt19937 random{std::random_device{}()};
    };
} // namespace RoguelikeGame
