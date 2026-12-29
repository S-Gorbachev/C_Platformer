#include "MainCharacter.h"
#include "Platform.h"
#include "Monster.h"
#include "Projectile.h"
#include <cmath>

sf::Texture MainCharacter::texture;

MainCharacter::MainCharacter(float startX, float startY)
    : GameObject(startX, startY)
    , currentHP(4)
    , currentBonus(BonusType::None)
    , currentCond(Condition::Jumping)
    , moveDirection(0)
    , isGrounded(true)
    , isCollided(false)
    , jumpDelay(0.04f)
    , autoJump(0)
    , jumpForce(-500.0f)
    , velocity(0)
    , bonusTimer(0)
    , currentAnimation("idle")
    , currentFrame(0)
    , animationTimer(0)
    , animationSpeed(0.1f)
    , isInvincible(false)
    , invincibleTimer(0)
    , invincibleDuration(1.0f)
    , flyGravity(200.0f)
    , flyJumpForce(-200.0f)
    , canFlyJump(true) {

    loadAnimationTextures();

    shape.setSize(sf::Vector2f(48.0f, 48.0f));
    shape.setOrigin(sf::Vector2f(24.0f, 42.0f));
    shape.setTexture(&idleTex1);
}

void MainCharacter::loadAnimationTextures() {
    idleTex1.loadFromFile("assets/player_idle.png");
    idleTex2.loadFromFile("assets/player_idle.png");

    runTex1.loadFromFile("assets/player_run_1.png");
    runTex2.loadFromFile("assets/player_run_2.png");
    runTex3.loadFromFile("assets/player_run_1.png");
    runTex4.loadFromFile("assets/player_run_2.png");

    jumpTex.loadFromFile("assets/player_jump.png");

    flyTex1.loadFromFile("assets/player_fly.png");
    flyTex2.loadFromFile("assets/player_fly.png");
}

void MainCharacter::updateAnimation(float deltaTime) {
    animationTimer += deltaTime;

    if (animationTimer >= animationSpeed) {
        animationTimer = 0;

        std::string newAnimation = currentAnimation;

        if (currentCond == Condition::Flying) {
            newAnimation = "fly";
        }
        else if (!isGrounded) {
            newAnimation = "jump";
        }
        else if (moveDirection != 0) {
            newAnimation = "run";
        }
        else {
            newAnimation = "idle";
        }

        if (newAnimation != currentAnimation) {
            currentAnimation = newAnimation;
            currentFrame = 0;
        }
        else {
            currentFrame++;
        }

        if (currentAnimation == "idle") {
            if (currentFrame % 2 == 0) {
                shape.setTexture(&idleTex1);
            }
            else {
                shape.setTexture(&idleTex2);
            }
            if (currentFrame >= 2) currentFrame = 0;
        }
        else if (currentAnimation == "run") {
            switch (currentFrame % 4) {
            case 0: shape.setTexture(&runTex1); break;
            case 1: shape.setTexture(&runTex2); break;
            case 2: shape.setTexture(&runTex3); break;
            case 3: shape.setTexture(&runTex4); break;
            }
            if (currentFrame >= 4) currentFrame = 0;
        }
        else if (currentAnimation == "jump") {
            shape.setTexture(&jumpTex);
            currentFrame = 0;
        }
        else if (currentAnimation == "fly") {
            if (currentFrame % 2 == 0) {
                shape.setTexture(&flyTex1);
            }
            else {
                shape.setTexture(&flyTex2);
            }
            if (currentFrame >= 2) currentFrame = 0;
        }
    }
}

void MainCharacter::updateData(float deltaTime) {}

void MainCharacter::updateData(float deltaTime,
    std::vector<std::unique_ptr<Platform>>& platforms,
    std::vector<std::unique_ptr<Monster>>& monsters,
    std::vector<std::unique_ptr<Projectile>>& projectiles) {

    position.x += deltaTime * moveSpeed * moveDirection;

    if (moveDirection < 0) {
        shape.setScale(sf::Vector2f(-1.0f, 1.0f));
    }
    else if (moveDirection > 0) {
        shape.setScale(sf::Vector2f(1.0f, 1.0f));
    }

    if (position.x < 0) position.x = 0;
    if (position.x > 800) position.x = 800;

    removeBonus(deltaTime);

    for (auto& plat : platforms) {
        if (plat->getActive()) {
            if (plat->collisionCharacter(*this)) {
                isGrounded = true;
                plat->collideAction(*this);
            }
        }
    }

    if (currentBonus == BonusType::Flight && currentCond == Condition::Flying) {
        velocity += flyGravity * deltaTime;

        if (velocity > 400.0f) velocity = 400.0f;

        position.y += velocity * deltaTime;

        if (!canFlyJump && velocity > 0) {
            canFlyJump = true;
        }

        if (position.y < 50) position.y = 50;
        if (position.y > 550) {
            position.y = 550;
            if (velocity > 0) velocity = 0;
        }

        isGrounded = false;
    }

    if (currentCond != Condition::Flying && position.y > 540) {
        position.y = 540;
        isGrounded = true;
    }

    if (isGrounded && currentCond == Condition::Jumping) {
        autoJump += deltaTime;
        if (autoJump >= jumpDelay) {
            performJump();
            autoJump = 0;
        }
    }

    if (!isGrounded && currentCond == Condition::Jumping) {
        velocity += deltaTime * 980.0f;
        if (velocity > 1000.0f) velocity = 1000.0f;
        position.y += velocity * deltaTime;
    }

    if (isInvincible) {
        invincibleTimer += deltaTime;
        if (invincibleTimer >= invincibleDuration) {
            isInvincible = false;
            invincibleTimer = 0;
        }
    }

    for (auto& monst : monsters) {
        if (monst->getActive()) {
            if (monst->getType() == MonsterType::Bonus) {
                if (monst->collisionCharacterWithBonusMonster(*this)) {
                    monst->collideAction(*this);
                }
            }
            else {
                if (monst->collisionCharacter(*this)) {
                    monst->collideAction(*this);
                }
            }
        }
    }

    for (auto& proj : projectiles) {
        if (proj->getActive()) {
            if (proj->checkCollisionWithCharacter(*this)) {
                proj->damageCharacter(*this);
            }
        }
    }

    if (position.y > 650) {
        takeDamage(4);
    }

    updateAnimation(deltaTime);
    shape.setPosition(sf::Vector2f(position.x, position.y));
}

void MainCharacter::draw(sf::RenderWindow& window) const {
    if (isActive) {
        const_cast<sf::RectangleShape&>(shape).setPosition(sf::Vector2f(position.x, position.y));

        if (currentBonus == BonusType::Shield) {
            const_cast<sf::RectangleShape&>(shape).setFillColor(sf::Color(200, 200, 255));
        }
        else if (currentBonus == BonusType::Flight) {
            const_cast<sf::RectangleShape&>(shape).setFillColor(sf::Color(200, 255, 200));
        }
        else if (currentBonus == BonusType::SuperJump) {
            const_cast<sf::RectangleShape&>(shape).setFillColor(sf::Color(255, 200, 200));
        }
        else {
            const_cast<sf::RectangleShape&>(shape).setFillColor(sf::Color(255, 255, 255));
        }

        window.draw(shape);
    }
}

void MainCharacter::moveLeft() {
    moveDirection = -1;
}

void MainCharacter::moveRight() {
    moveDirection = 1;
}

void MainCharacter::moveStop() {
    moveDirection = 0;
}

void MainCharacter::performJump() {
    if (isGrounded) {
        velocity = jumpForce;
        isGrounded = false;
    }
}

void MainCharacter::flyJump() {
    if (currentBonus == BonusType::Flight && currentCond == Condition::Flying) {
        if (canFlyJump) {
            velocity = flyJumpForce;
            canFlyJump = false;

            if (moveDirection < 0) {
                shape.setScale(sf::Vector2f(-1.1f, 0.9f));
            }
            else {
                shape.setScale(sf::Vector2f(1.1f, 0.9f));
            }
        }
    }
}

void MainCharacter::addBonus(BonusType bonus) {
    currentBonus = bonus;
    bonusTimer = 8.0f;

    switch (currentBonus) {
    case BonusType::Shield:
        bonusTimer = -1.0f;
        break;
    case BonusType::Flight:
        currentCond = Condition::Flying;
        velocity = -200.0f;
        isGrounded = false;
        canFlyJump = true;
        break;
    case BonusType::SuperJump:
        jumpForce *= 1.3f;
        break;
    default:
        break;
    }
}

void MainCharacter::removeBonus(float deltaTime) {
    if (currentBonus != BonusType::None && bonusTimer > 0) {
        bonusTimer -= deltaTime;
        if (bonusTimer <= 0) {
            currentBonus = BonusType::None;
            currentCond = Condition::Jumping;
            jumpForce = -500.0f;

            if (moveDirection < 0) {
                shape.setScale(sf::Vector2f(-1.0f, 1.0f));
            }
            else {
                shape.setScale(sf::Vector2f(1.0f, 1.0f));
            }

            if (position.y >= 540) {
                position.y = 540;
                isGrounded = true;
                velocity = 0;
            }
            else {
                isGrounded = false;
            }
        }
    }
}

void MainCharacter::takeDamage(int damage) {
    if (isInvincible) {
        return;
    }

    if (currentBonus == BonusType::Shield) {
        isInvincible = true;
        invincibleTimer = 0.0f;
        currentBonus = BonusType::None;

        velocity = -400.0f;
        isGrounded = false;
        return;
    }

    currentHP -= damage;

    if (currentHP > 0) {
        isInvincible = true;
        invincibleTimer = 0;

        velocity = -250.0f;
        isGrounded = false;

        shape.setFillColor(sf::Color(255, 100, 100));
    }

    if (currentHP <= 0) {
        die();
    }
}

void MainCharacter::die() {
    isActive = false;
}

void MainCharacter::setVelocity(float vel) {
    velocity = vel;
}

void MainCharacter::setGrounded(bool isGr) {
    isGrounded = isGr;
}

void MainCharacter::setCollided(bool isCol) {
    isCollided = isCol;
}

float MainCharacter::getVelocity() const {
    return velocity;
}

bool MainCharacter::getGrounded() const {
    return isGrounded;
}

bool MainCharacter::getCollided() const {
    return isCollided;
}

BonusType MainCharacter::getBonus() const {
    return currentBonus;
}

int MainCharacter::getHP() const {
    return currentHP;
}