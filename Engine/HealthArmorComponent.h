#pragma once

#include "Component.h"
#include "Logger.h"

namespace CustomEngine
{
    class HealthArmorComponent : public Component
    {
    private:
        bool isDeadState{ false };

        float maxHP{};
        float currentHP{};
        float armor{};
        float maxArmor{ 100 };
        float hurtTimer{ 0.f };

    public:
        HealthArmorComponent(GameObject* ptrGameObject, float health, float armor);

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

        bool isDead() const
        {
            return isDeadState;
        }

        bool isAttacked() const
        {
            return hurtTimer > 0.f;
        }

        void doDamage(float damage);
        void heal(float amount);
        void addArmor(float amount);

        void update(float deltaTime) override;
        void render() override {}
    };
}