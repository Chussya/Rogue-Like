#include "Character.h"

#include "GameWorld.h"
#include "HealthArmorComponent.h"
#include "HealthDisplayComponent.h"
#include "ResourceSystem.h"
#include "SpriteRendererComponent.h"

namespace RoguelikeGame
{
    Character::Character(const CustomEngine::Vector2Df &position, const std::string &name, const std::string &texture,
                         int size, float health)
    {
        using namespace CustomEngine;
        ptrGameObject = GameWorld::getInstance()->createGameObject(name);
        ptrGameObject->getComponent<TransformComponent>()->setWorldPosition(position);

        auto renderer = ptrGameObject->addComponent<SpriteRendererComponent>();
        renderer->setTexture(*ResourceSystem::getInstance()->getTextureShared(texture));
        renderer->setPixelSize(size, size);

        auto healthComponent = ptrGameObject->addComponent<HealthArmorComponent>(health, 0.f);
        ptrGameObject->addComponent<HealthDisplayComponent>(healthComponent, renderer);
    }
} // namespace RoguelikeGame
