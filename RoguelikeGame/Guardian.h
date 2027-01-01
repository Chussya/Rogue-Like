#pragma once

#include "Enemy.h"

namespace RoguelikeGame
{
    class Guardian : public Enemy
    {
      public:
        static EnemySettings defaultSettings();
        Guardian(const CustomEngine::Vector2Df &position, std::shared_ptr<MazeNavigation> navigation,
                 const EnemySettings &settings = defaultSettings());
        EnemyType getType() const override
        {
            return EnemyType::Guardian;
        }
    };
} // namespace RoguelikeGame
