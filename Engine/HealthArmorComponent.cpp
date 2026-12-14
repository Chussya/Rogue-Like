#include "pch.h"

#include "HealthArmorComponent.h"

#include "GameObject.h"
#include "GameWorld.h"
#include "SpriteRendererComponent.h"
#include "SpriteColliderComponent.h"

namespace CustomEngine
{
    HealthArmorComponent::HealthArmorComponent(GameObject* gameObject, float health, float armor)
        : Component{ gameObject }, maxHP{ health }, currentHP{ health }, armor{ armor }
    {}

    void HealthArmorComponent::doDamage(float damage)
    {
        damage -= armor;

        if (damage < 0)
        {
            damage = 0;
        }

        currentHP -= damage;

        if (currentHP < 0)
        {
            currentHP = 0;
        }

        LOG_INFO("Hit:" + std::to_string(damage) + " damage,current health:" + std::to_string(currentHP));

        if (armor > 0)
        {
            armor -= 1;

            if (armor < 0)
            {
                armor = 0;
                LOG_INFO("Armor was broken");
            }
        }

        hurtTimer = 0.40f;

        if (currentHP <= 0)
        {
            isDeadState = true;
        }
    }

    void HealthArmorComponent::heal(float amount)
    {
        currentHP += amount;

        if (currentHP > maxHP)
        {
            currentHP = maxHP;
        }
        LOG_INFO("Healed:" + std::to_string(amount) + "Health,current health:" + std::to_string(currentHP));
    }

    void HealthArmorComponent::addArmor(float amount)
    {
        armor += amount;

        if (armor > maxArmor)
        {
            armor = maxArmor;
        }
        LOG_INFO("Picked up armor:" + std::to_string(amount) + ", current armor:" + std::to_string(armor));
    }

    void HealthArmorComponent::update(float deltaTime)
    {
        hurtTimer = std::max(0.f, hurtTimer - deltaTime);
    }
}