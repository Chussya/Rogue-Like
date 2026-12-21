#include "Enemy.h"
#include "MazeNavigation.h"

#include "AttackComponent.h"
#include "FollowComponent.h"
#include "HealthArmorComponent.h"
#include "MovementComponent.h"
#include "ResourceSystem.h"
#include "SpriteColliderComponent.h"
#include "SpriteDirectionComponent.h"
#include <HealthDisplayComponent.h>
#include <MeleeAttackComponent.h>

namespace RoguelikeGame
{
    Enemy::Enemy(const CustomEngine::Vector2Df &position, std::shared_ptr<MazeNavigation> navigation)
    {
        ptrGameObject = CustomEngine::GameWorld::getInstance()->createGameObject("Nito");
        auto transform = ptrGameObject->getComponent<CustomEngine::TransformComponent>();
        transform->setWorldPosition(position);

        auto renderer = ptrGameObject->addComponent<CustomEngine::SpriteRendererComponent>();
        renderer->setTexture(*CustomEngine::ResourceSystem::getInstance()->getTextureShared("txtr_enemy"));
        renderer->setPixelSize(64, 64);

        auto follower = ptrGameObject->addComponent<CustomEngine::FollowComponent>();
        follower->setHeroAsTarget();
        if (navigation)
            follower->setWaypointProvider(
                [navigation](CustomEngine::Vector2Df position, CustomEngine::Vector2Df target) {
                    return navigation->getWaypoint(position, target);
                });
        follower->setSpeed(100.f);

        auto rigidbody = ptrGameObject->addComponent<CustomEngine::RigidbodyComponent>();
        rigidbody->setKinematic(false);

        auto collider = ptrGameObject->addComponent<CustomEngine::SpriteColliderComponent>();

        auto healthComponent = ptrGameObject->addComponent<CustomEngine::HealthArmorComponent>(10.f, 0.f);
        ptrGameObject->addComponent<CustomEngine::HealthDisplayComponent>(healthComponent, renderer);

        auto attackComponent = ptrGameObject->addComponent<CustomEngine::AttackComponent>(50.f);
        ptrGameObject->addComponent<CustomEngine::MeleeAttackComponent>(
            CustomEngine::MeleeAttackComponent::EMode::EnemyContact, attackComponent, "s_swordHit_2");
    }

    CustomEngine::GameObject *Enemy::getGameObject()
    {
        return ptrGameObject;
    }
} // namespace RoguelikeGame
