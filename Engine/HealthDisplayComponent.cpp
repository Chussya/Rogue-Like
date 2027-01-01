#include "pch.h"

#include "HealthDisplayComponent.h"

#include <iomanip>
#include <sstream>

#include "RenderSystem.h"

namespace CustomEngine
{
    HealthDisplayComponent::HealthDisplayComponent(GameObject *gameObject, HealthArmorComponent *healthComponent,
                                                   SpriteRendererComponent *spriteRenderer)
        : Component(gameObject), health(healthComponent), renderer(spriteRenderer)
    {
        if (font.loadFromFile("Resources/Font/Roboto-Bold.ttf"))
        {
            text.setFont(font);
            text.setCharacterSize(24);
            text.setFillColor(sf::Color::White);
            text.setOutlineColor(sf::Color::Black);
            text.setOutlineThickness(2.f);
            text.setScale(1.f, -1.f);
        }
        else
        {
            LOG_WARNING("Something went wrong while fonts was loading.");
        }
    }

    void HealthDisplayComponent::update(float deltaTime)
    {
        if (health == nullptr || renderer == nullptr)
            return;

        std::ostringstream value;
        value << std::fixed << std::setprecision(0) << health->getCurrentHealth() << " / " << health->getMaxHealth();
        text.setString(value.str());

        const sf::FloatRect bounds = renderer->getSprite()->getGlobalBounds();
        const sf::FloatRect textBounds = text.getLocalBounds();
        text.setOrigin(textBounds.left + textBounds.width / 2.f, textBounds.top + textBounds.height);
        text.setPosition(bounds.left + bounds.width / 2.f, bounds.top + bounds.height + 8.f);
    }

    void HealthDisplayComponent::render()
    {
        if (health != nullptr && renderer != nullptr)
            RenderSystem::getInstance()->render(text);
    }
} // namespace CustomEngine
