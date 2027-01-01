#pragma once

#include "Character.h"
#include <memory>
#include <optional>

namespace RoguelikeGame
{
    class MazeNavigation;
    enum class EnemyType
    {
        Guardian,
        Creeper
    };

    struct EnemySettings
    {
        std::string name;
        std::string texture;
        int size{64};
        float health{10.f};
        float damage{50.f};
        float speed{100.f};
        std::string hitSound;
        float soundVolume{50.f};
        float firstAttackDelay{0.5f};
        std::optional<float> attackInterval{1.f};
        bool dieAfterAttack{false};
        std::optional<float> explosionRadius{};
    };

    class Enemy : public Character
    {
      protected:
        Enemy(const CustomEngine::Vector2Df &position, std::shared_ptr<MazeNavigation> navigation,
              const EnemySettings &settings);

      public:
        virtual EnemyType getType() const = 0;
    };
} // namespace RoguelikeGame
