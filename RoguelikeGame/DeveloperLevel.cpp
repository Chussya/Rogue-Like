#include "DeveloperLevel.h"
#include "Creeper.h"
#include "EnemySpawner.h"
#include "Guardian.h"
#include "HealthArmorComponent.h"
#include "MazeGenerator.h"

#include "ResourceSystem.h"
#include "RigidbodyComponent.h"
#include "SpriteColliderComponent.h"
#include "SpriteRendererComponent.h"
#include <random>

using namespace CustomEngine;

namespace RoguelikeGame
{
    std::vector<std::unique_ptr<Floor>> &DeveloperLevel::getFloors()
    {
        return floors;
    }

    void DeveloperLevel::start()
    {
        constexpr int minGatePathLength = 20;
        MazeGenerator maze(15, 15, minGatePathLength);
        maze.generate();
        navigation = std::make_shared<MazeNavigation>(maze);

        for (int y = 0; y < maze.getHeight(); ++y)
        {
            for (int x = 0; x < maze.getWidth(); ++x)
            {
                const Vector2Df position{x * 128.f, y * 128.f};
                const auto tile = maze.getTile(x, y);

                if (tile == MazeGenerator::Tile::Wall)
                {
                    walls.push_back(std::make_unique<Wall>(position));
                    continue;
                }

                floors.push_back(std::make_unique<Floor>(position));

                if (tile == MazeGenerator::Tile::Entrance || tile == MazeGenerator::Tile::Exit)
                {
                    auto marker = GameWorld::getInstance()->createGameObject(
                        tile == MazeGenerator::Tile::Entrance ? "Entrance" : "Exit");

                    if (tile == MazeGenerator::Tile::Exit)
                        exitMarker = marker;

                    marker->getComponent<TransformComponent>()->setWorldPosition(position);

                    auto renderer = marker->addComponent<SpriteRendererComponent>();
                    renderer->setTexture(*ResourceSystem::getInstance()->getTextureShared("txtr_entrance"));
                    renderer->setPixelSize(128, 128);

                    // Keep the perimeter solid; touching the exit changes the level.
                    auto body = marker->addComponent<RigidbodyComponent>();
                    body->setKinematic(true);
                    marker->addComponent<SpriteColliderComponent>();
                }
            }
        }
        const auto start = maze.getPlayerStart();
        player = std::make_shared<Player>(Vector2Df{start.x * 128.f, start.y * 128.f});
        music = std::make_unique<CustomMusic>("m_dungeonAmb");
    }

    void DeveloperLevel::restart()
    {
        stop();
        start();
    }

    void DeveloperLevel::stop()
    {
        GameWorld::getInstance()->clear();
        exitMarker = nullptr;
        floors.clear();
        walls.clear();
        player.reset();
        music.reset();
        navigation.reset();
    }

    void DeveloperLevel::createSpawner()
    {
        static std::mt19937 random{std::random_device{}()};
        std::uniform_int_distribution<int> guardianCount(1, 5);
        std::uniform_int_distribution<int> creeperCount(1, 4);
        EnemySpawner spawner;
        auto guardian = Guardian::defaultSettings();
        auto creeper = Creeper::defaultSettings();
        creeper.hitSound = "s_explosion";
        const SpawnSettings settings{{{EnemyType::Guardian, static_cast<std::size_t>(guardianCount(random)), guardian},
                                      {EnemyType::Creeper, static_cast<std::size_t>(creeperCount(random)), creeper}},
                                     256.f};
        spawner.spawn(this, settings);
    }

    bool DeveloperLevel::hasReachedExit() const
    {
        if (!player || !exitMarker)
            return false;
        auto object = player->getGameObject();
        auto health = object->getComponent<HealthArmorComponent>();
        auto playerRenderer = object->getComponent<SpriteRendererComponent>();
        auto exitRenderer = exitMarker->getComponent<SpriteRendererComponent>();
        if (!health || health->isDead() || !playerRenderer || !exitRenderer)
            return false;

        // Physics separates solid colliders, so allow a small contact tolerance.
        auto bounds = playerRenderer->getWorldBounds();
        constexpr float tolerance = 2.f;
        bounds.left -= tolerance;
        bounds.top -= tolerance;
        bounds.width += 2.f * tolerance;
        bounds.height += 2.f * tolerance;
        return bounds.intersects(exitRenderer->getWorldBounds());
    }
} // namespace RoguelikeGame
