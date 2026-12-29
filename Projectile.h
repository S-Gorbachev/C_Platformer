#pragma once

#include "GameObject.h"

class MainCharacter;

class Projectile : public GameObject {
private:
    float height;
    float width;

    float moveDirectionX;
    float moveDirectionY;
    float speed;

    float lifeTimer;
    float maxLifeTime;

    sf::RectangleShape shape;
    static sf::Texture texture;

public:
    Projectile(float posX, float posY, int dX, int dY);
    ~Projectile() = default;

    void updateData(float deltaTime) override;
    void updateData(float deltaTime, MainCharacter& character);
    void draw(sf::RenderWindow& window) const;

    bool checkCollisionWithCharacter(MainCharacter& character);
    void damageCharacter(MainCharacter& character);

    void launch(float dX, float dY, float pX, float pY);

    void setPosition(float pX, float pY);

    float getHeight() const { return height; }
    float getWidth() const { return width; }
};