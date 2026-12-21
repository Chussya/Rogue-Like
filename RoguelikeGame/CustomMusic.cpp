#include "CustomMusic.h"

namespace RoguelikeGame
{
    CustomMusic::CustomMusic(const std::string &soundName)
    {
        auto ptrGameObject = CustomEngine::GameWorld::getInstance()->createGameObject("mus_" + soundName);

        auto music = ptrGameObject->addComponent<CustomEngine::AudioComponent>();

        music->setAudio(*CustomEngine::ResourceSystem::getInstance()->getSound(soundName));
        music->setLoop(true);
        music->setVolume(25.f);
        music->play();
    }
} // namespace RoguelikeGame
