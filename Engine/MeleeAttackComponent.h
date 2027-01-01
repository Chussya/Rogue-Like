#pragma once

#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>
#include <optional>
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
        float firstAttackDelay;
        std::optional<float> enemyAttackInterval;
        bool attackedDuringContact{false};
        float contactTimer;
        float cooldownTimer{0.f};
        bool dieAfterAttack;

        bool overlapsPlayer() const;
        void attackInFront();
        void playHitSound();

      public:
        MeleeAttackComponent(GameObject *gameObject, EMode mode, AttackComponent *attackComponent,
                             const std::string &hitSoundName = "", float hitSoundVolume = 50.f,
                             float firstAttackDelay = 0.5f, std::optional<float> attackInterval = 1.f,
                             bool dieAfterAttack = false);
        void update(float deltaTime) override;
        void render() override
        {
        }
    };
} // namespace CustomEngine
