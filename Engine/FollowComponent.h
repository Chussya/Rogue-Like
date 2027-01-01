#pragma once

#include "Component.h"
#include "SpriteRendererComponent.h"
#include "TransformComponent.h"
#include <functional>

namespace CustomEngine
{
    class FollowComponent : public Component
    {
      private:
        TransformComponent *transform{nullptr};
        TransformComponent *targetTransform{nullptr};
        SpriteRendererComponent *spriteRender{nullptr};

        std::function<Vector2Df(Vector2Df, Vector2Df)> waypointProvider;

        bool enabled{true};
        float speed{100.f};

      public:
        FollowComponent(GameObject *gameObject);

        void setHeroAsTarget();
        void setTarget(GameObject *traget);
        void setWaypointProvider(std::function<Vector2Df(Vector2Df, Vector2Df)> provider)
        {
            waypointProvider = provider;
        }
        void setEnabled(bool value)
        {
            enabled = value;
        }
        void setSpeed(const float speed);
        float getSpeed() const;

        // Inherited via Component
        void update(float deltaTime) override;
        void render() override;
    };
} // namespace CustomEngine
