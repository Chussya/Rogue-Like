#include "pch.h"

#include "DeathScreenComponent.h"

#include "RenderSystem.h"
#include "ResourceSystem.h"
#include <SFML/Graphics/RectangleShape.hpp>

namespace CustomEngine
{
    DeathScreenComponent::DeathScreenComponent(GameObject *gameObject, HealthArmorComponent *healthComponent,
                                               const std::string &soundName)
        : Component(gameObject), health(healthComponent)
    {
        fontLoaded = font.loadFromFile("Resources/Font/Roboto-Bold.ttf");
        if (fontLoaded)
        {
            text.setFont(font);
            text.setString("YOU TRIED");
            text.setCharacterSize(64);
            text.setFillColor(sf::Color::Red);
            text.setOutlineColor(sf::Color::Black);
            text.setOutlineThickness(3.f);
            text.setScale(1.f, -1.f);

            const sf::FloatRect bounds = text.getLocalBounds();
            text.setOrigin(bounds.left + bounds.width / 2.f, bounds.top + bounds.height / 2.f);
        }
        else
        {
            LOG_ERROR("Failed to load death screen font: Resources/Font/Roboto-Bold.ttf");
        }

        if (!soundName.empty())
        {
            const auto *soundBuffer = ResourceSystem::getInstance()->getSound(soundName);
            sound.setBuffer(*soundBuffer);
            sound.setVolume(100.f);
        }
    }

    void DeathScreenComponent::update(float deltaTime)
    {
        if (health == nullptr || !health->isDead())
            return;

        if (!deathHandled)
        {
            deathHandled = true;
            sound.play();
        }

        const float targetAlpha = 175.f;
        overlayAlpha += targetAlpha * deltaTime / overlayFadeDuration;
        if (overlayAlpha > targetAlpha)
            overlayAlpha = targetAlpha;
    }

    void DeathScreenComponent::renderOverlay()
    {
        if (!deathHandled)
            return;

        auto &window = RenderSystem::getInstance()->getMainWindow();
        const sf::View worldView = window.getView();

        window.setView(window.getDefaultView());
        const sf::Vector2u windowSize = window.getSize();
        sf::RectangleShape grayOverlay(
            sf::Vector2f(static_cast<float>(windowSize.x), static_cast<float>(windowSize.y)));
        grayOverlay.setFillColor(sf::Color(100, 100, 100, static_cast<sf::Uint8>(overlayAlpha)));
        window.draw(grayOverlay);
        window.setView(worldView);

        if (!fontLoaded)
            return;

        const sf::Vector2f center = worldView.getCenter();
        text.setPosition(center.x, center.y + 90.f);
        RenderSystem::getInstance()->render(text);
    }
} // namespace CustomEngine
