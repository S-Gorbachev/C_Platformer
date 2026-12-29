#include "Platform.h"
#include "MainCharacter.h"
#include <cmath>

Platform::Platform(float posX, float posY, PlatformType Type)
    : GameObject(posX, posY)
    , type(Type)
    , height(50.0f)
    , width(50.0f)
    , bonus(BonusType::None)
    , moveDirectionX(0)
    , moveDirectionY(0)
    , speed(0)
    , moveTime(0)
    , maxMoveTime(0) {

    shape.setSize(sf::Vector2f(width, height));
    shape.setOrigin(sf::Vector2f(width / 2, height / 2));

    if (texture.getSize().x == 0) {
        switch (type) {
        case PlatformType::Normal:
            texture.loadFromFile("assets/platform_normal.png");
            break;
        case PlatformType::Fake:
            texture.loadFromFile("assets/platform_fake.png");
            break;
        case PlatformType::Bonus:
            texture.loadFromFile("assets/platform_bonus.png");
            break;
        case PlatformType::Deadly:
            texture.loadFromFile("assets/platform_deadly.png");
            break;
        case PlatformType::Unstable:
            texture.loadFromFile("assets/platform_unstable.png");
            break;
        case PlatformType::Moving:
            texture.loadFromFile("assets/platform_moving.png");
            break;
        }
    }
    shape.setTexture(&texture);
}

Platform::Platform(float posX, float posY, PlatformType Type, int dX, int dY, int maxTime)
    : GameObject(posX, posY)
    , type(Type)
    , height(50.0f)
    , width(50.0f)
    , bonus(BonusType::None)
    , moveDirectionX(dX)
    , moveDirectionY(dY)
    , speed(200.0f)
    , moveTime(0)
    , maxMoveTime(static_cast<float>(maxTime)) {

    shape.setSize(sf::Vector2f(width, height));
    shape.setOrigin(sf::Vector2f(width / 2, height / 2));

    if (texture.getSize().x == 0) {
        switch (type) {
        case PlatformType::Normal:
            texture.loadFromFile("assets/platform_normal.png");
            break;
        case PlatformType::Fake:
            texture.loadFromFile("assets/platform_fake.png");
            break;
        case PlatformType::Bonus:
            texture.loadFromFile("assets/platform_bonus.png");
            break;
        case PlatformType::Deadly:
            texture.loadFromFile("assets/platform_deadly.png");
            break;
        case PlatformType::Unstable:
            texture.loadFromFile("assets/platform_unstable.png");
            break;
        case PlatformType::Moving:
            texture.loadFromFile("assets/platform_moving.png");
            break;
        }
    }
    shape.setTexture(&texture);
}

Platform::Platform(float posX, float posY, PlatformType Type, BonusType Bonus)
    : GameObject(posX, posY)
    , type(Type)
    , height(50.0f)
    , width(50.0f)
    , bonus(Bonus)
    , moveDirectionX(0)
    , moveDirectionY(0)
    , speed(0)
    , moveTime(0)
    , maxMoveTime(0) {

    shape.setSize(sf::Vector2f(width, height));
    shape.setOrigin(sf::Vector2f(width / 2, height / 2));

    if (texture.getSize().x == 0) {
        switch (type) {
        case PlatformType::Normal:
            texture.loadFromFile("assets/platform_normal.png");
            break;
        case PlatformType::Fake:
            texture.loadFromFile("assets/platform_fake.png");
            break;
        case PlatformType::Bonus:
            texture.loadFromFile("assets/platform_bonus.png");
            break;
        case PlatformType::Deadly:
            texture.loadFromFile("assets/platform_deadly.png");
            break;
        case PlatformType::Unstable:
            texture.loadFromFile("assets/platform_unstable.png");
            break;
        case PlatformType::Moving:
            texture.loadFromFile("assets/platform_moving.png");
            break;
        }
    }
    shape.setTexture(&texture);
}

void Platform::updateData(float deltaTime) {}

void Platform::updateData(float deltaTime, MainCharacter& character) {
    if (speed != 0) {
        position.x += deltaTime * speed * moveDirectionX;
        position.y += deltaTime * speed * moveDirectionY;
    }

    if (maxMoveTime > 0) {
        moveTime += deltaTime;
        if (moveTime >= maxMoveTime) {
            changeDirectionX();
            changeDirectionY();
            moveTime = 0;
        }
    }

    if (collisionCharacter(character)) {
        collideAction(character);
    }
    else if (type == PlatformType::Unstable && isActive) {
        float upBound = getY() - height / 2;
        float leftBound = getX() - width / 2;
        float rightBound = getX() + width / 2;
        float cX = character.getX();
        float cY = character.getY();

        bool onTop = cX + 16.0f > leftBound && cX - 16.0f < rightBound &&
            std::abs(cY - (upBound - 16)) < 5.0f &&
            character.getGrounded();

        if (onTop) {
            isActive = false;
        }
    }

    shape.setPosition(sf::Vector2f(position.x, position.y));
}

void Platform::draw(sf::RenderWindow& window) const {
    if (isActive) {
        window.draw(shape);
    }
}

bool Platform::collisionCharacter(MainCharacter& character) {
    float upBound = getY() - height / 2;
    float downBound = getY() + height / 2;
    float leftBound = getX() - width / 2;
    float rightBound = getX() + width / 2;

    float cX = character.getX();
    float cY = character.getY();

    bool collideCheckX = cX + 16.0f > leftBound && cX - 16.0f < rightBound;
    bool collideCheckY = cY + 16.0f > upBound && cY - 16.0f < downBound;

    bool fallCheck = collideCheckX && collideCheckY &&
        character.getVelocity() > 0 &&
        cY + 16.0f < upBound + 10.0f;

    if (fallCheck) {
        character.setGamePosition(cX, upBound - 16);
        character.setVelocity(0);
        character.setGrounded(true);
    }

    return fallCheck;
}

void Platform::collideAction(MainCharacter& character) {
    switch (type) {
    case PlatformType::Bonus:
        if (character.getBonus() == BonusType::None) {
            character.addBonus(bonus);
            bonus = BonusType::None;
            type = PlatformType::Normal;
            shape.setFillColor(sf::Color(100, 200, 100));
            break;
        }
        else {
            break;
        }
    case PlatformType::Deadly:
        character.takeDamage(4);
        break;
    case PlatformType::Fake:
        isActive = false;
        break;
    case PlatformType::Unstable:
        isActive = false;
        break;
    default:
        break;
    }
}

void Platform::changeDirectionX() {
    moveDirectionX *= -1;
}

void Platform::changeDirectionY() {
    moveDirectionY *= -1;
}

void Platform::setPosition(float pX, float pY) {
    position.x = pX;
    position.y = pY;
}