#pragma once

#include "GameObject.h"
#include "Enums.h"
#include <SFML/Graphics.hpp>
#include <vector>
#include <memory>

class Platform;
class Monster;
class Projectile;

class MainCharacter : public GameObject {
private:
    int currentHP;
    int maxHP = 4;
    BonusType currentBonus;
    Condition currentCond;

    int moveDirection;
    float moveSpeed = 150.0f;

    bool isGrounded;
    bool isCollided;
    float jumpDelay;
    float autoJump;
    float jumpForce;
    float velocity;
    float bonusTimer;

    bool isInvincible;
    float invincibleTimer;
    float invincibleDuration;

    float flyGravity;
    float flyJumpForce;
    bool canFlyJump;

    sf::RectangleShape shape;
    static sf::Texture texture;

    sf::Texture idleTex1, idleTex2;
    sf::Texture runTex1, runTex2, runTex3, runTex4;
    sf::Texture jumpTex;
    sf::Texture flyTex1, flyTex2;

    std::string currentAnimation;
    int currentFrame;
    float animationTimer;
    float animationSpeed;

public:
    MainCharacter(float startX, float startY);
    ~MainCharacter() = default;

    void updateData(float deltaTime) override;

    void updateData(float deltaTime,
        std::vector<std::unique_ptr<Platform>>& platforms,
        std::vector<std::unique_ptr<Monster>>& monsters,
        std::vector<std::unique_ptr<Projectile>>& projectiles);

    void draw(sf::RenderWindow& window) const;

    void moveLeft();
    void moveRight();
    void moveStop();

    void performJump();
    void flyJump();

    void addBonus(BonusType bonus);
    void removeBonus(float deltaTime);

    void takeDamage(int damage = 1);
    void die();

    void setVelocity(float vel);
    void setGrounded(bool isGr);
    void setCollided(bool isCol);

    float getVelocity() const;
    bool getGrounded() const;
    bool getCollided() const;
    int getHP() const;
    BonusType getBonus() const;

private:
    void updateAnimation(float deltaTime);
    void loadAnimationTextures();
};