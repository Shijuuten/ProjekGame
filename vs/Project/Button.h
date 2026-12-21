// Button.h
#pragma once

#include "Sprite.h"

#include <string>
#include <GLM/glm.hpp>

namespace Engine {
    enum class ButtonState {
        PRESS,
        HOVER,
        NORMAL
    };

    class Button {
    public:
        Button(Sprite* sprite, const std::string& name);
        ~Button();

        void Update(float deltaTime);
        void Draw();
        void SetPosition(float x, float y);
        void SetButtonState(ButtonState state);

        glm::vec2 GetPosition() const;
        ButtonState GetButtonState() const;
        const std::string& GetButtonName() const;

    private:
        ButtonState state = ButtonState::NORMAL;
        Sprite* sprite = nullptr;
        std::string name;
    };
}