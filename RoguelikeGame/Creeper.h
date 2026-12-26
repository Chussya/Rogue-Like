#pragma once

#include "Enemy.h"

namespace RoguelikeGame
{
    class Creeper : public Enemy
    {
      public:
        static EnemySettings defaultSettings();
        Creeper(const CustomEngine::Vector2Df &position, std::shared_ptr<MazeNavigation> navigation,
                const EnemySettings &settings = defaultSettings());

        EnemyType getType() const override
        {
            return EnemyType::Creeper;
        }
    };
} // namespace RoguelikeGame
