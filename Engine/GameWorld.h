#pragma once

#include <SFML/Audio.hpp>
#include <memory>

#include "GameObject.h"
#include "PhysicsSystem.h"

namespace CustomEngine
{
    class GameWorld
    {
      private:
        float fixedCounter{0.f};

        GameObject *ptrHero{};

        std::vector<GameObject *> gameObjects = {};
        std::vector<GameObject *> markedToDestroyGameObjects = {};
        std::vector<std::unique_ptr<sf::Sound>> oneShotSounds;

        GameWorld()
        {
        }
        ~GameWorld()
        {
        }

        GameWorld(GameWorld const &) = delete;
        GameWorld &operator=(GameWorld const &) = delete;

        void destroyGameObjectImmediate(GameObject *gameObject);

      public:
        static GameWorld *getInstance();

        void update(float deltaTime);
        void fixedUpdate(float deltaTime);
        void render();
        void lateUpdate();

        GameObject *createGameObject();
        GameObject *createGameObject(std::string name);
        void destroyGameObject(GameObject *gameObject);
        void clear();
        void playOneShot(const sf::SoundBuffer &buffer, float volume);

        void print() const;

        GameObject *getPlayer();

        const std::vector<GameObject *> &getGameObjects() const
        {
            return gameObjects;
        }
    };
} // namespace CustomEngine
