#include "Monster.h"
#include "MainCharacter.h"
#include "Projectile.h"
#include <cmath>

Monster::Monster(float posX, float posY, MonsterType typeMonster)
    : GameObject(posX, posY)
    , type(typeMonster)
    , height(48.0f)
    , width(48.0f)
    , bonus(BonusType::None)
    , moveDirectionX(0)
    , moveDirectionY(0)
    , speed(0)
    , moveTime(0)
    , maxMoveTime(0)
    , lifeTimer(0)
    , timeToDie(INFINITY)
    , shotTimer(0.001f)
    , shotCooldown(INFINITY) {

    shape.setSize(sf::Vector2f(width, height));
    shape.setOrigin(sf::Vector2f(width / 2, height / 2));

    if (texture.getSize().x == 0) {
        switch (typeMonster) {
        case MonsterType::Normal:
            texture.loadFromFile("assets/monster_normal.png");
            break;
        case MonsterType::Bonus:
            texture.loadFromFile("assets/monster_bonus.png");
            break;
        case MonsterType::Deadly:
            texture.loadFromFile("assets/monster_deadly.png");
            break;
        case MonsterType::Shooter:
            texture.loadFromFile("assets/monster_shooter.png");
            break;
        }
    }
    shape.setTexture(&texture);

    switch (type) {
    case MonsterType::Normal:
        break;
    case MonsterType::Deadly:
        break;
    case MonsterType::Shooter:
        break;
    case MonsterType::Bonus:
        break;
    default:
        shape.setFillColor(sf::Color(150, 150, 150));
        break;
    }
}

Monster::Monster(float posX, float posY, MonsterType typeMonster,
    int dX, int dY, float maxTime, float timeDie, float cooldown)
    : GameObject(posX, posY)
    , type(typeMonster)
    , height(48.0f)
    , width(48.0f)
    , bonus(BonusType::None)
    , moveDirectionX(static_cast<float>(dX))
    , moveDirectionY(static_cast<float>(dY))
    , speed(300.0f)
    , moveTime(0)
    , maxMoveTime(maxTime)
    , lifeTimer(0)
    , timeToDie(timeDie)
    , shotTimer(0)
    , shotCooldown(cooldown) {

    shape.setSize(sf::Vector2f(width, height));
    shape.setOrigin(sf::Vector2f(width / 2, height / 2));

    if (texture.getSize().x == 0) {
        switch (typeMonster) {
        case MonsterType::Normal:
            texture.loadFromFile("assets/monster_normal.png");
            break;
        case MonsterType::Bonus:
            texture.loadFromFile("assets/monster_bonus.png");
            break;
        case MonsterType::Deadly:
            texture.loadFromFile("assets/monster_deadly.png");
            break;
        case MonsterType::Shooter:
            texture.loadFromFile("assets/monster_shooter.png");
            break;
        }
    }
    shape.setTexture(&texture);

    if (type == MonsterType::Shooter) {
        shape.setFillColor(sf::Color(255, 165, 0));
    }
    else {
        shape.setFillColor(sf::Color(128, 0, 128));
    }
}

Monster::Monster(float posX, float posY, MonsterType typeMonster, BonusType typeBonus)
    : GameObject(posX, posY)
    , type(typeMonster)
    , height(48.0f)
    , width(48.0f)
    , bonus(typeBonus)
    , moveDirectionX(0)
    , moveDirectionY(0)
    , speed(0)
    , moveTime(0)
    , maxMoveTime(0)
    , lifeTimer(0)
    , timeToDie(INFINITY)
    , shotTimer(0.001f)
    , shotCooldown(INFINITY) {

    shape.setSize(sf::Vector2f(width, height));
    shape.setOrigin(sf::Vector2f(width / 2, height / 2));

    if (texture.getSize().x == 0) {
        switch (typeMonster) {
        case MonsterType::Normal:
            texture.loadFromFile("assets/monster_normal.png");
            break;
        case MonsterType::Bonus:
            texture.loadFromFile("assets/monster_bonus.png");
            break;
        case MonsterType::Deadly:
            texture.loadFromFile("assets/monster_deadly.png");
            break;
        case MonsterType::Shooter:
            texture.loadFromFile("assets/monster_shooter.png");
            break;
        }
    }
    shape.setTexture(&texture);
    shape.setFillColor(sf::Color(255, 215, 0));
}

void Monster::updateData(float deltaTime) {}

void Monster::updateData(float deltaTime, MainCharacter& character,
    std::vector<std::unique_ptr<Projectile>>& projectiles) {
    position.x += deltaTime * speed * moveDirectionX;
    position.y += deltaTime * speed * moveDirectionY;

    if (maxMoveTime > 0) {
        moveTime += deltaTime;
        if (moveTime >= maxMoveTime) {
            moveDirectionX *= -1;
            moveDirectionY *= -1;
            moveTime = 0;
        }
    }

    if (timeToDie < INFINITY) {
        lifeTimer += deltaTime;
        if (lifeTimer > timeToDie) {
            isActive = false;
            return;
        }
    }

    if (shotCooldown < INFINITY && type == MonsterType::Shooter) {
        shotTimer += deltaTime;
        if (shotTimer >= shotCooldown) {
            shoot(character, projectiles);
            shotTimer = 0;
        }
    }

    if (type != MonsterType::Bonus) {
        if (collisionCharacter(character)) {
            collideAction(character);
        }
    }
    else {
        if (collisionCharacterWithBonusMonster(character)) {
            collideAction(character);
        }
    }

    shape.setPosition(sf::Vector2f(position.x, position.y));
}

void Monster::draw(sf::RenderWindow& window) const {
    if (isActive) {
        window.draw(shape);
    }
}

bool Monster::collisionCharacter(MainCharacter& character) {
    float upBound = getY() - height / 2;
    float downBound = getY() + height / 2;
    float leftBound = getX() - width / 2;
    float rightBound = getX() + width / 2;

    float cX = character.getX();
    float cY = character.getY();

    bool collideX = cX + 16.0f > leftBound && cX - 16.0f < rightBound;
    bool collideY = cY + 16.0f > upBound && cY - 16.0f < downBound;

    if (collideX && collideY) {
        bool isFallingFromTop = character.getVelocity() > 0 &&
            cY + 16.0f < upBound + 15.0f;
        if (!isFallingFromTop) {
            return true;
        }
    }
    return false;
}

bool Monster::collisionCharacterWithBonusMonster(MainCharacter& character) {
    float upBound = getY() - height / 2;
    float downBound = getY() + height / 2;
    float leftBound = getX() - width / 2;
    float rightBound = getX() + width / 2;

    float cX = character.getX();
    float cY = character.getY();

    bool collideX = cX + 16.0f > leftBound && cX - 16.0f < rightBound;
    bool collideY = cY + 16.0f > upBound && cY - 16.0f < downBound;

    if (collideX && collideY && character.getVelocity() > 0 &&
        cY + 16.0f < upBound + 15.0f) {
        return true;
    }
    return false;
}

void Monster::collideAction(MainCharacter& character) {
    switch (type) {
    case MonsterType::Normal:
        character.takeDamage(1);
        break;
    case MonsterType::Deadly:
        character.takeDamage(4);
        break;
    case MonsterType::Bonus:
        if (character.getBonus() == BonusType::None) {
            character.addBonus(bonus);
        }
        isActive = false;
        break;
    default:
        break;
    }
}

void Monster::shoot(MainCharacter& character, std::vector<std::unique_ptr<Projectile>>& projectiles) {
    float dx = character.getX() - getX();
    float dy = character.getY() - getY();

    float length = sqrt(dx * dx + dy * dy);
    if (length > 0.001f) {
        dx /= length;
        dy /= length;
    }
    else {
        dx = 1.0f;
        dy = 0.0f;
    }

    for (auto& proj : projectiles) {
        if (!proj->getActive()) {
            proj->launch(dx, dy, position.x, position.y);
            break;
        }
    }
}
void Monster::setPosition(float pX, float pY) {
    position.x = pX;
    position.y = pY;
}