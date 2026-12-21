#pragma once

#include <functional>
#include "Component.h"
#include "TransformComponent.h"
#include "SpriteRendererComponent.h"

namespace CustomEngine
{
	class FollowComponent : public Component
	{
	private:
		TransformComponent* transform{ nullptr };
		TransformComponent* targetTransform{ nullptr };
		SpriteRendererComponent* spriteRender{ nullptr };

		std::function<Vector2Df(Vector2Df, Vector2Df)> waypointProvider;

		float speed{ 100.f };

	public:
		FollowComponent(GameObject* gameObject);

		void setHeroAsTarget();
		void setTarget(GameObject* traget);
		void setWaypointProvider(std::function<Vector2Df(Vector2Df, Vector2Df)> provider) { waypointProvider = provider; }
		void setSpeed(const float speed);
		float getSpeed() const;

		// Inherited via Component
		void update(float deltaTime) override;
		void render() override;
	};
}
