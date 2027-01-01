#pragma once

#include <SFML/Window.hpp>
#include <array>
#include <cstddef>

#include "Component.h"

namespace CustomEngine
{
    class InputComponent : public Component
    {
      private:
        enum class TrackedKey : std::size_t
        {
            W,
            S,
            A,
            D,
            Space,
            Count
        };

        float horizontalAxis{0.f};
        float verticalAxis{0.f};
        bool attackPressed{false};
        std::array<bool, static_cast<std::size_t>(TrackedKey::Count)> wasKeyDown{};

        bool updateKeyState(sf::Keyboard::Key key, TrackedKey trackedKey, const char *command);

      public:
        InputComponent(GameObject *ptrGameObject);

        float getHorizontalAxis() const;
        float getVerticalAxis() const;
        bool isAttackPressed() const;

        void update(float deltaTime) override;
        void render() override;
    };
} // namespace CustomEngine
