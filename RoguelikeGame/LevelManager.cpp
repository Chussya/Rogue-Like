#include "LevelManager.h"

#include <cstdlib>
#include <ctime>
#include <iostream>

#include "Enemy.h"
#include "pch.h"

namespace RoguelikeGame
{

    LevelManager *LevelManager::getInstance()
    {
        static LevelManager levels;
        return &levels;
    }

    void LevelManager::loadLevel()
    {
        if (level == nullptr)
        {
            level = std::make_unique<DeveloperLevel>();
        }
        level->start();

        // seed for random positions
        std::srand((int)std::time(nullptr));

        level->createSpawner();
    }

    void LevelManager::update()
    {
        if (!level || !level->hasReachedExit())
            return;

        level->restart();
        level->createSpawner();
    }

} // namespace RoguelikeGame
