#include "pch.h"

#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>

#include "Util.h"

namespace CustomEngine
{
    std::string Util::UTime::getCurrentDateAsString()
    {
        // Get the current system time
        std::tm local_time{};
        auto now = std::chrono::system_clock::now();
        const std::time_t time = std::chrono::system_clock::to_time_t(now);

        // Convert to local time structure
        localtime_s(&local_time, &time);

        // Stream format to string
        std::stringstream ss;
        ss << std::put_time(&local_time, "%d-%m-%Y_%H-%M");
        return ss.str();
    }

    std::string Util::UString::stringFormat(std::string s1, std::string s2, const char sym, const size_t length)
    {
        s1.resize(length - s2.length(), sym);
        return s1.append(s2);
    }

    std::string Util::UString::stringCenter(std::string s, const char sym, const size_t length)
    {
        std::string result = "";

        result.resize(length / 2 - s.length() / 2, sym);
        result.append(s);
        result.resize(length, sym);
        return result;
    }

    bool Util::UString::isNumeric(const std::string &str)
    {
        return !str.empty() && std::all_of(str.begin(), str.end(), [](unsigned char c) { return std::isdigit(c); });
    }

    void Util::UGraphic::initText(sf::Text &text, std::string s, const sf::Font &font, const sf::Color colorText,
                                  const unsigned int charSize)
    {
        text.setFont(font);
        text.setFillColor(colorText);
        text.setString(s);
        text.setCharacterSize(charSize);
    }

    void Util::UGraphic::initText(sf::Text &text, std::string s, const sf::Font &font, const sf::Color colorText,
                                  const unsigned int charSize, const Vector2Df pos)
    {
        text.setFont(font);
        text.setFillColor(colorText);
        text.setString(s);
        text.setCharacterSize(charSize);
        text.setPosition({pos.x, pos.y});
    }

    void Util::UGraphic::initSprite(sf::Sprite &sprite, float desiredWidth, float desiredHeight,
                                    const sf::Texture &texture)
    {
        sprite.setTexture(texture);
        setSpriteSize(sprite, desiredWidth, desiredHeight);
        setItemOrigin(sprite, 0.5f, 0.5f);
    }

    void Util::UGraphic::drawSprite(const sf::Sprite &sprite, sf::RenderWindow &window)
    {
        window.draw(sprite);
    }

    void Util::UGraphic::setSpriteSize(sf::Sprite &sprite, float desiredWidth, float desiredHeight)
    {
        sf::FloatRect spriteRect = sprite.getGlobalBounds();
        sf::Vector2f scale = {desiredWidth / spriteRect.width, desiredHeight / spriteRect.height};
        sprite.setScale(scale);
    }
} // namespace CustomEngine
