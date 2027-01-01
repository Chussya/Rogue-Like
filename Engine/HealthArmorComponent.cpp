#include "pch.h"

#include <cassert>
#include <cmath>
#include <stdexcept>

#include "HealthArmorComponent.h"

#include "GameObject.h"
#include "GameWorld.h"
#include "SpriteColliderComponent.h"
#include "SpriteRendererComponent.h"

namespace CustomEngine
{
    HealthArmorComponent::HealthArmorComponent(GameObject *gameObject, float health, float armor)
        : Component{gameObject}, maxHP{health}, currentHP{health}, armor{armor}
    {
        if (!std::isfinite(health) || health < 0.f)
            throw std::invalid_argument("Health must be a finite non-negative value.");
        if (!std::isfinite(armor) || armor < 0.f)
            throw std::invalid_argument("Armor must be a finite non-negative value.");

        assert(maxHP >= 0.f && armor >= 0.f);
        lifeState = currentHP == 0.f ? LifeState::Dead : LifeState::Alive;
    }

    void HealthArmorComponent::doDamage(float damage)
    {
        if (!std::isfinite(damage) || damage < 0.f)
            throw std::invalid_argument("Damage must be a finite non-negative value.");
        assert(damage >= 0.f);

        damage -= armor;
        if (damage < 0.f)
            damage = 0.f;

        currentHP -= damage;
        if (currentHP < 0.f)
            currentHP = 0.f;

        LOG_INFO("Hit:" + std::to_string(damage) + " damage,current health:" + std::to_string(currentHP));

        if (armor > 0.f)
        {
            armor -= 1.f;
            if (armor <= 0.f)
            {
                armor = 0.f;
                LOG_INFO("Armor was broken");
            }
        }

        hurtTimer = 0.40f;
        if (currentHP <= 0.f)
            lifeState = LifeState::Dead;
    }

    void HealthArmorComponent::heal(float amount)
    {
        if (!std::isfinite(amount) || amount < 0.f)
            throw std::invalid_argument("Healing amount must be a finite non-negative value.");
        assert(amount >= 0.f);

        currentHP += amount;
        if (currentHP > maxHP)
            currentHP = maxHP;
        LOG_INFO("Healed:" + std::to_string(amount) + "Health,current health:" + std::to_string(currentHP));
    }

    void HealthArmorComponent::addArmor(float amount)
    {
        if (!std::isfinite(amount) || amount < 0.f)
            throw std::invalid_argument("Armor amount must be a finite non-negative value.");
        assert(amount >= 0.f);

        armor += amount;
        if (armor > maxArmor)
            armor = maxArmor;
        LOG_INFO("Picked up armor:" + std::to_string(amount) + ", current armor:" + std::to_string(armor));
    }

    void HealthArmorComponent::update(float deltaTime)
    {
        hurtTimer = std::max(0.f, hurtTimer - deltaTime);
    }
} // namespace CustomEngine
