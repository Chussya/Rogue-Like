#include "pch.h"

#include <algorithm>
#include <cmath>
#include <stdexcept>

#include "MeleeAttackComponent.h"

#include "GameWorld.h"
#include "HealthArmorComponent.h"
#include "InputComponent.h"
#include "ResourceSystem.h"
#include "SpriteRendererComponent.h"

namespace CustomEngine
{
    MeleeAttackComponent::MeleeAttackComponent(GameObject *gameObject, EMode mode, AttackComponent *attackComponent,
                                               const std::string &hitSoundName, float hitSoundVolume,
                                               float firstAttackDelay, std::optional<float> attackInterval,
                                               bool dieAfterAttack)
        : Component(gameObject), mode(mode), attack(attackComponent), firstAttackDelay(firstAttackDelay),
          enemyAttackInterval(attackInterval), contactTimer(firstAttackDelay), dieAfterAttack(dieAfterAttack)
    {
        if (!std::isfinite(firstAttackDelay) || firstAttackDelay < 0.f ||
            (attackInterval && (!std::isfinite(*attackInterval) || *attackInterval < 0.f)))
            throw std::invalid_argument("Attack delays must be finite non-negative values.");
        if (!hitSoundName.empty())
        {
            const auto *soundBuffer = ResourceSystem::getInstance()->getSound(hitSoundName);
            if (soundBuffer != nullptr)
            {
                hitSound.setBuffer(*soundBuffer);
                hitSound.setVolume(hitSoundVolume);
                hasHitSound = true;
            }
        }
    }

    void MeleeAttackComponent::playHitSound()
    {
        if (!hasHitSound)
            return;
        hitSound.stop();
        hitSound.play();
    }

    void MeleeAttackComponent::update(float deltaTime)
    {
        if (mode == EMode::PlayerInput)
        {
            auto ownHealth = ptrGameObject->getComponent<HealthArmorComponent>();
            if (ownHealth != nullptr && ownHealth->isDead())
                return;

            auto input = ptrGameObject->getComponent<InputComponent>();
            if (input == nullptr || attack == nullptr)
                return;

            const float x = input->getHorizontalAxis();
            const float y = input->getVerticalAxis();
            if (x != 0.f || y != 0.f)
            {
                if (std::abs(x) >= std::abs(y))
                    facing = {x > 0.f ? 1.f : -1.f, 0.f};
                else
                    facing = {0.f, y > 0.f ? 1.f : -1.f};
            }

            if (input->isAttackPressed())
                attackInFront();
            return;
        }

        auto ownHealth = ptrGameObject->getComponent<HealthArmorComponent>();
        if (ownHealth != nullptr && ownHealth->isDead())
        {
            GameWorld::getInstance()->destroyGameObject(ptrGameObject);
            return;
        }

        cooldownTimer = std::max(0.f, cooldownTimer - deltaTime);
        if (!overlapsPlayer())
        {
            contactTimer = firstAttackDelay;
            attackedDuringContact = false;
            return;
        }

        contactTimer = std::max(0.f, contactTimer - deltaTime);
        if (contactTimer > 0.f || cooldownTimer > 0.f || (!enemyAttackInterval && attackedDuringContact))
            return;

        auto world = GameWorld::getInstance();
        auto player = world->getPlayer();
        if (player == nullptr || attack == nullptr || !player->getComponent<HealthArmorComponent>())
            return;

        attack->attack(player);
        attackedDuringContact = true;
        cooldownTimer = enemyAttackInterval.value_or(0.f);
        if (dieAfterAttack)
        {
            if (hasHitSound && hitSound.getBuffer())
                world->playOneShot(*hitSound.getBuffer(), hitSound.getVolume());
            if (ownHealth)
                ownHealth->kill();
            world->destroyGameObject(ptrGameObject);
        }
        else
            playHitSound();
    }

    bool MeleeAttackComponent::overlapsPlayer() const
    {
        auto player = GameWorld::getInstance()->getPlayer();

        if (player == nullptr)
            return false;

        auto playerHealth = player->getComponent<HealthArmorComponent>();
        if (playerHealth != nullptr && playerHealth->isDead())
            return false;

        auto ownRenderer = ptrGameObject->getComponent<SpriteRendererComponent>();
        auto playerRenderer = player->getComponent<SpriteRendererComponent>();

        if (ownRenderer == nullptr || playerRenderer == nullptr)
            return false;

        sf::FloatRect enemyBounds = ownRenderer->getSprite()->getGlobalBounds();
        sf::FloatRect playerBounds = playerRenderer->getSprite()->getGlobalBounds();

        constexpr float contactTolerance = 2.f;

        enemyBounds.left -= contactTolerance;
        enemyBounds.top -= contactTolerance;
        enemyBounds.width += 2.f * contactTolerance;
        enemyBounds.height += 2.f * contactTolerance;

        return enemyBounds.intersects(playerBounds);
    }

    void MeleeAttackComponent::attackInFront()
    {
        auto ownRenderer = ptrGameObject->getComponent<SpriteRendererComponent>();
        if (ownRenderer == nullptr || attack == nullptr)
            return;

        const sf::FloatRect playerBounds = ownRenderer->getSprite()->getGlobalBounds();
        const sf::FloatRect attackBounds{playerBounds.left + (facing.x > 0.f   ? playerBounds.width
                                                              : facing.x < 0.f ? -playerBounds.width
                                                                               : 0.f),
                                         playerBounds.top + (facing.y > 0.f   ? playerBounds.height
                                                             : facing.y < 0.f ? -playerBounds.height
                                                                              : 0.f),
                                         playerBounds.width, playerBounds.height};

        GameObject *target = nullptr;

        float nearestDistanceSquared = 4.f * playerBounds.width * playerBounds.width;
        const float centerX = playerBounds.left + playerBounds.width / 2.f;
        const float centerY = playerBounds.top + playerBounds.height / 2.f;
        auto player = GameWorld::getInstance()->getPlayer();

        for (auto candidate : GameWorld::getInstance()->getGameObjects())
        {
            if (candidate == nullptr || candidate == ptrGameObject || candidate == player)
                continue;

            auto renderer = candidate->getComponent<SpriteRendererComponent>();
            auto health = candidate->getComponent<HealthArmorComponent>();

            if (renderer == nullptr || health == nullptr || health->isDead())
                continue;

            const sf::FloatRect targetBounds = renderer->getSprite()->getGlobalBounds();

            if (!attackBounds.intersects(targetBounds))
                continue;

            const float dx = targetBounds.left + targetBounds.width / 2.f - centerX;
            const float dy = targetBounds.top + targetBounds.height / 2.f - centerY;
            const float distanceSquared = dx * dx + dy * dy;

            if (distanceSquared < nearestDistanceSquared)
            {
                nearestDistanceSquared = distanceSquared;
                target = candidate;
            }
        }

        if (target != nullptr)
        {
            attack->attack(target);

            playHitSound();
        }
    }
} // namespace CustomEngine
