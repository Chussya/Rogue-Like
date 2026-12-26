#pragma once

#include "AttackComponent.h"
#include "Component.h"
#include "Vector2D.h"

#include <SFML/Graphics.hpp>
#include <string>

namespace CustomEngine
{
    class ExplosionComponent : public Component
    {
      private:
        enum class State
        {
            Waiting,
            Armed,
            Exploded
        };
        State state{State::Waiting};
        AttackComponent *attack;
        float delay;
        float radius;
        float elapsed{0.f};
        float soundVolume;
        std::string soundName;
        Vector2Df center;

        bool touchesPlayer() const;
        void explode();

      public:
        ExplosionComponent(GameObject *gameObject, AttackComponent *attack, float delay, float radius,
                           const std::string &soundName = "", float soundVolume = 50.f);
        void update(float deltaTime) override;
        void render() override;
    };
} // namespace CustomEngine
