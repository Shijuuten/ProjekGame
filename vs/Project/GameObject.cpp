// GameObject.cpp
#include "GameObject.h"

using namespace Engine;

GameObject::GameObject(Sprite* sprite)
    : sprite(sprite) {
}

void GameObject::Update(float deltaTime) {
    if (state == GameObjectState::DIE || !sprite) {
        return;
    }

    float x = GetX();
    float y = GetY();
    float yVelocity = 0.07f;

    if (state == GameObjectState::SPAWN && y <= 0.0f) {
        state = GameObjectState::GROUND;
    }

    if (state == GameObjectState::GROUND) {
        yVelocity = 0.0f;
        if (groundDur >= groundTime) {
            state = GameObjectState::DIE;
            groundDur = 0.0f;
        }
        groundDur += deltaTime;
    }

    y -= yVelocity * deltaTime;
    sprite->SetPosition(x, y);
    sprite->Update(deltaTime);
}

void GameObject::Draw() {
    if (state == GameObjectState::DIE || !sprite) {
        return;
    }
    sprite->Draw();
}

void GameObject::SetPosition(float x, float y) {
    if (sprite) {
        sprite->SetPosition(x, y);
    }
}

void GameObject::SetSpawn() {
    state = GameObjectState::SPAWN;
}

float GameObject::GetWidth() const {
    return sprite ? sprite->GetScaleWidth() : 0.0f;
}

float GameObject::GetHeight() const {
    return sprite ? sprite->GetScaleHeight() : 0.0f;
}

bool GameObject::IsDie() const {
    return state == GameObjectState::DIE;
}

float GameObject::GetX() const {
    return sprite ? sprite->GetPosition().x : 0.0f;
}

float GameObject::GetY() const {
    return sprite ? sprite->GetPosition().y : 0.0f;
}