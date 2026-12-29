#include "Projectile.h"
#include "MainCharacter.h"
#include <cmath>

sf::Texture Projectile::texture;

Projectile::Projectile(float posX, float posY, int dX, int dY)
    : GameObject(posX, posY)
    , height(24.0f)
    , width(24.0f)
    , moveDirectionX(static_cast<float>(dX))
    , moveDirectionY(static_cast<float>(dY))
    , speed(300.0f)
    , lifeTimer(0)
    , maxLifeTime(5.0f) {

    shape.setSize(sf::Vector2f(width, height));
    shape.setOrigin(sf::Vector2f(width / 2, height / 2));

    if (texture.getSize().x == 0) {
        texture.loadFromFile("assets/projectile.png");
    }
    shape.setTexture(&texture);
    shape.setFillColor(sf::Color(255, 100, 0));

    isActive = false;
}

void Projectile::updateData(float deltaTime) {}

void Projectile::updateData(float deltaTime, MainCharacter& character) {
    if (!isActive) return;

    position.x += deltaTime * speed * moveDirectionX;
    position.y += deltaTime * speed * moveDirectionY;

    lifeTimer += deltaTime;
    if (lifeTimer > maxLifeTime) {
        isActive = false;
        lifeTimer = 0;
        return;
    }

    if (position.x < -100 || position.x > 900 ||
        position.y < -100 || position.y > 700) {
        isActive = false;
        lifeTimer = 0;
        return;
    }

    if (checkCollisionWithCharacter(character)) {
        damageCharacter(character);
    }

    shape.setPosition(sf::Vector2f(position.x, position.y));
}

void Projectile::draw(sf::RenderWindow& window) const {
    if (isActive) {
        window.draw(shape);
    }
}

bool Projectile::checkCollisionWithCharacter(MainCharacter& character) {
    float upBound = getY() - height / 2;
    float downBound = getY() + height / 2;
    float leftBound = getX() - width / 2;
    float rightBound = getX() + width / 2;

    float cX = character.getX();
    float cY = character.getY();

    bool collideCheckX = cX + 16.0f > leftBound && cX - 16.0f < rightBound;
    bool collideCheckY = cY + 16.0f > upBound && cY - 16.0f < downBound;

    return collideCheckX && collideCheckY;
}

void Projectile::damageCharacter(MainCharacter& character) {
    character.takeDamage(1);
    isActive = false;
    lifeTimer = 0;
}

void Projectile::launch(float dX, float dY, float pX, float pY) {
    setGamePosition(pX, pY);
    moveDirectionX = dX;
    moveDirectionY = dY;
    isActive = true;
    lifeTimer = 0;
}

void Projectile::setPosition(float pX, float pY) {
    position.x = pX;
    position.y = pY;
}