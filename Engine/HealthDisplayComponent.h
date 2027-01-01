#pragma once

#include <SFML/Graphics.hpp>

#include "Component.h"
#include "HealthArmorComponent.h"
#include "SpriteRendererComponent.h"

namespace CustomEngine
{
    class HealthDisplayComponent : public Component
    {
      private:
        sf::Font font;
        sf::Text text;
        HealthArmorComponent *health;
        SpriteRendererComponent *renderer;

      public:
        HealthDisplayComponent(GameObject *gameObject, HealthArmorComponent *healthComponent,
                               SpriteRendererComponent *spriteRenderer);
        void update(float deltaTime) override;
        void render() override;
    };
} // namespace CustomEngine
