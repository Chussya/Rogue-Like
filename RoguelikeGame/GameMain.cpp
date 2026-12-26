#include <SFML/Graphics.hpp>

#include "Engine.h"
#include "LevelManager.h"
#include "Logger.h"
#include "Player.h"
#include "ResourceSystem.h"
#include "Util.h"

using namespace RoguelikeGame;

int main()
{
    CustomEngine::LoggerRegistry::getInstance().initializeDefaultLogger(
        "roguelike_log_" + CustomEngine::Util::UTime::getCurrentDateAsString() + ".txt");

    CustomEngine::RenderSystem::getInstance()->setMainWindow(
        new sf::RenderWindow(sf::VideoMode(1280, 720), "Roguelike"));

    CustomEngine::ResourceSystem::getInstance()->loadTexture("txtr_player", "Resources/Image/upd-player.png");
    CustomEngine::ResourceSystem::getInstance()->loadTexture("txtr_enemy", "Resources/Image/enemy.png");
    CustomEngine::ResourceSystem::getInstance()->loadTexture("txtr_wisp", "Resources/Image/wisp.png");
    CustomEngine::ResourceSystem::getInstance()->loadTexture("txtr_floor", "Resources/Image/floor.png");
    CustomEngine::ResourceSystem::getInstance()->loadTexture("txtr_wall", "Resources/Image/wall.png");
    CustomEngine::ResourceSystem::getInstance()->loadTexture("txtr_entrance", "Resources/Image/entrance.png");
    CustomEngine::ResourceSystem::getInstance()->loadSound("m_dungeonAmb",
                                                           "Resources/Audio/Music/dungeon_ambience.ogg");
    CustomEngine::ResourceSystem::getInstance()->loadSound("s_swordHit", "Resources/Audio/Sound/sword-hit.wav");
    CustomEngine::ResourceSystem::getInstance()->loadSound("s_swordHit_2", "Resources/Audio/Sound/sword-hit_2.wav");
    CustomEngine::ResourceSystem::getInstance()->loadSound("s_explosion", "Resources/Audio/Sound/explosion.wav");
    CustomEngine::ResourceSystem::getInstance()->loadSound("s_dead", "Resources/Audio/Sound/you_tried.wav");

    LevelManager::getInstance()->loadLevel();

    CustomEngine::Engine::getInstance()->run([] { LevelManager::getInstance()->update(); });

    return 0;
}
