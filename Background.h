#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <memory>

class Background {
private:
    sf::Texture texture;
    std::unique_ptr<sf::Sprite> sprite1;
    std::unique_ptr<sf::Sprite> sprite2;
    float scrollSpeed;
    float offset;
    bool isValid;

public:
    Background(const std::string& filePath, float speed = 0.0f);
    ~Background() = default;

    void updateData(float deltaTime);
    void draw(sf::RenderWindow& window) const;
    void setScale(float x, float y);
    void setPosition(float x, float y);
    void setScrollSpeed(float speed);
    float getScrollSpeed() const;
    bool isLoaded() const { return isValid; }
};