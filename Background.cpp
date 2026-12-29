#include "Background.h"
#include <iostream>

Background::Background(const std::string& filePath, float speed)
    : scrollSpeed(speed)
    , offset(0.0f)
    , isValid(false)
    , sprite1(nullptr)
    , sprite2(nullptr) {

    if (texture.loadFromFile(filePath)) {
        isValid = true;

        sprite1 = std::make_unique<sf::Sprite>(texture);
        sprite2 = std::make_unique<sf::Sprite>(texture);

        sf::Vector2u windowSize(800, 600);
        sf::Vector2u textureSize = texture.getSize();

        float scaleX = (float)windowSize.x / textureSize.x;
        float scaleY = (float)windowSize.y / textureSize.y;

        sprite1->setScale(sf::Vector2f(scaleX, scaleY));
        sprite2->setScale(sf::Vector2f(scaleX, scaleY));

        float scaledWidth = textureSize.x * scaleX;
        sprite2->setPosition(sf::Vector2f(scaledWidth, 0));

    }
    else {

        sf::Image placeholder({ 800, 600 }, sf::Color::Black);
        texture.loadFromImage(placeholder);

        sprite1 = std::make_unique<sf::Sprite>(texture);
        sprite2 = std::make_unique<sf::Sprite>(texture);
        sprite2->setPosition(sf::Vector2f(800, 0));
        isValid = false;
    }
}

void Background::updateData(float deltaTime) {
    if (scrollSpeed != 0.0f && isValid && sprite1 && sprite2) {
        offset += scrollSpeed * deltaTime;

        float scaledWidth = texture.getSize().x * sprite1->getScale().x;

        if (offset >= scaledWidth) {
            offset -= scaledWidth;
        }

        sprite1->setPosition(sf::Vector2f(-offset, 0));
        sprite2->setPosition(sf::Vector2f(scaledWidth - offset, 0));
    }
}

void Background::draw(sf::RenderWindow& window) const {
    if (isValid && sprite1) {
        window.draw(*sprite1);
        if (scrollSpeed != 0.0f && sprite2) {
            window.draw(*sprite2);
        }
    }
}

void Background::setScale(float x, float y) {
    if (sprite1 && sprite2) {
        sprite1->setScale(sf::Vector2f(x, y));
        sprite2->setScale(sf::Vector2f(x, y));

        float scaledWidth = texture.getSize().x * x;
        sprite2->setPosition(sf::Vector2f(scaledWidth, 0));
    }
}

void Background::setPosition(float x, float y) {
    if (sprite1) {
        sprite1->setPosition(sf::Vector2f(x, y));
    }
}

void Background::setScrollSpeed(float speed) {
    scrollSpeed = speed;
}

float Background::getScrollSpeed() const {
    return scrollSpeed;
}