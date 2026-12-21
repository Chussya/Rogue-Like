#include "pch.h"

#include <cassert>
#include <cmath>
#include <stdexcept>

#include "AttackComponent.h"
#include "GameWorld.h"

namespace CustomEngine
{
    AttackComponent::AttackComponent(GameObject *gameObject, float attackPoints)
        : Component{gameObject}, attackPoints{attackPoints}
    {
        if (!std::isfinite(attackPoints) || attackPoints < 0.f)
            throw std::invalid_argument("Attack points must be a finite non-negative value.");
        assert(this->attackPoints >= 0.f);
    }

    void AttackComponent::setAttackPoints(float attackPoints)
    {
        if (!std::isfinite(attackPoints) || attackPoints < 0.f)
            throw std::invalid_argument("Attack points must be a finite non-negative value.");
        this->attackPoints = attackPoints;
        assert(this->attackPoints >= 0.f);
    }

    void AttackComponent::init(float newFramerate)
    {
    }
} // namespace CustomEngine
