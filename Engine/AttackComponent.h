#pragma once

#include "Component.h"
#include "GameObject.h"
#include "HealthArmorComponent.h"

namespace CustomEngine
{
    class AttackComponent : public Component
    {
    private:
        float attackPoints{ 0.f };

    public:
        AttackComponent(GameObject* gameObject, float attackPower);

        float getAttackPoints() const
        {
            return attackPoints;
        }

        void setAttackPoints(float attackPoints)
        {
            this->attackPoints = attackPoints;
        }

        void init(float newFramerate);

        void attack(GameObject* target)
        {
            if (!target)
            {
                return;
            }

            auto targetHealthComponent = target->getComponent<HealthArmorComponent>();

            if (targetHealthComponent)
            {
                float damage = attackPoints;
                targetHealthComponent->doDamage(damage);
            }
        }

        void render() override {}
        void update(float deltaTime) override;
    };
}