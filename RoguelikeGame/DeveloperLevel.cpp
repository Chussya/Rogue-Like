#include "DeveloperLevel.h"
#include "Creeper.h"
#include "EnemySpawner.h"
#include "Guardian.h"
#include "MazeGenerator.h"

#include "ResourceSystem.h"
#include "RigidbodyComponent.h"
#include "SpriteColliderComponent.h"
#include "SpriteRendererComponent.h"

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
                    marker->getComponent<TransformComponent>()->setWorldPosition(position);

                    auto renderer = marker->addComponent<SpriteRendererComponent>();
                    renderer->setTexture(*ResourceSystem::getInstance()->getTextureShared("txtr_entrance"));
                    renderer->setPixelSize(128, 128);

                    // Gates mark the edge of the map and remain solid until level
                    // transitions are implemented.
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
        floors.clear();
        walls.clear();
        player.reset();
        music.reset();
        navigation.reset();
    }

    void DeveloperLevel::createSpawner()
    {
        EnemySpawner spawner;
        auto guardian = Guardian::defaultSettings();
        auto creeper = Creeper::defaultSettings();
        creeper.hitSound = "s_explosion";
        const SpawnSettings settings{{{EnemyType::Guardian, 3, guardian}, {EnemyType::Creeper, 2, creeper}}, 256.f};
        spawner.spawn(this, settings);
    }
} // namespace RoguelikeGame
