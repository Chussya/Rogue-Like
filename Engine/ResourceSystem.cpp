#include "pch.h"

#include "Logger.h"
#include "ResourceSystem.h"
#include <stdexcept>

namespace CustomEngine
{
    // Private

    void ResourceSystem::deleteAllTextures()
    {
        std::vector<std::string> keysToDelete;

        for (const auto &texturePair : textures)
        {
            keysToDelete.push_back(texturePair.first);
        }

        for (const auto &key : keysToDelete)
        {
            deleteSharedTexture(key);
        }
    }

    void ResourceSystem::deleteAllTextureMaps()
    {
        std::vector<std::string> keysToDelete;

        for (const auto &textureMapPair : textureMaps)
        {
            keysToDelete.push_back(textureMapPair.first);
        }

        for (const auto &key : keysToDelete)
        {
            deleteSharedTextureMap(key);
        }
    }

    // Public

    ResourceSystem *ResourceSystem::getInstance()
    {
        static ResourceSystem resourceSystem;
        return &resourceSystem;
    }

    void ResourceSystem::loadTexture(const std::string &name, std::string sourcePath, bool isSmooth)
    {
        if (textures.find(name) != textures.end())
        {
            return;
        }

        sf::Texture *newTexture = new sf::Texture();
        if (newTexture->loadFromFile(sourcePath))
        {
            newTexture->setSmooth(isSmooth);
            textures.emplace(name, newTexture);
        }
        else
        {
            LOG_WARNING("Something went wrong while texture was loading.");
        }
    }

    const sf::Texture *ResourceSystem::getTextureShared(const std::string &name) const
    {
        auto texture = textures.find(name);
        if (texture == textures.end())
        {
            throw std::out_of_range("Texture resource not found: " + name);
        }
        return texture->second;
    }

    sf::Texture *ResourceSystem::getTextureCopy(const std::string &name) const
    {
        return new sf::Texture(*getTextureShared(name));
    }

    void ResourceSystem::deleteSharedTexture(const std::string &name)
    {
        auto texture = textures.find(name);
        if (texture == textures.end())
        {
            throw std::out_of_range("Texture resource not found: " + name);
        }
        delete texture->second;
        textures.erase(texture);
    }

    void ResourceSystem::loadTextureMap(const std::string &name, std::string sourcePath, sf::Vector2u elementPixelSize,
                                        int totalElements, bool isSmooth)
    {
        if (textureMaps.find(name) != textureMaps.end())
        {
            return;
        }

        sf::Texture textureMap;
        if (textureMap.loadFromFile(sourcePath))
        {
            auto textureMapElements = new std::vector<sf::Texture *>();

            auto textureSize = textureMap.getSize();
            int loadedElements = 0;

            for (int y = 0; y <= static_cast<int>(textureSize.y - elementPixelSize.y); y += elementPixelSize.y)
            {
                if (loadedElements == totalElements)
                {
                    break;
                }

                for (int x = 0; x <= static_cast<int>(textureSize.x - elementPixelSize.x); x += elementPixelSize.x)
                {
                    if (loadedElements == totalElements)
                    {
                        break;
                    }

                    sf::Texture *newTextureMapElement = new sf::Texture();
                    if (newTextureMapElement->loadFromFile(sourcePath,
                                                           sf::IntRect(x, y, elementPixelSize.x, elementPixelSize.y)))
                    {
                        newTextureMapElement->setSmooth(isSmooth);
                        textureMapElements->push_back(newTextureMapElement);
                    }
                    loadedElements++;
                }
            }

            textureMaps.emplace(name, *textureMapElements);
        }
        else
        {
            LOG_WARNING("Something went wrong while texture map was loading.");
        }
    }

    const sf::Texture *ResourceSystem::getTextureMapElementShared(const std::string &name, int elementIndex) const
    {
        auto textureMap = textureMaps.find(name);
        if (textureMap == textureMaps.end())
        {
            throw std::out_of_range("Texture map not found: " + name);
        }
        if (elementIndex < 0 || static_cast<std::size_t>(elementIndex) >= textureMap->second.size())
        {
            throw std::out_of_range("Texture map element index out of range for: " + name);
        }
        return textureMap->second[static_cast<std::size_t>(elementIndex)];
    }

    sf::Texture *ResourceSystem::getTextureMapElementCopy(const std::string &name, int elementIndex) const
    {
        return new sf::Texture(*getTextureMapElementShared(name, elementIndex));
    }

    int ResourceSystem::getTextureMapElementsCount(const std::string &name) const
    {
        auto textureMap = textureMaps.find(name);
        if (textureMap == textureMaps.end())
        {
            throw std::out_of_range("Texture map not found: " + name);
        }
        return static_cast<int>(textureMap->second.size());
    }

    void ResourceSystem::deleteSharedTextureMap(const std::string &name)
    {
        auto textureMap = textureMaps.find(name);
        if (textureMap == textureMaps.end())
        {
            throw std::out_of_range("Texture map not found: " + name);
        }
        for (auto *texture : textureMap->second)
        {
            delete texture;
        }
        textureMaps.erase(textureMap);
    }

    void ResourceSystem::loadSound(const std::string &name, std::string sourcePath)
    {
        if (sounds.find(name) != sounds.end())
        {
            return;
        }

        sf::SoundBuffer *newSound = new sf::SoundBuffer();
        if (newSound->loadFromFile(sourcePath))
        {
            sounds.emplace(name, newSound);
        }
        else
        {
            LOG_WARNING("Something went wrong while sound was loading.");
        }
    }

    const sf::SoundBuffer *ResourceSystem::getSound(const std::string &name) const
    {
        auto sound = sounds.find(name);
        if (sound == sounds.end())
        {
            throw std::out_of_range("Sound resource not found: " + name);
        }
        return sound->second;
    }

    void ResourceSystem::deleteSound(const std::string &name)
    {
        auto sound = sounds.find(name);
        if (sound == sounds.end())
        {
            throw std::out_of_range("Sound resource not found: " + name);
        }
        delete sound->second;
        sounds.erase(sound);
    }

    void ResourceSystem::clear()
    {
        deleteAllTextures();
        deleteAllTextureMaps();
    }
} // namespace CustomEngine
