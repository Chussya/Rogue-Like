#include "pch.h"

#include "GameWorld.h"
#include "AttackComponent.h"

namespace CustomEngine
{
	AttackComponent::AttackComponent(GameObject* gameObject, float attackPoints) : Component{ gameObject }, attackPoints{ attackPoints } {}

	void AttackComponent::update(float deltaTime)
	{

	}

	void AttackComponent::init(float newFramerate) {}
}
