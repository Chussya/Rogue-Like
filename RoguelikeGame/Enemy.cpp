#include "Enemy.h"
#include "MazeNavigation.h"

#include "AttackComponent.h"
#include "ExplosionComponent.h"
#include "FollowComponent.h"
#include "HealthArmorComponent.h"
#include "MovementComponent.h"
#include "ResourceSystem.h"
#include "RigidbodyComponent.h"
#include "SpriteColliderComponent.h"
#include "SpriteDirectionComponent.h"
#include <HealthDisplayComponent.h>
#include <MeleeAttackComponent.h>

namespace RoguelikeGame
{
    Enemy::Enemy(const CustomEngine::Vector2Df &position, std::shared_ptr<MazeNavigation> navigation,
                 const EnemySettings &settings)
        : Character(position, settings.name, settings.texture, settings.size, settings.health)
    {
        auto follower = ptrGameObject->addComponent<CustomEngine::FollowComponent>();
        follower->setHeroAsTarget();
        if (navigation)
            follower->setWaypointProvider(
                [navigation](CustomEngine::Vector2Df position, CustomEngine::Vector2Df target) {
                    return navigation->getWaypoint(position, target);
                });
        follower->setSpeed(settings.speed);

        auto rigidbody = ptrGameObject->addComponent<CustomEngine::RigidbodyComponent>();
        rigidbody->setKinematic(false);

        auto collider = ptrGameObject->addComponent<CustomEngine::SpriteColliderComponent>();

        auto attackComponent = ptrGameObject->addComponent<CustomEngine::AttackComponent>(settings.damage);
        if (settings.explosionRadius)
            ptrGameObject->addComponent<CustomEngine::ExplosionComponent>(attackComponent, settings.firstAttackDelay,
                                                                          *settings.explosionRadius, settings.hitSound,
                                                                          settings.soundVolume);
        else
            ptrGameObject->addComponent<CustomEngine::MeleeAttackComponent>(
                CustomEngine::MeleeAttackComponent::EMode::EnemyContact, attackComponent, settings.hitSound,
                settings.soundVolume, settings.firstAttackDelay, settings.attackInterval, settings.dieAfterAttack);
    }

} // namespace RoguelikeGame
