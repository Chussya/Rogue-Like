#pragma once

#include "Component.h"
#include "Logger.h"

namespace CustomEngine
{
    enum class LifeState
    {
        Alive,
        Dead
    };

    class HealthArmorComponent : public Component
    {
      private:
        LifeState lifeState{LifeState::Alive};

        float maxHP{};
        float currentHP{};
        float armor{};
        float maxArmor{100};
        float hurtTimer{0.f};

      public:
        HealthArmorComponent(GameObject *ptrGameObject, float health, float armor);

        float getMaxHealth() const
        {
            return maxHP;
        }

        float getCurrentHealth() const
        {
            return currentHP;
        }

        float getArmor() const
        {
            return armor;
        }

        LifeState getLifeState() const
        {
            return lifeState;
        }

        bool isDead() const
        {
            return lifeState == LifeState::Dead;
        }

        bool isAttacked() const
        {
            return hurtTimer > 0.f;
        }

        void kill()
        {
            currentHP = 0.f;
            lifeState = LifeState::Dead;
        }

        void doDamage(float damage);
        void heal(float amount);
        void addArmor(float amount);

        void update(float deltaTime) override;
        void render() override
        {
        }
    };
} // namespace CustomEngine
