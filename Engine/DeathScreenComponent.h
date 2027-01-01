#pragma once

#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>
#include <string>

#include "Component.h"
#include "HealthArmorComponent.h"

namespace CustomEngine
{
    class DeathScreenComponent : public Component
    {
      private:
        HealthArmorComponent *health;
        sf::Font font;
        sf::Text text;
        sf::Sound sound;
        bool fontLoaded{false};
        bool deathHandled{false};
        float overlayAlpha{0.f};
        const float overlayFadeDuration{1.f};

      public:
        DeathScreenComponent(GameObject *gameObject, HealthArmorComponent *healthComponent,
                             const std::string &soundName);
        void update(float deltaTime) override;
        void render() override
        {
        }
        void renderOverlay();
    };
} // namespace CustomEngine
