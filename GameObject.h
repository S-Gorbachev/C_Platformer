#pragma once
#include <iostream>
#include <SFML/Graphics.hpp>
#include "Point.h"

class GameObject {
protected:
    Point position;
    bool isActive;

public:
    GameObject(float startX = 0, float startY = 0, bool isActive = true);
    virtual ~GameObject() = default;

    GameObject(const GameObject&) = delete;
    GameObject& operator=(const GameObject&) = delete;

    GameObject(GameObject&&) = default;
    GameObject& operator=(GameObject&&) = default;

    void setGamePosition(float x, float y);
    void setActive(bool active);

    Point getPosition() const;
    float getX() const;
    float getY() const;
    bool getActive() const;

    virtual void updateData(float deltaTime) = 0;
};