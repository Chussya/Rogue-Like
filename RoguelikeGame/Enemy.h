#pragma once

#include <memory>

#include "Vector2D.h"
#include "GameWorld.h"
#include "GameObject.h"
#include "RenderSystem.h"
#include "InputComponent.h"
#include "CameraComponent.h"
#include "SpriteRendererComponent.h"

namespace RoguelikeGame
{
	class MazeNavigation;
	class Enemy
	{
	private:
		CustomEngine::GameObject* ptrGameObject;

	public:
		Enemy(const CustomEngine::Vector2Df& position, std::shared_ptr<MazeNavigation> navigation);

		CustomEngine::GameObject* getGameObject();
	};
}

