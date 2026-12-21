// Button.cpp
#include "Button.h"

using namespace Engine;

Button::Button(Sprite* sprite, const std::string& name)
    : sprite(sprite), name(name) {
}

Button::~Button() {
    delete sprite;
    sprite = nullptr;
}

void Button::Update(float deltaTime) {
    if (!sprite) {
        return;
    }

    switch (state) {
    case ButtonState::NORMAL:
        sprite->PlayAnim("normal");
        break;
    case ButtonState::HOVER:
        sprite->PlayAnim("hover");
        break;
    case ButtonState::PRESS:
        sprite->PlayAnim("press");
        break;
    }

    sprite->Update(deltaTime);
}

void Button::Draw() {
    if (sprite) {
        sprite->Draw();
    }
}

void Button::SetPosition(float x, float y) {
    if (sprite) {
        sprite->SetPosition(x, y);
    }
}

ButtonState Button::GetButtonState() const {
    return state;
}

void Button::SetButtonState(ButtonState newState) {
    state = newState;
}

const std::string& Button::GetButtonName() const {
    return name;
}

glm::vec2 Button::GetPosition() const {
    return sprite ? sprite->GetPosition() : glm::vec2(0.0f);
}