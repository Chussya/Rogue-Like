#include "Enemy.h"

#include "ResourceSystem.h"
#include "FollowComponent.h"
#include "MovementComponent.h"
#include "HealthArmorComponent.h"
#include "AttackComponent.h"
#include "SpriteColliderComponent.h"
#include "SpriteDirectionComponent.h"

namespace RoguelikeGame
{
	Enemy::Enemy(const CustomEngine::Vector2Df& position)
	{
		ptrGameObject = CustomEngine::GameWorld::getInstance()->createGameObject("Nito");
		auto transform = ptrGameObject->getComponent<CustomEngine::TransformComponent>();
		transform->setWorldPosition(position);

		auto renderer = ptrGameObject->addComponent<CustomEngine::SpriteRendererComponent>();
		renderer->setTexture(*CustomEngine::ResourceSystem::getInstance()->getTextureShared("txtr_enemy"));
		renderer->setPixelSize(128, 128);

		auto follower = ptrGameObject->addComponent<CustomEngine::FollowComponent>();
		follower->setHeroAsTarget();
		follower->setSpeed(100.f);

		auto rigidbody = ptrGameObject->addComponent<CustomEngine::RigidbodyComponent>();
		rigidbody->setKinematic(false);

		auto collider = ptrGameObject->addComponent<CustomEngine::SpriteColliderComponent>();

		auto healthComponent = ptrGameObject->addComponent<CustomEngine::HealthArmorComponent>(10.f, 0.f);

		auto attackComponent = ptrGameObject->addComponent<CustomEngine::AttackComponent>(50.f);
	}

	CustomEngine::GameObject* Enemy::getGameObject()
	{
		return ptrGameObject;
	}
}
