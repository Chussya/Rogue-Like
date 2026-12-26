#include "pch.h"

#include <cassert>
#include <stdexcept>

#include "SpriteRendererComponent.h"

#include "RenderSystem.h"
#include "TransformComponent.h"

namespace CustomEngine
{
    SpriteRendererComponent::SpriteRendererComponent(GameObject *ptrGameObject) : Component(ptrGameObject)
    {
        scale = {1, -1};
        sprite = new sf::Sprite();
        sprite->setScale({1, -1});

        transform = ptrGameObject->getComponent<TransformComponent>();
    }

    SpriteRendererComponent::~SpriteRendererComponent()
    {
        delete sprite;
    }

    const sf::Sprite *SpriteRendererComponent::getSprite() const
    {
        return sprite;
    }

    void SpriteRendererComponent::setTexture(const sf::Texture &texture)
    {
        sprite->setTexture(texture);
        auto textureSize = sprite->getTexture()->getSize();
        sprite->setOrigin({0.5f * textureSize.x, 0.5f * textureSize.y});
    }

    void SpriteRendererComponent::setPixelSize(const int width, const int height)
    {
        if (sprite == nullptr)
            throw std::logic_error("SpriteRendererComponent has no sprite instance.");

        const sf::Texture *texture = sprite->getTexture();
        assert(texture != nullptr && "Assign a texture before setting sprite pixel size.");
        if (texture == nullptr)
            throw std::logic_error("Assign a texture before setting sprite pixel size.");

        const auto originalSize = texture->getSize();
        const bool validDimensions = width > 0 && height > 0 && originalSize.x > 0 && originalSize.y > 0;
        assert(validDimensions && "Sprite and texture dimensions must be positive.");
        if (!validDimensions)
            throw std::invalid_argument("Sprite and texture dimensions must be positive.");

        scale = {static_cast<float>(width) / static_cast<float>(originalSize.x),
                 -static_cast<float>(height) / static_cast<float>(originalSize.y)};
    }

    void SpriteRendererComponent::flipX(bool flip)
    {
        if (flip != isFlipX)
        {
            scale = {-scale.x, scale.y};
            isFlipX = flip;
        }
    }

    void SpriteRendererComponent::flipY(bool flip)
    {
        if (flip != isFlipY)
        {
            scale = {scale.x, -scale.y};
            isFlipY = flip;
        }
    }

    void SpriteRendererComponent::update(float deltaTime)
    {
    }

    void SpriteRendererComponent::applyWorldTransform(sf::Sprite &target) const
    {
        target.setPosition(convert<sf::Vector2f, Vector2Df>(transform->getWorldPosition()));
        target.setRotation(transform->getWorldRotation());
        const auto transformScale = convert<sf::Vector2f, Vector2Df>(transform->getWorldScale());
        target.setScale({scale.x * transformScale.x, scale.y * transformScale.y});
    }

    sf::FloatRect SpriteRendererComponent::getWorldBounds() const
    {
        sf::Sprite current = *sprite;
        applyWorldTransform(current);
        return current.getGlobalBounds();
    }

    void SpriteRendererComponent::render()
    {
        if (sprite != nullptr)
        {
            applyWorldTransform(*sprite);
            RenderSystem::getInstance()->render(*sprite);
        }
    }
} // namespace CustomEngine
