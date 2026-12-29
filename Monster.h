#pragma once

#include "GameObject.h"
#include "Projectile.h"
#include "Enums.h"
#include <vector>

class MainCharacter;
class Projectile;

class Monster : public GameObject {
private:
    float height;
    float width;
    MonsterType type;
    BonusType bonus;

    float moveDirectionX;
    float moveDirectionY;
    float speed;
    float moveTime;
    float maxMoveTime;

    float lifeTimer;
    float timeToDie;
    float shotTimer;
    float shotCooldown;

    sf::RectangleShape shape;
    sf::Texture texture;

public:
    Monster(float posX, float posY, MonsterType typeMonster);
    Monster(float posX, float posY, MonsterType typeMonster,
        int dX, int dY, float maxTime, float timeDie, float cooldown);
    Monster(float posX, float posY, MonsterType typeMonster, BonusType typeBonus);
    ~Monster() = default;

    void updateData(float deltaTime) override;
    void updateData(float deltaTime, MainCharacter& character, std::vector<std::unique_ptr<Projectile>>& projectiles);
    void draw(sf::RenderWindow& window) const;

    bool collisionCharacter(MainCharacter& character);
    bool collisionCharacterWithBonusMonster(MainCharacter& character);
    void collideAction(MainCharacter& character);

    void shoot(MainCharacter& character, std::vector<std::unique_ptr<Projectile>>& projectiles);

    void setPosition(float pX, float pY);

    float getHeight() const { return height; }
    float getWidth() const { return width; }
    MonsterType getType() const { return type; }
    BonusType getBonus() const { return bonus; }
};