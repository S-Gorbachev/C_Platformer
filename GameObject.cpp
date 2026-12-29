#include "GameObject.h"

GameObject::GameObject(float startX, float startY, bool active) :
    position(startX, startY),
    isActive(active) {}

void GameObject::setGamePosition(float posX, float posY) {
    position.x = posX;
    position.y = posY;
}

void GameObject::setActive(bool active) {
    isActive = active;
}

Point GameObject::getPosition() const {
    return position;
}

float GameObject::getX() const {
    return position.x;
}

float GameObject::getY() const {
    return position.y;
}

bool GameObject::getActive() const {
    return isActive;
}