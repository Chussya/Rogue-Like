#include "EnemySpawner.h"

#include "Creeper.h"
#include "DeveloperLevel.h"
#include "FollowComponent.h"
#include "GameWorld.h"
#include "Guardian.h"

#include <algorithm>
#include <memory>
#include <vector>

namespace RoguelikeGame
{
    std::size_t EnemySpawner::spawn(DeveloperLevel *level, const SpawnSettings &settings)
    {
        if (level == nullptr || !level->getNavigation())
            return 0;

        auto world = CustomEngine::GameWorld::getInstance();
        auto player = world->getPlayer();

        if (player == nullptr)
            return 0;

        const auto playerPosition = player->getComponent<CustomEngine::TransformComponent>()->getWorldPosition();
        const float minDistance = std::max(0.f, settings.minDistanceFromPlayer);
        std::vector<CustomEngine::Vector2Df> positions;

        for (const auto &floor : level->getFloors())
        {
            const auto position =
                floor->getGameObject()->getComponent<CustomEngine::TransformComponent>()->getWorldPosition();

            if (!level->getNavigation()->isWalkable(position))
                continue;

            const auto delta = position - playerPosition;
            const float distanceSquared = delta.x * delta.x + delta.y * delta.y;

            if (distanceSquared < 64.f * 64.f || distanceSquared < minDistance * minDistance)
                continue;

            bool occupied = false;

            for (auto object : world->getGameObjects())
            {
                if (!object || !object->getComponent<CustomEngine::FollowComponent>())
                    continue;

                const auto offset =
                    object->getComponent<CustomEngine::TransformComponent>()->getWorldPosition() - position;

                if (offset.x * offset.x + offset.y * offset.y < 64.f * 64.f)
                {
                    occupied = true;
                    break;
                }
            }
            if (!occupied)
                positions.push_back(position);
        }
        std::shuffle(positions.begin(), positions.end(), random);

        std::size_t spawned = 0;

        for (const auto &group : settings.groups)
        {
            for (std::size_t i = 0; i < group.count && !positions.empty(); ++i)
            {
                std::unique_ptr<Enemy> enemy;

                switch (group.type)
                {
                case EnemyType::Guardian:
                    enemy = std::make_unique<Guardian>(positions.back(), level->getNavigation(),
                                                       group.settings.value_or(Guardian::defaultSettings()));
                    break;
                case EnemyType::Creeper:
                    enemy = std::make_unique<Creeper>(positions.back(), level->getNavigation(),
                                                      group.settings.value_or(Creeper::defaultSettings()));
                    break;
                }
                if (!enemy)
                    break;

                positions.pop_back();
                ++spawned;
            }
        }
        return spawned;
    }
} // namespace RoguelikeGame
