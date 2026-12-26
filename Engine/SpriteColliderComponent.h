#pragma once

#include <SFML/Graphics/Sprite.hpp>

#include "ColliderComponent.h"
#include "RenderSystem.h"
#include "SpriteRendererComponent.h"

namespace CustomEngine
{
    class SpriteColliderComponent : public ColliderComponent
    {
      private:
        const SpriteRendererComponent *renderer;

      public:
        SpriteColliderComponent(GameObject *gameObject);
        ~SpriteColliderComponent();

        void update(float deltaTime) override;
        void render() override;
    };
} // namespace CustomEngine
