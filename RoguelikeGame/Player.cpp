#include "Player.h"

#include <AttackComponent.h>
#include <DeathScreenComponent.h>
#include <HealthArmorComponent.h>
#include <HealthDisplayComponent.h>
#include <MeleeAttackComponent.h>
#include <MovementComponent.h>
#include <ResourceSystem.h>
#include <Settings.h>
#include <SpriteColliderComponent.h>
#include <SpriteDirectionComponent.h>

namespace RoguelikeGame
{
    Player::Player(const CustomEngine::Vector2Df &position)
    {
        ptrGameObject = CustomEngine::GameWorld::getInstance()->createGameObject(CustomEngine::SETTINGS.PLAYER_ID);

        auto transform = ptrGameObject->getComponent<CustomEngine::TransformComponent>();
        transform->setWorldPosition(position);

        auto renderer = ptrGameObject->addComponent<CustomEngine::SpriteRendererComponent>();
        renderer->setTexture(*CustomEngine::ResourceSystem::getInstance()->getTextureShared("txtr_player"));
        renderer->setPixelSize(64, 64);

        auto camera = ptrGameObject->addComponent<CustomEngine::CameraComponent>();
        camera->setWindow(&CustomEngine::RenderSystem::getInstance()->getMainWindow());
        camera->setBaseResolution(1280, 720);

        auto input = ptrGameObject->addComponent<CustomEngine::InputComponent>();

        auto movement = ptrGameObject->addComponent<CustomEngine::MovementComponent>();
        movement->setSpeed(400.f);

        auto spriteDirection = ptrGameObject->addComponent<CustomEngine::SpriteDirectionComponent>();

        auto rigidbody = ptrGameObject->addComponent<CustomEngine::RigidbodyComponent>();
        rigidbody->setKinematic(false);

        auto collider = ptrGameObject->addComponent<CustomEngine::SpriteColliderComponent>();

        auto healthComponent = ptrGameObject->addComponent<CustomEngine::HealthArmorComponent>(100.f, 0.f);
        ptrGameObject->addComponent<CustomEngine::HealthDisplayComponent>(healthComponent, renderer);

        ptrGameObject->addComponent<CustomEngine::DeathScreenComponent>(healthComponent, "s_dead");

        auto attackComponent = ptrGameObject->addComponent<CustomEngine::AttackComponent>(10.f);
        ptrGameObject->addComponent<CustomEngine::MeleeAttackComponent>(
            CustomEngine::MeleeAttackComponent::EMode::PlayerInput, attackComponent, "s_swordHit");
    }

    CustomEngine::GameObject *Player::getGameObject()
    {
        return ptrGameObject;
    }
} // namespace RoguelikeGame
