#pragma once

#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>
#include <string>

#include "AttackComponent.h"
#include "Component.h"
#include "Vector2D.h"

namespace CustomEngine
{
    class MeleeAttackComponent : public Component
    {
      public:
        enum class EMode
        {
            PlayerInput,
            EnemyContact
        };

      private:
        EMode mode;
        AttackComponent *attack;
        sf::Sound hitSound;
        bool hasHitSound{false};
        Vector2Df facing{1.f, 0.f};
        float attackTimer{0.5f};
        const float enemyAttackInterval{1.f};

        bool overlapsPlayer() const;
        void attackInFront();
        void playHitSound();

      public:
        MeleeAttackComponent(GameObject *gameObject, EMode mode, AttackComponent *attackComponent,
                             const std::string &hitSoundName = "", float hitSoundVolume = 50.f);
        void update(float deltaTime) override;
        void render() override
        {
        }
    };
} // namespace CustomEngine
