#include "pch.h"

#include "FollowComponent.h"
#include "GameWorld.h"
#include "HealthArmorComponent.h"
#include "Settings.h"
#include <algorithm>

namespace CustomEngine
{
    FollowComponent::FollowComponent(GameObject *gameObject) : Component(gameObject)
    {
        transform = gameObject->getComponent<TransformComponent>();
        spriteRender = gameObject->getComponent<SpriteRendererComponent>();

        if (transform == nullptr)
        {
            gameObject->removeComponent(this);
        }
    }

    void FollowComponent::setHeroAsTarget()
    {
        GameObject *ptrHero = GameWorld::getInstance()->getPlayer();

        if (ptrHero)
        {
            targetTransform = ptrHero->getComponent<TransformComponent>();
        }
    }

    void FollowComponent::setTarget(GameObject *target)
    {
        if (target)
        {
            targetTransform = target->getComponent<TransformComponent>();
        }
    }

    void FollowComponent::setSpeed(const float speed)
    {
        this->speed = speed;
    }

    float FollowComponent::getSpeed() const
    {
        return speed;
    }

    void FollowComponent::update(float deltaTime)
    {
        if (!enabled || transform == nullptr || targetTransform == nullptr)
        {
            return;
        }

        auto targetHealth = targetTransform->getGameObject()->getComponent<HealthArmorComponent>();
        if (targetHealth != nullptr && targetHealth->isDead())
        {
            return;
        }

        Vector2Df currentPos = transform->getWorldPosition();
        Vector2Df targetPos = targetTransform->getWorldPosition();
        Vector2Df directionPos = targetPos - currentPos;

        // Follower have to located on target's review for following
        if (std::abs(directionPos.x) <= SETTINGS.CAMERA_RESOLUTION.x &&
            std::abs(directionPos.y) <= SETTINGS.CAMERA_RESOLUTION.y)
        {
            if (waypointProvider)
                directionPos = waypointProvider(currentPos, targetPos) - currentPos;

            float length = directionPos.getLength();

            if (length > 0.001f)
            {
                Vector2Df normalized = Vector2Df(directionPos.x / length, directionPos.y / length);
                transform->moveBy(normalized * std::min(speed * deltaTime, length));

                if (spriteRender)
                {
                    spriteRender->flipX(directionPos.x < 0);
                }
            }
        }
    }

    void FollowComponent::render()
    {
    }
} // namespace CustomEngine
