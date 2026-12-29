#pragma once

#include "GameObject.h"
#include "Enums.h"
#include <SFML/Graphics.hpp>

class MainCharacter;

class Platform : public GameObject {
private:
    float height;
    float width;
    PlatformType type;
    BonusType bonus;

    int moveDirectionX;
    int moveDirectionY;
    float speed;
    float moveTime;
    float maxMoveTime;

    sf::RectangleShape shape;
    sf::Texture texture;

public:
    Platform(float posX, float posY, PlatformType Type);
    Platform(float posX, float posY, PlatformType Type, int dX, int dY, int maxTime);
    Platform(float posX, float posY, PlatformType Type, BonusType Bonus);
    ~Platform() = default;

    void updateData(float deltaTime) override;
    void updateData(float deltaTime, MainCharacter& character);
    void draw(sf::RenderWindow& window) const;

    bool collisionCharacter(MainCharacter& character);
    void collideAction(MainCharacter& character);

    void changeDirectionX();
    void changeDirectionY();

    void setPosition(float pX, float pY);

    float getHeight() const { return height; }
    float getWidth() const { return width; }
    PlatformType getType() const { return type; }
    BonusType getBonus() const { return bonus; }
};