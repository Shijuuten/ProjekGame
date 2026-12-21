// GameObject.h
#pragma once

#include "Sprite.h"

namespace Engine {
    enum class GameObjectState {
        SPAWN,
        GROUND,
        DIE
    };

    class GameObject {
    public:
        explicit GameObject(Sprite* sprite);
        virtual ~GameObject() = default;

        void Update(float deltaTime);
        void Draw();
        void SetPosition(float x, float y);
        void SetSpawn();

        float GetWidth() const;
        float GetHeight() const;
        bool IsDie() const;
        float GetX() const;
        float GetY() const;

    protected:
        Sprite* sprite = nullptr;
        GameObjectState state = GameObjectState::DIE;
        float groundDur = 0.0f;
        float groundTime = 3000.0f;
    };
}