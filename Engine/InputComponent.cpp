#include "pch.h"

#include <string>

#include "GameObject.h"
#include "HealthArmorComponent.h"
#include "InputComponent.h"
#include "Logger.h"

namespace CustomEngine
{
    bool InputComponent::updateKeyState(sf::Keyboard::Key key, TrackedKey trackedKey, const char *command)
    {
        const auto index = static_cast<std::size_t>(trackedKey);
        const bool isDown = sf::Keyboard::isKeyPressed(key);

        if (isDown != wasKeyDown[index])
            LOG_INFO(isDown ? command : (std::string("Stop command ") + '<' + command + '>'));

        wasKeyDown[index] = isDown;
        return isDown;
    }

    InputComponent::InputComponent(GameObject *ptrGameObject) : Component(ptrGameObject)
    {
    }

    float InputComponent::getHorizontalAxis() const
    {
        return horizontalAxis;
    }

    float InputComponent::getVerticalAxis() const
    {
        return verticalAxis;
    }

    bool InputComponent::isAttackPressed() const
    {
        return attackPressed;
    }

    void InputComponent::update(float deltaTime)
    {
        auto health = ptrGameObject->getComponent<HealthArmorComponent>();
        if (health != nullptr && health->getLifeState() == LifeState::Dead)
        {
            horizontalAxis = 0.f;
            verticalAxis = 0.f;
            attackPressed = false;
            return;
        }
        horizontalAxis = 0.f;
        verticalAxis = 0.f;

        if (updateKeyState(sf::Keyboard::W, TrackedKey::W, "Move forward"))
            verticalAxis += 1.f;
        if (updateKeyState(sf::Keyboard::S, TrackedKey::S, "Move backward"))
            verticalAxis -= 1.f;
        if (updateKeyState(sf::Keyboard::D, TrackedKey::D, "Move right"))
            horizontalAxis += 1.f;
        if (updateKeyState(sf::Keyboard::A, TrackedKey::A, "Move left"))
            horizontalAxis -= 1.f;

        const auto spaceIndex = static_cast<std::size_t>(TrackedKey::Space);
        const bool spaceWasDown = wasKeyDown[spaceIndex];
        const bool spaceIsDown = updateKeyState(sf::Keyboard::Space, TrackedKey::Space, "Attack");
        attackPressed = spaceIsDown && !spaceWasDown;
    }

    void InputComponent::render()
    {
    }
} // namespace CustomEngine
