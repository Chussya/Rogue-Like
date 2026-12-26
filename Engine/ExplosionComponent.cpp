#include "pch.h"

#include "ExplosionComponent.h"

#include "FollowComponent.h"
#include "GameWorld.h"
#include "HealthArmorComponent.h"
#include "RenderSystem.h"
#include "ResourceSystem.h"
#include "RigidbodyComponent.h"
#include "SpriteRendererComponent.h"

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace CustomEngine
{
    ExplosionComponent::ExplosionComponent(GameObject *gameObject, AttackComponent *attack, float delay, float radius,
                                           const std::string &soundName, float soundVolume)
        : Component(gameObject), attack(attack), delay(delay), radius(radius), soundVolume(soundVolume),
          soundName(soundName)
    {
        if (!std::isfinite(delay) || delay <= 0.f || !std::isfinite(radius) || radius <= 0.f)
            throw std::invalid_argument("Explosion delay and radius must be finite and positive.");
    }

    bool ExplosionComponent::touchesPlayer() const
    {
        auto player = GameWorld::getInstance()->getPlayer();
        if (!player)
            return false;
        auto health = player->getComponent<HealthArmorComponent>();
        auto ownSprite = ptrGameObject->getComponent<SpriteRendererComponent>();
        auto playerSprite = player->getComponent<SpriteRendererComponent>();
        if (!health || health->isDead() || !ownSprite || !playerSprite)
            return false;

        auto bounds = ownSprite->getWorldBounds();
        bounds.left -= 2.f;
        bounds.top -= 2.f;
        bounds.width += 4.f;
        bounds.height += 4.f;
        return bounds.intersects(playerSprite->getWorldBounds());
    }

    void ExplosionComponent::update(float deltaTime)
    {
        auto world = GameWorld::getInstance();
        auto health = ptrGameObject->getComponent<HealthArmorComponent>();
        if (state == State::Exploded)
            return;
        if (health && health->isDead())
        {
            world->destroyGameObject(ptrGameObject);
            return;
        }

        if (state == State::Waiting)
        {
            if (!touchesPlayer())
                return;
            center = ptrGameObject->getComponent<TransformComponent>()->getWorldPosition();
            state = State::Armed;
            auto body = ptrGameObject->getComponent<RigidbodyComponent>();
            if (body)
            {
                body->setKinematic(true);
                body->setLinearVelocity({0.f, 0.f});
                body->setAngleVelocity(0.f);
            }
            auto follower = ptrGameObject->getComponent<FollowComponent>();
            if (follower)
                follower->setEnabled(false);
            return;
        }

        elapsed = std::min(delay, elapsed + std::max(0.f, deltaTime));
        if (elapsed >= delay)
            explode();
    }

    void ExplosionComponent::explode()
    {
        state = State::Exploded;
        auto world = GameWorld::getInstance();
        auto player = world->getPlayer();
        if (player && attack)
        {
            auto health = player->getComponent<HealthArmorComponent>();
            auto sprite = player->getComponent<SpriteRendererComponent>();
            if (health && !health->isDead() && sprite)
            {
                const auto bounds = sprite->getWorldBounds();
                const float x = std::clamp(center.x, bounds.left, bounds.left + bounds.width);
                const float y = std::clamp(center.y, bounds.top, bounds.top + bounds.height);
                const float dx = center.x - x;
                const float dy = center.y - y;
                if (dx * dx + dy * dy <= radius * radius)
                    attack->attack(player);
            }
        }
        if (!soundName.empty())
        {
            const auto buffer = ResourceSystem::getInstance()->getSound(soundName);
            if (buffer)
                world->playOneShot(*buffer, soundVolume);
        }
        auto health = ptrGameObject->getComponent<HealthArmorComponent>();
        if (health)
            health->kill();
        world->destroyGameObject(ptrGameObject);
    }

    void ExplosionComponent::render()
    {
        if (state != State::Armed)
            return;
        auto drawRing = [&](float ringRadius, sf::Color color, float thickness) {
            if (ringRadius <= 0.f)
                return;
            sf::CircleShape ring(ringRadius, 96);
            ring.setOrigin(ringRadius, ringRadius);
            ring.setPosition(center.x, center.y);
            ring.setFillColor(sf::Color::Transparent);
            ring.setOutlineColor(color);
            ring.setOutlineThickness(-thickness);
            RenderSystem::getInstance()->render(ring);
        };
        const float progress = std::clamp(elapsed / delay, 0.f, 1.f);
        drawRing(radius, sf::Color(255, 75, 35, 115), 2.f);
        drawRing(radius * progress, sf::Color(255, 90, 30, static_cast<sf::Uint8>(120 + 135 * progress)), 4.f);
    }
} // namespace CustomEngine
